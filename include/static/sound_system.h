#ifndef __STATIC_SOUND_SYSTEM_H_
#define __STATIC_SOUND_SYSTEM_H_

#include "mssbTypes.h"
#include "static/heap.h"
#include "static/sound_bank.h"
#include "static/task.h"

s32 UnmuteSound(void);
s32 MuteSound(void);
u8 SoundGetReverbSend(void);
void SoundStoreSettings(void);
void SetSoundOutputMode(u8 mode);
void SetSoundOutputModeFromOS(u8 mode);
void SetupMusyX(void);
void SoundHeapFree(void* addr);
void* SoundHeapAlloc(u32 len);
BOOL PopSoundGroupsToBase(void);
void FreeSoundFile(s32 group);
BOOL PopSoundGroup(void);
void LoadSoundFile(struct SoundBankLoad* task);
void OnSoundFileLoaded(void* file, void* dst, void* user);
void SoundFileLoadTask(void);
void SoundFileTrimBuffer(struct SoundGroupData** group);
void FixupRelocHeader(struct SoundGroupData* data);
void f_initSound(void);
void InitMemoryCard(void);
void fn_80021AC0(s32 team, s32 slot);
void fn_80021AC4(void);

// Defined in units not yet split
void StreamInit(void);
void AramStackInit(void);
void MCInit(void);
u32 sndPushGroup(void* prj_data, u16 gid, void* samples, void* sdir, void* pool);
unsigned long sndPopGroup(void);
void sndSetAuxProcessingCallbacks(u8 studio, SND_AUX_CALLBACK auxA, void* userA, u8 midiA, SND_SEQID seqIDA,
                                  SND_AUX_CALLBACK auxB, void* userB, u8 midiB, SND_SEQID seqIDB);

#endif // !__STATIC_SOUND_SYSTEM_H_
