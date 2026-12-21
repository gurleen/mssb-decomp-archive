#include "musyx/musyx.h"
#include "musyx/musyx_priv.h"
#include "musyx/synth.h"

static u8 s3dCallCnt;
static SND_EMITTER *s3dEmitterRoot;
static SND_LISTENER *s3dListenerRoot;
static u32 snd_used_studios;
static u8 snd_base_studio;
static u8 snd_max_studios;
static u8 s3dUseMaxVoices;
static u8 s3dSumVolumes;
static u8 startGroupNum;
static u8 startListCount;
static u8 runListNum;
static void (*s3dOcclusionCallback)(SND_EMITTER *em, SND_FVECTOR *listenerPos, SND_FVECTOR *heading,
                                    SND_FVECTOR *up, SND_FVECTOR *pos, SND_FVECTOR *dir,
                                    f32 *attenuation, f32 *filter);

static void CalcEmitter(struct SND_EMITTER *em, f32 *vol, f32 *doppler, f32 *xPan, f32 *yPan,
                        f32 *zPan, f32 *filter)
{
    SND_LISTENER *li;
    SND_FVECTOR d, v, p;
    f32 relspeed, distance, new_distance, ft, vd;
    SND_FVECTOR pan;
    u32 n;
    f32 level, minFilter, minDistanceFilter;
    f32 listenerFilter, attenuation;

    ft = 1.f / 60.f;
    *vol = 0.f;
    *doppler = 1.f;

    minFilter = minDistanceFilter = 1.f;
    pan.x = pan.y = pan.z = 0.f;

    for (n = 0, li = s3dListenerRoot; li != NULL; li = li->next, ++n)
    {
        d.x = em->pos.x - (li->pos.x + li->heading.x * li->volPosOff);
        d.y = em->pos.y - (li->pos.y + li->heading.y * li->volPosOff);
        d.z = em->pos.z - (li->pos.z + li->heading.z * li->volPosOff);

        distance = dolsqrtf(d.x * d.x + d.y * d.y + d.z * d.z);

        if (em->maxDis >= distance)
        {
            vd = distance / em->maxDis;

            if (em->volPush >= 0.f)
            {
                level =
                    li->vol * (em->minVol + (em->maxVol - em->minVol) *
                                                (1.f - ((1.f - em->volPush) * vd + em->volPush * vd * vd)));
            }
            else
            {
                level =
                    li->vol * (em->minVol + (em->maxVol - em->minVol) *
                                                (1.f - ((em->volPush + 1.f) * vd -
                                                        em->volPush * (1.f - (1.f - vd) * (1.f - vd)))));
            }

            if ((em->flags & 0x180) && s3dOcclusionCallback != NULL)
            {
                s3dOcclusionCallback(em, &li->pos, &li->heading, &li->up, &em->pos, &em->dir,
                                     &attenuation, &listenerFilter);
                level *= 1.f - attenuation;
            }
            else
            {
                listenerFilter = 0.f;
            }

            if (s3dSumVolumes)
            {
                *vol += level;
            }
            else if (*vol < level)
            {
                *vol = level;
            }

            if (!(em->flags & 0x80000))
            {
                if ((em->flags & 0x8) || (li->flags & 1))
                {
                    v.x = li->dir.x - em->dir.x;
                    v.y = li->dir.y - em->dir.y;
                    v.z = li->dir.z - em->dir.z;
                    relspeed = dolsqrtf(v.x * v.x + v.y * v.y + v.z * v.z);

                    if (relspeed > 0.f)
                    {
                        d.x = (em->pos.x + em->dir.x * ft) - (li->pos.x + li->dir.x * ft);
                        d.y = (em->pos.y + em->dir.y * ft) - (li->pos.y + li->dir.y * ft);
                        d.z = (em->pos.z + em->dir.z * ft) - (li->pos.z + li->dir.z * ft);

                        new_distance = dolsqrtf(d.x * d.x + d.y * d.y + d.z * d.z);

                        if (new_distance < distance)
                        {
                            if (li->soundSpeed - relspeed >= 0.00001f)
                            {
                                *doppler = li->soundSpeed / (li->soundSpeed - relspeed);
                            }
                            else
                            {
                                *doppler = li->soundSpeed * 100000.f;
                            }
                        }
                        else
                        {
                            *doppler = li->soundSpeed / (li->soundSpeed + relspeed);
                        }
                    }
                }

                if (distance != 0.f)
                {
                    salApplyMatrix(&li->mat, &em->pos, &p);

                    if (p.z <= 0.f)
                    {
                        pan.z += -li->surroundDisFront < p.z ? -p.z / li->surroundDisFront : 1.f;
                    }
                    else
                    {
                        pan.z += li->surroundDisBack > p.z ? -p.z / li->surroundDisBack : -1.f;
                    }

                    if (p.x != 0.f || p.y != 0.f || p.z != 0.f)
                    {
                        salNormalizeVector(&p);
                    }

                    pan.x += p.x;
                    pan.y -= p.y;

                    if ((em->flags & 0x80) && minDistanceFilter > 0.f)
                    {
                        minDistanceFilter = 0.f;
                    }
                    if (minFilter > listenerFilter)
                    {
                        minFilter = listenerFilter;
                    }
                }
                else
                {
                    *filter = 0.f;
                }
            }
        }
    }

    if (n != 0)
    {
        *xPan = pan.x / n;
        *yPan = pan.y / n;
        *zPan = pan.z / n;
    }

    if (em->flags & 0x80)
    {
        if (em->flags & 0x100)
        {
            *filter = minDistanceFilter < minFilter ? minFilter : minDistanceFilter;
        }
        else
        {
            *filter = minDistanceFilter;
        }
    }
    else if (em->flags & 0x100)
    {
        *filter = minFilter;
    }
    else
    {
        *filter = 0.f;
    }
}

