#ifndef __GAME_m_sound_H_
#define __GAME_m_sound_H_

#include "mssbTypes.h"
#include "Dolphin/vec.h"
#include "musyx/musyx.h"

void StreamQueueRun(void);
BOOL StreamQueuePush(s32 state, s32 id, s32 arg);
void StreamQueueInit(void);
void SoundSetVolumeMode(int arg);
void GetCameraListenerPose(Vec* pos, Vec* vel, Vec* dir);
void RemoveSoundListener(void);
void SoundRemoveAllEmitters(void);
void SoundRemoveEmitter(s32 handle);
void UpdateSoundListener(SND_FVECTOR* pos, SND_FVECTOR* dir, SND_FVECTOR* heading);
void SoundResetListener(SND_FVECTOR* pos);
void SoundUpdateEmitter(s32 handle, Vec* pos, Vec* dir);
s32 SoundAddEmitter(u32 id, Vec* pos, Vec* dir, s32 arg3);
void RemoveSoundListenerAndEmitters(void);
void InitSoundListenerAndEmitters(void);
void QueueStreamStop(void);
void QueueStadiumStream(s32 vol);
bool FadeMusicVolume(u32 steps, s32 sel);
BOOL FadeStreamVolumeToLevel(u32 steps, u8 target);
void SoundUpdateBall(void);
void SoundUpdateAtBat(void);
void SoundUpdateListener(void);
void MusicUpdate(void);
void MusicInitForScene(void);
void CrowdUpdate(void);
void CrowdVoiceStop(void);
void SoundUpdateBallFlight(void);
void MusicStateReset(void);
SND_VOICEID PlaySfxPanned(s32 sound, f32 x, f32 y, f32 z);
SND_VOICEID PlayMinigameSE(int id);
SND_VOICEID PlayCharVoiceScaled(s32 charID, s32 sound);
u32 PlayCharVoice(s32 charID, s32 sound);
SND_VOICEID playSoundEffect(int sound);
void FadeOutAllVolume(void);
void BgmFadeOut(s32 time);
void BgmFadeOutShort(void);
void StopAllSound(void);
BOOL PlayBgmSequence(s32 song);
void PlayBgm(s32 song);
void MusicFixupBgmTable(void);
struct Unk90754;
void fn_3_90754(struct Unk90754* p, u8 a, u8 b);
BOOL PushMinigameSoundGroup(u8* arg);
BOOL PushStadiumSoundGroup(u8* arg);
void SoundFreeFile1(void);
void FreeCharSoundGroups(void);
BOOL LoadMinigameCharSoundGroups(void);
BOOL LoadGameSoundGroups(void);
void SoundFreeFile37(void);
int LoadSoundFile37(void);
void SoundPushStadiumGroup(void);
BOOL LoadStadiumSoundGroup(void);
void FreeCharSoundGroup(s32 charID);
BOOL LoadCharSoundGroupPair(int first, int second);
BOOL LoadCharSoundGroup(int charID);
BOOL PushCharVoiceSoundGroup(u8* arg);
BOOL PushPracticeSoundGroups(u8* arg);
BOOL PushGameSoundGroups(u8* arg);

#endif // !__GAME_m_sound_H_
