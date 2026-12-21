#include "Dolphin/os.h"
#include "stl/stdio.h"
#include "string.h"
#include "Dolphin/hw_regs.h"

static int lbl_803CBD98;
static int CachedApploaderAddr;

#define ARG_SIZE 0x2000
BOOL PackArgs(void *arglist, int argc, char *argv[])
{
    long numArgs;
    char *pArgList;
    char *ptr;
    char **list;
    u32 i;

    pArgList = (char *)arglist;
    memset(pArgList, 0, ARG_SIZE);

    if (!argc)
    {
        ((u32 *)pArgList)[2] = 0;
    }
    else
    {
        numArgs = argc;
        ptr = pArgList + ARG_SIZE;

        while (--argc >= 0)
        {
            ptr -= strlen(argv[argc]) + 1;
            strcpy(ptr, argv[argc]);
            argv[argc] = (char *)(ptr - pArgList);
        }

        ptr = (char *)pArgList + ROUND_DOWN(ptr - pArgList, 4);
        ptr -= (numArgs + 1) * 4;
        list = (char **)ptr;

        for (i = 0; i < numArgs + 1; i++)
            list[i] = argv[i];

        ptr -= sizeof(int);
        *(int *)ptr = numArgs;

        ((u32 *)pArgList)[2] = ptr - pArgList;
    }

    return TRUE;
}

typedef void (*runFunc)(void);
#ifdef __MWERKS__ // clang-format off
ASM void Run(register runFunc v)
{
    fralloc    
    bl ICFlashInvalidate
    sync
    isync
    mtlr v
    blr
}
#endif // clang-format on

static void ReadDisc(void *addr, s32 len, s32 offset)
{
    DVDCommandBlock bloc;

    DVDReadAbsAsyncPrio(&bloc, addr, len, offset, 0, 0);

    while (DVDGetCommandBlockStatus(&bloc))
    {
        if (!DVDCheckDisk())
        {
            __OSDoHotReset(0);
        }
    }
}

void Callback(void)
{
    lbl_803CBD98 = 1;
}
extern u32 OS_RESET_CODE AT_ADDRESS(0x800030F0);
extern int OS_APPLOADER_ADDR AT_ADDRESS(0x800030F4);

typedef void (*AppInit)(void (*report)(const char *, ...));
typedef BOOL (*AppMain)(void **dest, s32 *length, s32 *offset);
typedef runFunc (*AppFinal)(void);
typedef void (*AppEntry)(AppInit *init, AppMain *main, AppFinal *final);

typedef struct
{
    char date[16];
    AppEntry entry;
    u32 size;
    u32 trailerSize;
    u32 reserved;
} ApploaderHeader;

typedef struct
{
    BOOL valid;
    u32 resetCode;
    u32 bootDol;
    void *start;
    void *end;
    BOOL skipArgs;
    void *args;
} ExecParams;

#define APPLOADER_ADDR ((void *)0x81200000)

void __OSGetExecParams(void *outParams)
{
    if (0x80000000 <= OS_RESET_CODE)
    {
        memcpy(outParams, (void *)OS_RESET_CODE, sizeof(ExecParams));
    }
    else
    {
        *(u32 *)outParams = 0;
    }
}

u32 GetApploaderPosition(void)
{
    u32 offset;

    if (CachedApploaderAddr)
    {
        return CachedApploaderAddr;
    }

    if (OS_APPLOADER_ADDR)
    {
        u32 *ptr = OSAllocFromArenaLo(0x40, 0x20);
        ReadDisc(ptr, 0x40, OS_APPLOADER_ADDR);
        offset = ptr[0xE];
        CachedApploaderAddr = OS_APPLOADER_ADDR + offset;
    }
    else
    {
        CachedApploaderAddr = 0x2440;
    }

    return CachedApploaderAddr;
}

static inline ApploaderHeader *LoadApploader(void)
{
    ApploaderHeader *header;

    header = OSAllocFromArenaLo(sizeof(ApploaderHeader), 32);
    ReadDisc(header, sizeof(ApploaderHeader), GetApploaderPosition());
    ReadDisc(APPLOADER_ADDR, ROUND_UP(header->size, 32), GetApploaderPosition() + sizeof(ApploaderHeader));
    ICInvalidateRange(APPLOADER_ADDR, ROUND_UP(header->size, 32));

    return header;
}