static u8 clip127(u8 v)
{
    if (v <= 0x7f)
    {
        return v;
    }
    return 0x7f;
}

static u16 clip3FFF(f32 v)
{
    if (v > 16383.f)
    {
        return 0x3fff;
    }
    return v;
}

static inline u8 GetEmitterKey(SND_EMITTER *em)
{
    u8 i;
    SND_PARAMETER *p;

    if (em->paraInfo == NULL)
    {
        return SND_EMITTER_DEFAULTKEY;
    }

    p = em->paraInfo->paraArray;
    for (i = 0; i < em->paraInfo->numPara; ++p, ++i)
    {
        if (p->ctrl == 0x8000)
        {
            return p->paraData.value7;
        }
    }
    return SND_EMITTER_DEFAULTKEY;
}

static void SetFXParameters(SND_EMITTER *em, f32 vol, f32 xPan, f32 yPan, f32 zPan,
                                   f32 doppler, f32 filter)
{
    SND_VOICEID vid;
    u8 i;
    SND_PARAMETER *pPtr;

    vid = em->vid;
    if ((em->flags & 0x100000) != 0)
    {
        synthFXSetCtrl(vid, 7, clip127((em->fade * vol) * 127.f));
    }
    else
    {
        synthFXSetCtrl(vid, 7, clip127(vol * 127.f));
    }

    synthFXSetCtrl(vid, 10, clip127((1.f + xPan) * 64.f));
    synthFXSetCtrl(vid, 131, clip127((1.f - zPan) * 64.f));
    synthFXSetCtrl14(vid, 132, clip3FFF(doppler * 8192.f));

    if (em->flags & 0x180)
    {
        if (filter != 0.f)
        {
            synthFXSetCtrl14(vid, 31, clip3FFF(filter * 16383.f));
            synthFXSetCtrl(vid, 79, 127);
        }
        else
        {
            synthFXSetCtrl(vid, 79, 0);
        }
    }

    if (em->paraInfo != NULL)
    {
        pPtr = em->paraInfo->paraArray;
        for (i = 0; i < em->paraInfo->numPara; ++pPtr, ++i)
        {
            if (pPtr->ctrl & 0xFF00)
            {
                continue;
            }
            if (pPtr->ctrl < 0x40 || pPtr->ctrl == 0x80 || pPtr->ctrl == 0x84)
            {
                synthFXSetCtrl14(vid, pPtr->ctrl, (pPtr->paraData).value14);
            }
            else
            {
                synthFXSetCtrl(vid, pPtr->ctrl, (pPtr->paraData).value7);
            }
        }
    }
}

