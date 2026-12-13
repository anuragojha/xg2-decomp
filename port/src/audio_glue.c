/* PC port: the game's calls into libaudio (by their ROM addresses) -> the functional C in audio_*.c */
#include "audio_al.h"

void alCSeqNew(ALCSeq *seq, u8 *ptr);
void alCSPNew(ALCSPlayer *seqp, ALSeqpConfig *c);
void alCSPSetBank(ALCSPlayer *seqp, ALBank *b);
void alCSPSetChlPriority(ALCSPlayer *seqp, u8 chan, u8 priority);
void alCSPSetSeq(ALCSPlayer *seqp, ALCSeq *seq);
void alCSPPlay(ALCSPlayer *seqp);
s32 alCSPGetState(ALCSPlayer *seqp);
void alCSPSetVol(ALCSPlayer *seqp, s16 vol);
void alCSPStop(ALCSPlayer *seqp);
void alSndpNew(ALSndPlayer *sndp, ALSndpConfig *c);
s32 alSndpAllocate(ALSndPlayer *sndp, ALSound *sound);
void alSndpDeallocate(ALSndPlayer *sndp, s32 id);
void alSndpSetSound(ALSndPlayer *sndp, s32 id);
void alSndpPlay(ALSndPlayer *sndp);
void alSndpStop(ALSndPlayer *sndp);
s32 alSndpGetState(ALSndPlayer *sndp);
void alSndpSetPitch(ALSndPlayer *sndp, f32 pitch);
void alSndpSetPriority(ALSndPlayer *sndp, s32 id, u8 priority);
void alSndpSetVol(ALSndPlayer *sndp, s16 vol);
void alSndpSetPan(ALSndPlayer *sndp, ALPan pan);
void alSndpSetFXMix(ALSndPlayer *sndp, u8 mix);
void alInit(ALGlobals *g, ALSynConfig *c);
/* the PC version's soundtrack in place of a tune (port/src/pcmusic.cpp): told when the game plays, stops and
   sets the volume of its music */
void xg2_pcm_play(void);
void xg2_pcm_stop(void);
void xg2_pcm_vol(short vol);

void func_8007DA18(ALLink * P32 e) { alUnlink(e); }
void func_8007DA48(ALLink * P32 e, ALLink * P32 after) { alLink(e, after); }
void func_8007DAA4(ALGlobals * P32 g, ALSynConfig * P32 c) { alInit(g, c); }
void func_8007E074(ALCSeq * P32 seq, u8 * P32 data) { alCSeqNew(seq, data); }
void func_8007FBD8(ALCSPlayer * P32 p, ALSeqpConfig * P32 c) { alCSPNew(p, c); }
void func_8007E9D8(ALCSPlayer * P32 p, ALBank * P32 b) { alCSPSetBank(p, b); }
void func_8007EA18(ALCSPlayer * P32 p, u8 ch, u8 pri) { alCSPSetChlPriority(p, ch, pri); }
void func_8007EA68(ALCSPlayer * P32 p, ALCSeq * P32 s) { alCSPSetSeq(p, s); }
void func_8007E5E8(ALCSPlayer * P32 p) { alCSPPlay(p); xg2_pcm_play(); }
s32 func_8007E5D8(ALCSPlayer * P32 p) { return alCSPGetState(p); }
/* (s32, not s16: some of the game's files declare it so; cut here, as the N64 function did: tools/argwidth.py) */
void func_8007EAA8(ALCSPlayer * P32 p, s32 vol32) { s16 vol = (s16)vol32; alCSPSetVol(p, vol); xg2_pcm_vol(vol); }
void func_8007EAE8(ALCSPlayer * P32 p) { alCSPStop(p); xg2_pcm_stop(); }
void func_800822DC(ALSndPlayer * P32 p, ALSndpConfig * P32 c) { alSndpNew(p, c); }
s32 func_80082418(ALSndPlayer * P32 p, ALSound * P32 s) { return alSndpAllocate(p, s); }
void func_800824B8(ALSndPlayer * P32 p, s32 id) { alSndpDeallocate(p, id); }
void func_80082508(ALSndPlayer * P32 p, s32 id) { alSndpSetSound(p, id); }
void func_80082528(ALSndPlayer * P32 p) { alSndpPlay(p); }
void func_80082598(ALSndPlayer * P32 p) { alSndpStop(p); }
s32 func_800825E8(ALSndPlayer * P32 p) { return alSndpGetState(p); }
void func_80082608(ALSndPlayer * P32 p, f32 pitch) { alSndpSetPitch(p, pitch); }
void func_80082668(ALSndPlayer * P32 p, s32 id, u8 pri) { alSndpSetPriority(p, id, pri); }
void func_80082698(ALSndPlayer * P32 p, s16 vol) { alSndpSetVol(p, vol); }
void func_800826F8(ALSndPlayer * P32 p, u8 pan) { alSndpSetPan(p, pan); }
void func_80082758(ALSndPlayer * P32 p, u8 mix) { alSndpSetFXMix(p, mix); }
Acmd *P32 func_80082900(Acmd * P32 cmdList, s32 * P32 cmdLen, s16 * P32 outBuf, s32 outLen) {
    return (Acmd *P32)alAudioFrame(cmdList, cmdLen, outBuf, outLen);  /* (the end of the game's own list) */
}
