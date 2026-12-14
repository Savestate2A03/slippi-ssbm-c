#ifndef MEX_H_AUDIO
#define MEX_H_AUDIO

int SFX_Play(int sfxID);
/**
 * Any instance_slot other than `0` will remember the current instance and
 * destroy it if another is requested to play with that slot.
 */
int SFX_PlayRaw(int sfx, int volume, int pan, int instance_slot, int fgm_kind);
int SFX_PlayCommon(int sfxID);
void BGM_Play(int hpsID);

#endif