static void EmitterShutdown(SND_EMITTER *em)
{
    if (em->next != NULL)
    {
        em->next->prev = em->prev;
    }

    if (em->prev != NULL)
    {
        em->prev->next = em->next;
    }
    else
    {
        s3dEmitterRoot = em->next;
    }

    em->flags &= 0xFFFF;
    if (em->vid != -1)
    {
        synthSendKeyOff(em->vid);
    }
}

bool32 sndUpdateEmitter(SND_EMITTER *em, SND_FVECTOR *pos, SND_FVECTOR *dir, u8 maxVol,
                      SND_ROOM *room)
{
    if (sndActive)
    {
        hwDisableIrq();

        em->pos = *pos;
        em->dir = *dir;
        em->maxVol = maxVol / 127.f;
        if (em->minVol > em->maxVol)
        {
            em->minVol = em->maxVol;
        }

        hwEnableIrq();
        return TRUE;
    }

    return FALSE;
}

bool32 sndCheckEmitter(SND_EMITTER *em)
{
    if (sndActive)
    {
        return (em->flags & 0x10000) != 0;
    }
    return FALSE;
}

static SND_VOICEID AddEmitter(SND_EMITTER *em_buffer, SND_FVECTOR *pos, SND_FVECTOR *dir,
                              f32 maxDis, f32 comp, u32 flags, u16 fxid, u32 groupid, u8 maxVol,
                              u8 minVol, SND_ROOM *room, SND_PARAMETER_INFO *para, u8 studio)
{
    static SND_EMITTER tmp_em;
    SND_EMITTER *em;
    f32 xPan, yPan, zPan, cvol, pitch, filter;

    hwDisableIrq();
    em = em_buffer == NULL ? &tmp_em : em_buffer;

    em->flags = flags;
    em->pos = *pos;
    em->dir = *dir;
    em->maxDis = maxDis;
    em->fxid = fxid;
    em->maxVol = maxVol * (1.f / 127.f);
    em->minVol = minVol * (1.f / 127.f);
    em->volPush = comp;
    em->group = groupid;
    em->studio = studio;

    if (em_buffer == NULL)
    {
        CalcEmitter(em, &cvol, &pitch, &xPan, &yPan, &zPan, &filter);
        if (cvol == 0.f)
        {
            hwEnableIrq();
            return -1;
        }
        else
        {
            em->vid = synthFXStart(em->fxid, GetEmitterKey(em), 127, 64, em->studio,
                                   (em->flags & SND_EMITTER_ITD) != 0);
            if (em->vid == SND_ID_ERROR)
            {
                hwEnableIrq();
                return -1;
            }
            SetFXParameters(em, cvol, xPan, yPan, zPan, pitch, filter);
            hwEnableIrq();
            return em->vid;
        }
    }
    else
    {
        if ((em->next = s3dEmitterRoot) != NULL)
        {
            s3dEmitterRoot->prev = em;
        }

        em->prev = NULL;
        s3dEmitterRoot = em;
        em->paraInfo = para;
        em->vid = -1;
        em->VolLevelCnt = 0;
        em->flags |= 0x30000;
        em->maxVoices = synthFXGetMaxVoices(em->fxid);
    }

    hwEnableIrq();
    return -1;
}

unsigned long sndAddEmitter(SND_EMITTER *em_buffer, SND_FVECTOR *pos, SND_FVECTOR *dir, f32 maxDis,
                            f32 comp, unsigned long flags, unsigned short fxid,
                            unsigned char maxVol, unsigned char minVol, SND_ROOM *room)
{
    if (sndActive)
    {
        return AddEmitter(em_buffer, pos, dir, maxDis, comp, flags, fxid, fxid | 0x80000000, maxVol,
                          minVol, room, NULL, 0);
    }

    return -1;
}

unsigned long sndAddEmitterEx(struct SND_EMITTER *em_buffer, struct SND_FVECTOR *pos,
                              struct SND_FVECTOR *dir, f32 maxDis, f32 comp, unsigned long flags,
                              unsigned short fxid, unsigned short groupid, unsigned char maxVol,
                              unsigned char minVol, struct SND_ROOM *room)
{
    if (sndActive)
    {
        return AddEmitter(em_buffer, pos, dir, maxDis, comp, flags, fxid, groupid, maxVol, minVol, room,
                          NULL, 0);
    }

    return -1;
}