// The apploader supplies the destination, length and disc offset for each section.
static inline void LoadSection(void *dest, s32 length, s32 offset)
{
    ReadDisc(dest, length, offset);
}

static void __OSBootDolSimple(u32 bootDol, u32 resetCode, void *start, void *end, BOOL skipArgs, u32 count, char **argv)
{
    ExecParams *params;
    DVDCommandBlock block;
    ApploaderHeader *header;
    ExecParams *copy;
    BOOL useCallbacks;
    s32 offset;
    s32 length;
    void *dest;
    AppFinal final;
    AppMain main;
    AppInit init;
    runFunc entry;

    OSDisableInterrupts();
    params = OSAllocFromArenaLo(sizeof(ExecParams), 1);
    params->valid = TRUE;
    params->resetCode = resetCode;
    params->start = start;
    params->end = end;
    params->skipArgs = skipArgs;
    if (!skipArgs)
    {
        params->args = OSAllocFromArenaLo(ARG_SIZE, 1);
        PackArgs(params->args, count, argv);
    }
    DVDInit();
    DVDSetAutoInvalidation(1);
    DVDResume();
    lbl_803CBD98 = 0;
    __DVDPrepareResetAsync(Callback);
    __OSMaskInterrupts(0xffffffe0);
    __OSUnmaskInterrupts(0x400);
    OSEnableInterrupts();
    while (lbl_803CBD98 != 1)
    {
        if (!DVDCheckDisk())
        {
            __OSDoHotReset(0);
        }
    }
    if (__OSIsGcam == 0)
    {
        if (DVDGetCurrentDiskID()->streaming ? TRUE : FALSE)
        {
            AISetStreamVolLeft(0);
            AISetStreamVolRight(0);
            DVDCancelStreamAsync(&block, 0);
            while (DVDGetCommandBlockStatus(&block))
            {
                if (!DVDCheckDisk())
                {
                    __OSDoHotReset(0);
                }
            }
            AISetStreamPlayState(0);
        }
    }

    header = LoadApploader();
    useCallbacks = strncmp(header->date, "2004/02/01", 10) > 0 ? TRUE : FALSE;
    if (useCallbacks)
    {
        if (bootDol == 0xFFFFFFFF)
        {
            bootDol = GetApploaderPosition() + sizeof(ApploaderHeader) + header->size;
        }
        params->bootDol = bootDol;
        header->entry(&init, &main, &final);

        // Preserve the parameters across init, then let the loader reuse this part of the arena.
        copy = OSAllocFromArenaLo(sizeof(ExecParams), 1);
        memcpy(copy, params, sizeof(ExecParams));
        OS_RESET_CODE = (u32)copy;
        init(OSReport);
        OSSetArenaLo(copy);
        while (main(&dest, &length, &offset))
        {
            LoadSection(dest, length, offset);
        }

        entry = final();
        copy = OSAllocFromArenaLo(sizeof(ExecParams), 1);
        memcpy(copy, params, sizeof(ExecParams));
        OS_RESET_CODE = (u32)copy;
        __PIRegs[9] = 7;
        OSDisableInterrupts();
        Run(entry);
        return;
    }

    // Older discs boot through the trailer that follows the apploader code.
    BOOT_REGION_START = (u32)start;
    BOOT_REGION_END = (u32)end;
    BOOT_REGION_UNK = 1;
    ReadDisc((void *)OS_BOOTROM_ADDR, ROUND_UP(header->trailerSize, 32),
             GetApploaderPosition() + sizeof(ApploaderHeader) + header->size);
    ICInvalidateRange((void *)OS_BOOTROM_ADDR, ROUND_UP(header->trailerSize, 32));
    OSDisableInterrupts();
    ICFlashInvalidate();
    Run((runFunc)OS_BOOTROM_ADDR);
}

void __OSBootDol(u32 dol, u32 resetCode, u32 *data)
{
    char buff[0x10];
    char **argv;
    int count, i;
    void *start, *end;

    OSGetSaveRegion(&start, &end);

    sprintf(buff, "%d", dol);

    count = 0;
    if (data)
    {
        while (data[count])
        {
            count++;
        }
    }

    argv = OSAllocFromArenaLo((count + 2) * sizeof(char *), 1);
    argv[0] = buff;

    count++;
    for (i = 1; i < count; i++)
    {
        argv[i] = (char *)data[i - 1];
    }

    __OSBootDolSimple(0xFFFFFFFF, resetCode, start, end, FALSE, count, argv);
}