unsigned long sndAddEmitterPara(struct SND_EMITTER *em_buffer, struct SND_FVECTOR *pos,
                                struct SND_FVECTOR *dir, f32 maxDis, f32 comp, unsigned long flags,
                                unsigned short fxid, unsigned char maxVol, unsigned char minVol,
                                struct SND_ROOM *room, struct SND_PARAMETER_INFO *para)
{
    if (sndActive)
    {
        return AddEmitter(em_buffer, pos, dir, maxDis, comp, flags, fxid, fxid | 0x80000000, maxVol,
                          minVol, room, para, 0);
    }
    return -1;
}

unsigned long sndAddEmitterParaEx(struct SND_EMITTER *em_buffer, struct SND_FVECTOR *pos,
                                  struct SND_FVECTOR *dir, f32 maxDis, f32 comp,
                                  unsigned long flags, unsigned short fxid, unsigned short groupid,
                                  unsigned char maxVol, unsigned char minVol, struct SND_ROOM *room,
                                  struct SND_PARAMETER_INFO *para)
{
    if (sndActive)
    {
        return AddEmitter(em_buffer, pos, dir, maxDis, comp, flags, fxid, groupid, maxVol, minVol, room,
                          para, 0);
    }

    return -1;
}

unsigned long sndAddEmitter2Studio(struct SND_EMITTER *em_buffer, struct SND_FVECTOR *pos,
                                   struct SND_FVECTOR *dir, f32 maxDis, f32 comp,
                                   unsigned long flags, unsigned short fxid, unsigned char maxVol,
                                   unsigned char minVol, unsigned char studio)
{
    if (sndActive)
    {
        return AddEmitter(em_buffer, pos, dir, maxDis, comp, flags, fxid, fxid | 0x80000000, maxVol,
                          minVol, NULL, NULL, studio);
    }
    return -1;
}

unsigned long sndAddEmitter2StudioEx(struct SND_EMITTER *em_buffer, struct SND_FVECTOR *pos,
                                     struct SND_FVECTOR *dir, f32 maxDis, f32 comp,
                                     unsigned long flags, unsigned short fxid,
                                     unsigned short groupid, unsigned char maxVol,
                                     unsigned char minVol, unsigned char studio)
{
    if (sndActive)
    {
        return AddEmitter(em_buffer, pos, dir, maxDis, comp, flags, fxid, groupid, maxVol, minVol, NULL,
                          NULL, studio);
    }
    return -1;
}

unsigned long sndAddEmitter2StudioPara(struct SND_EMITTER *em_buffer, struct SND_FVECTOR *pos,
                                       struct SND_FVECTOR *dir, f32 maxDis, f32 comp,
                                       unsigned long flags, unsigned short fxid,
                                       unsigned char maxVol, unsigned char minVol,
                                       unsigned char studio, struct SND_PARAMETER_INFO *para)
{
    if (sndActive)
    {
        return AddEmitter(em_buffer, pos, dir, maxDis, comp, flags, fxid, fxid | 0x80000000, maxVol,
                          minVol, NULL, para, studio);
    }
    return -1;
}

unsigned long sndAddEmitter2StudioParaEx(struct SND_EMITTER *em_buffer, struct SND_FVECTOR *pos,
                                         struct SND_FVECTOR *dir, f32 maxDis, f32 comp,
                                         unsigned long flags, unsigned short fxid,
                                         unsigned short groupid, unsigned char maxVol,
                                         unsigned char minVol, unsigned char studio,
                                         struct SND_PARAMETER_INFO *para)
{
    if (sndActive)
    {
        return AddEmitter(em_buffer, pos, dir, maxDis, comp, flags, fxid, groupid, maxVol, minVol, NULL,
                          para, studio);
    }
    return -1;
}

unsigned long sndRemoveEmitter(SND_EMITTER *em)
{
    if (sndActive)
    {
        hwDisableIrq();
        if (em->flags & 0x10000)
        {
            EmitterShutdown(em);
        }

        hwEnableIrq();
        return TRUE;
    }

    return FALSE;
}

SND_VOICEID sndEmitterVoiceID(SND_EMITTER *em)
{
    unsigned long ret; // r31

    ret = 0xffffffff;
    if (sndActive != FALSE)
    {
        hwDisableIrq();
        if ((em->flags & 0x10000) != 0)
        {
            ret = em->vid;
        }
        hwEnableIrq();
    }
    return ret;
}

void s3dKillAllEmitter()
{
    struct SND_EMITTER *em;  // r31
    struct SND_EMITTER *nem; // r30

    em = s3dEmitterRoot;
    while (em != NULL)
    {
        nem = em->next;
        sndRemoveEmitter(em);
        em = nem;
    }
}

void s3dKillEmitterByFXID(FX_TAB *fxTab, unsigned long num)
{
    struct SND_EMITTER *em;  // r31
    struct SND_EMITTER *nem; // r29
    unsigned long j;         // r30

    for (em = s3dEmitterRoot; em != NULL; em = nem)
    {
        nem = em->next;
        for (j = 0; j < num; ++j)
        {
            if (em->fxid == fxTab[j].id)
            {
                sndRemoveEmitter(em);
                break;
            }
        }
    }
}

static void MakeListenerMatrix(SND_LISTENER *li)
{
    struct SND_FMATRIX mat; // r1+0xC
    salCrossProduct(&li->right, &li->heading, &li->up);
    mat.m[0][0] = li->right.x;
    mat.m[1][0] = li->right.y;
    mat.m[2][0] = li->right.z;
    mat.m[0][1] = li->up.x;
    mat.m[1][1] = li->up.y;
    mat.m[2][1] = li->up.z;
    mat.m[0][2] = -li->heading.x;
    mat.m[1][2] = -li->heading.y;
    mat.m[2][2] = -li->heading.z;
    mat.t[0] = li->pos.x;
    mat.t[1] = li->pos.y;
    mat.t[2] = li->pos.z;
    salInvertMatrix(&li->mat, &mat);
}

unsigned long sndUpdateListener(SND_LISTENER *li, SND_FVECTOR *pos, SND_FVECTOR *dir,
                                SND_FVECTOR *heading, SND_FVECTOR *up, u8 vol, SND_ROOM *room)
{
    if (sndActive)
    {
        hwDisableIrq();
        li->pos = *pos;
        li->dir = *dir;
        li->heading = *heading;
        li->up = *up;

        MakeListenerMatrix(li);
        li->vol = vol / 127.f;

        hwEnableIrq();
        return TRUE;
    }

    return FALSE;
}

unsigned long sndAddListenerEx(SND_LISTENER *li, SND_FVECTOR *pos, SND_FVECTOR *dir,
                               SND_FVECTOR *heading, SND_FVECTOR *up, f32 front_sur, f32 back_sur,
                               f32 soundSpeed, f32 volPosOffset, unsigned long flags,
                               unsigned char vol, const f32 *options)
{
    if (sndActive)
    {
        hwDisableIrq();
        if ((li->next = s3dListenerRoot) != NULL)
        {
            s3dListenerRoot->prev = li;
        }

        li->prev = NULL;
        s3dListenerRoot = li;
        li->pos = *pos;
        li->dir = *dir;
        li->heading = *heading;
        li->up = *up;
        li->surroundDisFront = front_sur;
        li->surroundDisBack = back_sur;
        li->soundSpeed = soundSpeed;
        li->volPosOff = volPosOffset;
        MakeListenerMatrix(li);
        li->flags = flags;
        li->vol = vol / 127.f;
        if (options != NULL)
        {
            li->_8C = *options;
        }
        else
        {
            li->_8C = 1.f;
        }
        hwEnableIrq();
        return TRUE;
    }

    return FALSE;
}

unsigned long sndAddListener(SND_LISTENER *li, SND_FVECTOR *pos, SND_FVECTOR *dir,
                             SND_FVECTOR *heading, SND_FVECTOR *up, f32 front_sur, f32 back_sur,
                             f32 soundSpeed, unsigned long flags, unsigned char vol,
                             const f32 *options)
{
    return sndAddListenerEx(li, pos, dir, heading, up, front_sur, back_sur, soundSpeed, 0.f, flags,
                            vol, options);
}

unsigned long sndRemoveListener(SND_LISTENER *li)
{
    if (sndActive)
    {

        hwDisableIrq();

        if (li->next != NULL)
        {
            li->next->prev = li->prev;
        }

        if (li->prev != NULL)
        {
            li->prev->next = li->next;
        }
        else
        {
            s3dListenerRoot = li->next;
        }
        hwEnableIrq();
        return TRUE;
    }

    return FALSE;
}

typedef struct START_LIST
{
    // total size: 0x20
    struct START_LIST *next; // offset 0x0, size 0x4
    f32 vol;                 // offset 0x4, size 0x4
    f32 xPan;                // offset 0x8, size 0x4
    f32 yPan;                // offset 0xC, size 0x4
    f32 zPan;                // offset 0x10, size 0x4
    f32 pitch;
    f32 filter;              // offset 0x18, size 0x4
    SND_EMITTER *em;         // offset 0x1C, size 0x4
} START_LIST;

typedef struct RUN_LIST
{
    // total size: 0xC
    struct RUN_LIST *next; // offset 0x0, size 0x4
    f32 vol;               // offset 0x4, size 0x4
    SND_EMITTER *em;       // offset 0x8, size 0x4
} RUN_LIST;

typedef struct START_GROUP
{
    // total size: 0x10
    unsigned long id;          // offset 0x0, size 0x4
    struct START_LIST *list;   // offset 0x4, size 0x4
    struct RUN_LIST *running;  // offset 0x8, size 0x4
    unsigned short numRunning; // offset 0xC, size 0x2
} START_GROUP;

static START_GROUP startGroup[64];
static START_LIST startList[64];
static RUN_LIST runList[128];

void ClearStartList()
{
    startGroupNum = 0;
    startListCount = 0;
    runListNum = 0;
}

void AddRunningEmitter(SND_EMITTER *em, f32 vol)
{
    long i;        // r30
    RUN_LIST *rl;  // r29
    RUN_LIST *lrl; // r28

    for (i = 0; i < startGroupNum; ++i)
    {
        if (em->group == startGroup[i].id)
        {
            break;
        }
    }

    if (i == startGroupNum)
    {
        startGroup[i].list = NULL;
        startGroup[i].running = NULL;
        startGroup[i].numRunning = 0;
        startGroup[i].id = em->group;
        ++startGroupNum;
    }

    ++startGroup[i].numRunning;

    lrl = NULL;
    for (rl = startGroup[i].running; rl != NULL; rl = rl->next)
    {
        if (rl->vol > vol)
        {
            break;
        }
        lrl = rl;
    }

    if (lrl == NULL)
    {
        startGroup[i].running = &runList[runListNum];
    }
    else
    {
        lrl->next = &runList[runListNum];
    }

    runList[runListNum].next = rl;
    runList[runListNum].em = em;
    runList[runListNum++].vol = vol;
}

bool32 AddStartingEmitter(SND_EMITTER *em, f32 vol, f32 xPan, f32 yPan, f32 zPan, f32 pitch, f32 filter)
{
    long i;         // r30
    START_LIST *sl;

    for (i = 0; i < startGroupNum; ++i)
    {
        if (em->group == startGroup[i].id)
        {
            break;
        }
    }

    if (i == startGroupNum)
    {
        if (startGroupNum == 64)
        {
            return FALSE;
        }

        startGroup[i].list = NULL;
        startGroup[i].running = NULL;
        startGroup[i].numRunning = 0;
        startGroup[i].id = em->group;
        ++startGroupNum;
    }

    if (startListCount == 64)
    {
        return FALSE;
    }

    sl = startGroup[i].list;

    if (sl != NULL)
    {
        for (; sl->next != NULL; sl = sl->next)
        {
            if (sl->vol < vol)
            {
                break;
            }
        }
        startList[startListCount].next = sl->next;
        sl->next = &startList[startListCount];
    }
    else
    {
        startList[startListCount].next = startGroup[i].list;
        startGroup[i].list = &startList[startListCount];
    }

    startList[startListCount].em = em;
    startList[startListCount].pitch = pitch;
    startList[startListCount].filter = filter;
    startList[startListCount].xPan = xPan;
    startList[startListCount].yPan = yPan;
    startList[startListCount].zPan = zPan;
    startList[startListCount++].vol = vol;

    return TRUE;
}

static inline void StartEmitterFade(SND_EMITTER *em, START_LIST *sl)
{
    if (!(em->flags & 0x20))
    {
        em->flags |= 0x100000;
        em->fade = 0.f;
    }
    else
    {
        em->fade = 1.f;
    }
    SetFXParameters(em, sl->vol, sl->xPan, sl->yPan, sl->zPan, sl->pitch, sl->filter);
    em->flags &= ~0x20000;
}

void StartContinousEmitters()
{
    f32 dv;

    // The two modes use different rules for replacing active voices.
    if (s3dSumVolumes)
    {
        long i;
        START_LIST *sl;
        SND_EMITTER *em;

        for (i = 0; i < startGroupNum; ++i)
        {
            for (sl = startGroup[i].list; sl != NULL; sl = sl->next)
            {
                if (startGroup[i].running != NULL &&
                    !(s3dUseMaxVoices && (startGroup[i].id & 0x80000000) &&
                      startGroup[i].numRunning < startGroup[i].list->em->maxVoices))
                {
                    // A small increase must last 20 updates before it displaces the current sound.
                    dv = sl->vol - startGroup[i].running->vol;
                    if (dv <= 0.08f)
                    {
                        continue;
                    }
                    else if (dv <= 0.15f)
                    {
                        if (++sl->em->VolLevelCnt < 20)
                        {
                            continue;
                        }
                    }
                    else
                    {
                        sl->em->VolLevelCnt = 0;
                    }
                }
                em = sl->em;

                if ((em->vid = synthFXStart(em->fxid, GetEmitterKey(em), 127, 64, em->studio,
                                             (em->flags & SND_EMITTER_ITD) != 0)) == -1)
                {
                    if (!(em->flags & 0x2))
                    {
                        em->flags |= 0x40000;
                        em->flags &= ~0x20000;
                    }
                }
                else
                {
                    StartEmitterFade(em, sl);
                    ++startGroup[i].numRunning;
                    if (startGroup[i].running != NULL)
                    {
                        startGroup[i].running = startGroup[i].running->next;
                    }
                }
            }
        }
    }
    else
    {
        RUN_LIST *rl;
        long i;
        START_LIST *sl;
        SND_EMITTER *em;

        for (i = 0; i < startGroupNum; ++i)
        {
            for (sl = startGroup[i].list; sl != NULL; sl = sl->next)
            {
                if (startGroup[i].running != NULL &&
                    (!s3dUseMaxVoices || synthCheckFXRealloc(startGroup[i].list->em->fxid)))
                {
                    dv = sl->vol - startGroup[i].running->vol;
                    if (dv <= 0.08f)
                    {
                        continue;
                    }
                    else if (dv <= 0.15f)
                    {
                        if (++sl->em->VolLevelCnt < 20)
                        {
                            continue;
                        }
                    }
                    else
                    {
                        sl->em->VolLevelCnt = 0;
                    }
                    voiceKillSound(startGroup[i].running->em->vid);
                    startGroup[i].running = startGroup[i].running->next;
                    --startGroup[i].numRunning;
                }
                em = sl->em;

                if ((em->vid = synthFXStart(em->fxid, GetEmitterKey(em), 127, 64, em->studio,
                                             (em->flags & SND_EMITTER_ITD) != 0)) == -1)
                {
                    if (!(em->flags & 0x2))
                    {
                        em->flags |= 0x40000;
                        em->flags &= ~0x20000;
                    }
                }
                else
                {
                    StartEmitterFade(em, sl);
                    for (rl = startGroup[i].running; rl != NULL; rl = rl->next)
                    {
                        if (rl->vol >= sl->vol)
                        {
                            runList[runListNum].em = em;
                            runList[runListNum].vol = sl->vol;
                            runList[runListNum].next = rl;
                            startGroup[i].running = &runList[runListNum];
                            ++startGroup[i].numRunning;
                            ++runListNum;
                            break;
                        }
                    }
                }
            }
        }
    }
}

void s3dHandle()
{
    SND_EMITTER *em;
    SND_EMITTER *nem;
    f32 vol;
    f32 xPan;
    f32 yPan;
    f32 zPan;
    f32 pitch;
    f32 filter;

    if (s3dCallCnt != 0)
    {
        --s3dCallCnt;
        return;
    }
    s3dCallCnt = 3;
    ClearStartList();
    em = s3dEmitterRoot;
    for (; em != NULL; em = nem)
    {
        nem = em->next;
        if ((em->flags & 0x40000) != 0)
        {
            EmitterShutdown(em);
            continue;
        }
        if ((em->flags & 0x20001) != 0)
        {
            CalcEmitter(em, &vol, &pitch, &xPan, &yPan, &zPan, &filter);
        }

        if (!(em->flags & 0x80000))
        {
            if (em->flags & 0x20000)
            {
                if (vol == 0.f && em->flags & 0x4)
                {
                    em->flags |= 0x80000;
                    em->flags &= ~0x20000;
                    goto found_emitter;
                }
                else if (vol == 0.f && em->flags & 0x40)
                {
                    EmitterShutdown(em);
                    continue;
                }

                if (em->flags & 1)
                {
                    if (AddStartingEmitter(em, vol, xPan, yPan, zPan, pitch, filter))
                    {
                        continue;
                    }
                }
                else
                {
                    if ((em->vid =
                             synthFXStart(em->fxid, GetEmitterKey(em), 127, 64, em->studio,
                                          (em->flags & SND_EMITTER_ITD) != 0)) == -1)
                    {
                        if (!(em->flags & 2))
                        {
                            em->flags |= 0x40000;
                            em->flags &= ~0x20000;
                        }
                        else
                        {
                            continue;
                        }
                    }
                }
            }
            else if ((em->vid = sndFXCheck(em->vid)) == -1)
            {
                if ((em->flags & 2))
                {
                    em->flags |= 0x20000;
                }
                else
                {
                    em->flags |= 0x40000;
                }
            }

        found_emitter:
            if (em->vid != -1)
            {
                if ((em->flags & 1) != 0)
                {
                    AddRunningEmitter(em, vol);
                }
                if ((vol == 0.f) && ((em->flags & 4) != 0))
                {
                    synthSendKeyOff(em->vid);
                    em->vid = 0xffffffff;
                    if ((em->flags & 2))
                    {
                        em->flags |= 0x80000;
                    }
                    else
                    {
                        em->flags |= 0x40000;
                    }
                }
                else
                {
                    SetFXParameters(em, vol, xPan, yPan, zPan, pitch, filter);
                }
            }
            if ((em->flags & 0x100000) != 0)
            {
                em->fade += .3f;
                if (em->fade >= 1.f)
                {
                    em->flags &= ~0x100000;
                }
            }
        }
        else if (vol != 0.f)
        {
            em->flags &= ~0x80000;
            em->flags |= 0x20000;
        }
    }
    StartContinousEmitters();
}

void sndSetup3DStudios(unsigned char first, unsigned char num)
{
    snd_base_studio = first;
    snd_max_studios = num;
}

void sndGet3DParameters(SND_3DINFO *info, SND_FVECTOR *pos, SND_FVECTOR *dir, f32 maxDis, f32 comp,
                        u8 maxVol, u8 minVol, SND_ROOM *room)
{
    f32 xPan;
    f32 yPan;
    f32 zPan;
    f32 cvol;
    f32 pitch;
    f32 filter;
    SND_EMITTER em;
    hwDisableIrq();

    em.flags = 8;
    em.flags = 0;
    em.pos = *pos;
    em.dir = *dir;
    em.maxDis = maxDis;
    em.maxVol = maxVol / 127.f;
    em.minVol = minVol / 127.f;
    em.volPush = comp;

    CalcEmitter(&em, &cvol, &pitch, &xPan, &yPan, &zPan, &filter);
    info->vol = clip127(cvol * 127.f);
    info->pan = clip127((xPan + 1.f) * 64.f);
    info->span = clip127((1.f - zPan) * 64.f);
    info->doppler = clip3FFF(pitch * 8192.f);

    hwEnableIrq();
}

void s3dInit(u32 flags)
{
    s3dEmitterRoot = 0;
    s3dListenerRoot = 0;
    snd_used_studios = 0;
    snd_base_studio = 1;
    snd_max_studios = 3;
    s3dCallCnt = 0;
    s3dUseMaxVoices = ((flags & 2) != 0);
    s3dSumVolumes = ((flags & 4) != 0);
}

void s3dExit() {}
