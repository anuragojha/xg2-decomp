/* PC port: libaudio's players - the compact MIDI sequence reader, the compact sequence player (music) with
 * its voice helpers, and the sound player (effects). Functional C written from the ROM's libaudio 2.0 code. */
#include "audio_al.h"
#include "romdata.h"

#include <string.h>

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define AL_EVTQ_END 0x7FFFFFFF

/* MIDI */
#define AL_MIDI_StatusMask 0xF0
#define AL_MIDI_ChannelMask 0x0F
#define AL_MIDI_NoteOff 0x80
#define AL_MIDI_NoteOn 0x90
#define AL_MIDI_PolyKeyPressure 0xA0
#define AL_MIDI_ControlChange 0xB0
#define AL_MIDI_ProgramChange 0xC0
#define AL_MIDI_ChannelPressure 0xD0
#define AL_MIDI_PitchBendChange 0xE0
#define AL_MIDI_Meta 0xFF
#define AL_MIDI_META_TEMPO 0x51
#define AL_MIDI_META_EOT 0x2F
#define AL_MIDI_VOLUME_CTRL 0x07
#define AL_MIDI_PAN_CTRL 0x0A
#define AL_MIDI_PRIORITY_CTRL 0x10
#define AL_MIDI_SUSTAIN_CTRL 0x40
#define AL_MIDI_FX1_CTRL 0x5B
#define AL_SUSTAIN 63
#define AL_CMIDI_BLOCK_CODE 0xFE
#define AL_CMIDI_LOOPSTART_CODE 0x2E
#define AL_CMIDI_LOOPEND_CODE 0x2D

static u32 rd32be(const void *p) {
    const u8 *b = (const u8 *)p;
    return ((u32)b[0] << 24) | ((u32)b[1] << 16) | ((u32)b[2] << 8) | b[3];
}

/* ================================================================ compact sequences (the data stays as loaded:
 * big-endian, read a byte at a time; the header words are read big-endian) */
static u8 __getTrackByte(ALCSeq *seq, u32 track) {
    u8 theByte;
    if (seq->curBULen[track]) {
        theByte = *seq->curBUPtr[track];
        seq->curBUPtr[track]++;
        seq->curBULen[track]--;
    } else {
        theByte = *seq->curLoc[track];
        seq->curLoc[track]++;
        if (theByte == AL_CMIDI_BLOCK_CODE) {
            u8 loBackUp, hiBackUp, theLen, nextByte;
            u32 backup;
            nextByte = *seq->curLoc[track];
            seq->curLoc[track]++;
            if (nextByte != AL_CMIDI_BLOCK_CODE) {
                /* a repeat of earlier bytes: offset back and length */
                hiBackUp = nextByte;
                loBackUp = *seq->curLoc[track];
                seq->curLoc[track]++;
                theLen = *seq->curLoc[track];
                seq->curLoc[track]++;
                backup = ((u32)hiBackUp << 8) + loBackUp;
                seq->curBUPtr[track] = seq->curLoc[track] - (backup + 4);
                seq->curBULen[track] = theLen;
                theByte = *seq->curBUPtr[track];
                seq->curBUPtr[track]++;
                seq->curBULen[track]--;
            }
        }
    }
    return theByte;
}

static u32 __readVarLen(ALCSeq *seq, u32 track) {
    u32 value = __getTrackByte(seq, track), c;
    if (value & 0x80) {
        value &= 0x7F;
        do {
            c = __getTrackByte(seq, track);
            value = (value << 7) + (c & 0x7F);
        } while (c & 0x80);
    }
    return value;
}

void alCSeqNew(ALCSeq *seq, u8 *ptr) { /* 8007E074 */
    u32 i, tmpOff;
    seq->base = (ALCMidiHdr *)ptr;
    seq->validTracks = 0;
    seq->lastDeltaTicks = 0;
    seq->lastTicks = 0;
    seq->deltaFlag = 1;
    for (i = 0; i < 16; i++) {
        seq->lastStatus[i] = 0;
        seq->curBUPtr[i] = 0;
        seq->curBULen[i] = 0;
        tmpOff = rd32be(&seq->base->trackOffset[i]);
        if (tmpOff) {
            seq->validTracks |= 1u << i;
            seq->curLoc[i] = ptr + tmpOff;
            seq->evtDeltaTicks[i] = __readVarLen(seq, i);
        } else {
            seq->curLoc[i] = 0;
        }
    }
    seq->qnpt = 1.0f / (f32)(s32)rd32be(&seq->base->division);
}

static void __alCSeqGetTrackEvent(ALCSeq *seq, u32 track, ALEvent *event) {
    u32 offset;
    u8 status, loopCt, curLpCt, *tmpPtr;

    status = __getTrackByte(seq, track);
    if (status == AL_MIDI_Meta) {
        u8 type = __getTrackByte(seq, track);
        if (type == AL_MIDI_META_TEMPO) {
            event->type = AL_TEMPO_EVT;
            event->msg.tempo.status = status;
            event->msg.tempo.type = type;
            event->msg.tempo.byte1 = __getTrackByte(seq, track);
            event->msg.tempo.byte2 = __getTrackByte(seq, track);
            event->msg.tempo.byte3 = __getTrackByte(seq, track);
            seq->lastStatus[track] = 0;
        } else if (type == AL_MIDI_META_EOT) {
            seq->validTracks ^= 1u << track;
            event->type = seq->validTracks ? AL_TRACK_END : AL_SEQ_END_EVT;
        } else if (type == AL_CMIDI_LOOPSTART_CODE) {
            __getTrackByte(seq, track);
            __getTrackByte(seq, track);
            seq->lastStatus[track] = 0;
            event->type = AL_CSP_LOOPSTART;
        } else if (type == AL_CMIDI_LOOPEND_CODE) {
            tmpPtr = seq->curLoc[track];
            loopCt = *tmpPtr++;
            curLpCt = *tmpPtr;
            if (curLpCt == 0) {
                *tmpPtr = loopCt;
                seq->curLoc[track] = tmpPtr + 5;
            } else {
                if (curLpCt != 0xFF) *tmpPtr = curLpCt - 1;
                tmpPtr++;
                offset = (u32)(*tmpPtr++) << 24;
                offset += (u32)(*tmpPtr++) << 16;
                offset += (u32)(*tmpPtr++) << 8;
                offset += *tmpPtr++;
                seq->curLoc[track] = tmpPtr - offset;
            }
            seq->lastStatus[track] = 0;
            event->type = AL_CSP_LOOPEND;
        }
    } else {
        event->type = AL_SEQ_MIDI_EVT;
        if (status & 0x80) {
            event->msg.midi.status = status;
            event->msg.midi.byte1 = __getTrackByte(seq, track);
            seq->lastStatus[track] = status;
        } else { /* running status */
            event->msg.midi.status = seq->lastStatus[track];
            event->msg.midi.byte1 = status;
        }
        if (((event->msg.midi.status & 0xF0) != AL_MIDI_ProgramChange) &&
            ((event->msg.midi.status & 0xF0) != AL_MIDI_ChannelPressure)) {
            event->msg.midi.byte2 = __getTrackByte(seq, track);
            if ((event->msg.midi.status & 0xF0) == AL_MIDI_NoteOn) {
                event->msg.midi.duration = __readVarLen(seq, track);
            }
        } else {
            event->msg.midi.byte2 = 0;
        }
    }
}

void alCSeqNextEvent(ALCSeq *seq, ALEvent *evt) { /* 8007DD7C */
    u32 i, firstTime = 0xFFFFFFFF, firstTrack = 0, lastTicks = seq->lastDeltaTicks;
    for (i = 0; i < 16; i++) {
        if ((seq->validTracks >> i) & 1) {
            if (seq->deltaFlag) seq->evtDeltaTicks[i] -= lastTicks;
            if (seq->evtDeltaTicks[i] < firstTime) {
                firstTime = seq->evtDeltaTicks[i];
                firstTrack = i;
            }
        }
    }
    __alCSeqGetTrackEvent(seq, firstTrack, evt);
    evt->msg.midi.ticks = firstTime;
    seq->lastTicks += firstTime;
    seq->lastDeltaTicks = firstTime;
    if (evt->type != AL_TRACK_END) seq->evtDeltaTicks[firstTrack] += __readVarLen(seq, firstTrack);
    seq->deltaFlag = 1;
}

static s32 __alCSeqNextDelta(ALCSeq *seq, s32 *pDeltaTicks) { /* 8007E464 */
    u32 i, firstTime = 0xFFFFFFFF, lastTicks = seq->lastDeltaTicks;
    if (!seq->validTracks) return 0;
    for (i = 0; i < 16; i++) {
        if ((seq->validTracks >> i) & 1) {
            if (seq->deltaFlag) seq->evtDeltaTicks[i] -= lastTicks;
            if (seq->evtDeltaTicks[i] < firstTime) firstTime = seq->evtDeltaTicks[i];
        }
    }
    seq->deltaFlag = 0;
    *pDeltaTicks = (s32)firstTime;
    return 1;
}

/* ================================================================ sequence player voice helpers */
static ALVoiceState *__mapVoice(ALCSPlayer *seqp, u8 key, u8 vel, u8 channel) { /* 80080438 */
    ALVoiceState *vs = seqp->vFreeList;
    if (vs) {
        seqp->vFreeList = vs->next;
        vs->next = 0;
        if (!seqp->vAllocHead) {
            seqp->vAllocHead = vs;
        } else {
            seqp->vAllocTail->next = vs;
        }
        seqp->vAllocTail = vs;
        vs->channel = channel;
        vs->key = key;
        vs->velocity = vel;
        vs->voice.clientPrivate = vs;
    }
    return vs;
}

static void __unmapVoice(ALCSPlayer *seqp, ALVoice *voice) { /* 800801B8 */
    ALVoiceState *prev = 0, *vs;
    for (vs = seqp->vAllocHead; vs != 0; vs = vs->next) {
        if (&vs->voice == voice) {
            if (prev) {
                prev->next = vs->next;
            } else {
                seqp->vAllocHead = vs->next;
            }
            if (vs == seqp->vAllocTail) seqp->vAllocTail = prev;
            vs->next = seqp->vFreeList;
            seqp->vFreeList = vs;
            return;
        }
        prev = vs;
    }
}

static ALVoiceState *__lookupVoice(ALCSPlayer *seqp, u8 key, u8 channel) { /* 800803C4 */
    ALVoiceState *vs;
    for (vs = seqp->vAllocHead; vs != 0; vs = vs->next) {
        if (vs->key == key && vs->channel == channel && vs->phase != AL_PHASE_RELEASE && vs->phase != AL_PHASE_SUSTREL) {
            return vs;
        }
    }
    return 0;
}

static ALSound *__lookupSoundQuick(ALCSPlayer *seqp, u8 key, u8 vel, u8 chan) { /* 800804A8 */
    ALInstrument *inst = seqp->chanState[chan].instrument;
    s32 l = 1, r = inst->soundCount, i;
    ALKeyMap *keymap;
    while (r >= l) {
        i = (l + r) / 2;
        keymap = inst->soundArray[i - 1]->keyMap;
        if (key >= keymap->keyMin && key <= keymap->keyMax && vel >= keymap->velocityMin && vel <= keymap->velocityMax) {
            return inst->soundArray[i - 1];
        } else if (key < keymap->keyMin || (vel < keymap->velocityMin && key <= keymap->keyMax)) {
            r = i - 1;
        } else {
            l = i + 1;
        }
    }
    return 0;
}

static s16 __vsVol(ALVoiceState *vs, ALCSPlayer *seqp) { /* 8007FF5C */
    u32 t1 = (vs->tremelo * vs->velocity * vs->envGain) >> 6;
    u32 t2 = (vs->sound->sampleVolume * seqp->vol * seqp->chanState[vs->channel].vol) >> 14;
    t1 *= t2;
    t1 >>= 15;
    return (s16)t1;
}

static ALMicroTime __vsDelta(ALVoiceState *vs, ALMicroTime t) { /* 8007FF38 */
    s32 delta = vs->envEndTime - t;
    return delta >= 0 ? delta : AL_GAIN_CHANGE_TIME;
}

static ALPan __vsPan(ALVoiceState *vs, ALCSPlayer *seqp) { /* 8008037C */
    s32 tmp = seqp->chanState[vs->channel].pan - AL_PAN_CENTER + vs->sound->samplePan;
    tmp = MAX(tmp, 0);
    tmp = MIN(tmp, 127);
    return (ALPan)tmp;
}

static void __seqpReleaseVoice(ALCSPlayer *seqp, ALVoice *voice, ALMicroTime deltaTime) { /* 8007FFE4 */
    ALEvent evt = {0};  /* every byte set: copies of it end up in the game's memory (port/src/testmode.cpp) */
    ALVoiceState *vs = (ALVoiceState *)voice->clientPrivate;

    if (vs->envPhase == AL_PHASE_ATTACK) { /* drop its pending envelope events */
        ALLink *thisNode = seqp->evtq.allocList.next, *nextNode;
        while (thisNode != 0) {
            ALEventListItem *thisItem = (ALEventListItem *)thisNode, *nextItem;
            nextNode = thisNode->next;
            nextItem = (ALEventListItem *)nextNode;
            if (thisItem->evt.type == AL_SEQP_ENV_EVT && thisItem->evt.msg.vol.voice == voice) {
                if (nextItem) nextItem->delta += thisItem->delta;
                alUnlink(thisNode);
                alLink(thisNode, &seqp->evtq.freeList);
            }
            thisNode = nextNode;
        }
    }
    vs->velocity = 0;
    vs->envPhase = AL_PHASE_RELEASE;
    vs->envGain = 0;
    vs->envEndTime = seqp->curTime + deltaTime;
    alSynSetPriority(seqp->drvr, voice, 0);
    alSynSetVol(seqp->drvr, voice, 0, deltaTime);
    evt.type = AL_NOTE_END_EVT;
    evt.msg.note.voice = voice;
    alEvtqPostEvent(&seqp->evtq, &evt, deltaTime);
}

static void __seqpStopOsc(ALCSPlayer *seqp, ALVoiceState *vs) { /* 800813E8: the game has no oscillators */
    (void)seqp;
    vs->flags = 0;
}

static void __resetPerfChanState(ALCSPlayer *seqp, s32 chan) { /* 8007FDFC */
    seqp->chanState[chan].fxId = 0;
    seqp->chanState[chan].fxmix = 0;
    seqp->chanState[chan].pan = AL_PAN_CENTER;
    seqp->chanState[chan].vol = 127;
    seqp->chanState[chan].priority = AL_DEFAULT_PRIORITY;
    seqp->chanState[chan].sustain = 0;
    seqp->chanState[chan].bendRange = 200;
    seqp->chanState[chan].pitchBend = 1.0f;
}

static void __setInstChanState(ALCSPlayer *seqp, ALInstrument *inst, s32 chan) { /* 8007FDA8 */
    seqp->chanState[chan].instrument = inst;
    seqp->chanState[chan].pan = inst->pan;
    seqp->chanState[chan].vol = inst->volume;
    seqp->chanState[chan].priority = inst->priority;
    seqp->chanState[chan].bendRange = inst->bendRange;
}

static void __initChanState(ALCSPlayer *seqp) { /* 800814EC */
    s32 i;
    for (i = 0; i < seqp->maxChannels; i++) {
        seqp->chanState[i].instrument = 0;
        __resetPerfChanState(seqp, i);
    }
}

static void __initFromBank(ALCSPlayer *seqp, ALBank *b) { /* 8007FE7C */
    s32 i;
    ALInstrument *inst = 0;
    for (i = 0; !inst; i++) inst = b->instArray[i];
    for (i = 0; i < seqp->maxChannels; i++) {
        __resetPerfChanState(seqp, i);
        __setInstChanState(seqp, inst, i);
    }
    if (b->percussion) {
        /* as the ROM does: resets the state one past the last channel (the heap block after it) */
        __resetPerfChanState(seqp, i);
        __setInstChanState(seqp, b->percussion, 9);
    }
}

/* ================================================================ compact sequence player */
static ALMicroTime __CSPVoiceHandler(void *node);
static void __CSPHandleMIDIMsg(ALCSPlayer *seqp, ALEvent *event);
static void __CSPHandleMetaMsg(ALCSPlayer *seqp, ALEvent *event);

const u8 *gXg2MusicVoices, *gXg2MusicVoicesEnd;
void alCSPNew(ALCSPlayer *seqp, ALSeqpConfig *c) { /* 8007FBD8 */
    s32 i;
    ALEventListItem *items;
    ALVoiceState *vs, *voices;
    ALHeap *hp = c->heap;

    seqp->bank = 0;
    seqp->target = 0;
    seqp->drvr = &alGlobals->drvr;
    seqp->chanMask = 0xFF;
    seqp->uspt = 488;
    seqp->nextDelta = 0;
    seqp->state = AL_STOPPED;
    seqp->vol = 0x7FFF;
    seqp->debugFlags = c->debugFlags;
    seqp->frameTime = AL_USEC_PER_FRAME;
    seqp->curTime = 0;
    seqp->initOsc = c->initOsc;
    seqp->updateOsc = c->updateOsc;
    seqp->stopOsc = c->stopOsc;
    seqp->nextEvent.type = AL_SEQP_API_EVT; /* starts the handler "spinning" */
    seqp->maxChannels = c->maxChannels;
    seqp->chanState = (ALChanState *)alHeapAlloc(hp, c->maxChannels, sizeof(ALChanState));
    __initChanState(seqp);

    voices = (ALVoiceState *)alHeapAlloc(hp, c->maxVoices, sizeof(ALVoiceState));
    /* PC port: the music's voices are these (pcmusic.cpp leaves them out of the mix while a PC track plays) */
    gXg2MusicVoices = (const u8 *)voices;
    gXg2MusicVoicesEnd = (const u8 *)(voices + c->maxVoices);
    seqp->vFreeList = 0;
    for (i = 0; i < c->maxVoices; i++) {
        vs = &voices[i];
        vs->next = seqp->vFreeList;
        seqp->vFreeList = vs;
    }
    seqp->vAllocHead = 0;
    seqp->vAllocTail = 0;

    items = (ALEventListItem *)alHeapAlloc(hp, c->maxEvents, sizeof(ALEventListItem));
    alEvtqNew(&seqp->evtq, items, c->maxEvents);

    seqp->node.next = 0;
    seqp->node.handler = __CSPVoiceHandler;
    seqp->node.clientData = seqp;
    alSynAddPlayer(&alGlobals->drvr, &seqp->node);
}

static void __setUsptFromTempo(ALCSPlayer *seqp, f32 tempo) { /* 8007EB88 */
    if (seqp->target) {
        seqp->uspt = (s32)(tempo * seqp->target->qnpt);
    } else {
        seqp->uspt = 488;
    }
}

static void __CSPPostNextSeqEvent(ALCSPlayer *seqp) { /* 8007EB18 */
    ALEvent evt = {0};  /* every byte set: copies of it end up in the game's memory (port/src/testmode.cpp) */
    s32 deltaTicks;
    if (seqp->state != AL_PLAYING || seqp->target == 0) return;
    if (!__alCSeqNextDelta(seqp->target, &deltaTicks)) return;
    evt.type = AL_SEQ_REF_EVT;
    alEvtqPostEvent(&seqp->evtq, &evt, deltaTicks * seqp->uspt);
}

static void __CSPHandleNextSeqEvent(ALCSPlayer *seqp) {
    ALEvent evt = {0};  /* every byte set: copies of it end up in the game's memory (port/src/testmode.cpp) */
    if (seqp->target == 0) return;
    alCSeqNextEvent(seqp->target, &evt);
    switch (evt.type) {
        case AL_SEQ_MIDI_EVT:
            __CSPHandleMIDIMsg(seqp, &evt);
            __CSPPostNextSeqEvent(seqp);
            break;
        case AL_TEMPO_EVT:
            __CSPHandleMetaMsg(seqp, &evt);
            __CSPPostNextSeqEvent(seqp);
            break;
        case AL_SEQ_END_EVT:
            seqp->state = AL_STOPPING;
            evt.type = AL_SEQP_STOP_EVT;
            alEvtqPostEvent(&seqp->evtq, &evt, AL_EVTQ_END);
            break;
        case AL_TRACK_END:
        case AL_CSP_LOOPSTART:
        case AL_CSP_LOOPEND:
            __CSPPostNextSeqEvent(seqp);
            break;
        default:
            break;
    }
}

static ALMicroTime __CSPVoiceHandler(void *node) { /* 8007F5C4 */
    ALCSPlayer *seqp = (ALCSPlayer *)node;
    ALEvent evt = {0};  /* every byte set: copies of it end up in the game's memory (port/src/testmode.cpp) */
    ALVoice *voice;
    ALMicroTime delta;
    ALVoiceState *vs;
    u8 chan;

    do {
        switch (seqp->nextEvent.type) {
            case AL_SEQ_REF_EVT:
                __CSPHandleNextSeqEvent(seqp);
                break;
            case AL_SEQP_API_EVT:
                evt.type = AL_SEQP_API_EVT;
                alEvtqPostEvent(&seqp->evtq, &evt, seqp->frameTime);
                break;
            case AL_NOTE_END_EVT:
                voice = seqp->nextEvent.msg.note.voice;
                alSynStopVoice(seqp->drvr, voice);
                alSynFreeVoice(seqp->drvr, voice);
                vs = (ALVoiceState *)voice->clientPrivate;
                if (vs->flags) __seqpStopOsc(seqp, vs);
                __unmapVoice(seqp, voice);
                break;
            case AL_SEQP_ENV_EVT:
                voice = seqp->nextEvent.msg.vol.voice;
                vs = (ALVoiceState *)voice->clientPrivate;
                if (vs->envPhase == AL_PHASE_ATTACK) vs->envPhase = AL_PHASE_DECAY;
                delta = seqp->nextEvent.msg.vol.delta;
                vs->envEndTime = seqp->curTime + delta;
                vs->envGain = seqp->nextEvent.msg.vol.vol;
                alSynSetVol(seqp->drvr, voice, __vsVol(vs, seqp), delta);
                break;
            case AL_TREM_OSC_EVT:
            case AL_VIB_OSC_EVT:
                break; /* no oscillators in this game */
            case AL_SEQP_MIDI_EVT:
            case AL_CSP_NOTEOFF_EVT:
                __CSPHandleMIDIMsg(seqp, &seqp->nextEvent);
                break;
            case AL_SEQP_META_EVT:
                __CSPHandleMetaMsg(seqp, &seqp->nextEvent);
                break;
            case AL_SEQP_VOL_EVT:
                seqp->vol = seqp->nextEvent.msg.spvol.vol;
                for (vs = seqp->vAllocHead; vs != 0; vs = vs->next) {
                    alSynSetVol(seqp->drvr, &vs->voice, __vsVol(vs, seqp), __vsDelta(vs, seqp->curTime));
                }
                break;
            case AL_SEQP_PLAY_EVT:
                if (seqp->state != AL_PLAYING) {
                    seqp->state = AL_PLAYING;
                    __CSPPostNextSeqEvent(seqp);
                }
                break;
            case AL_SEQP_STOP_EVT:
                if (seqp->state == AL_STOPPING) {
                    for (vs = seqp->vAllocHead; vs != 0; vs = seqp->vAllocHead) {
                        alSynStopVoice(seqp->drvr, &vs->voice);
                        alSynFreeVoice(seqp->drvr, &vs->voice);
                        if (vs->flags) __seqpStopOsc(seqp, vs);
                        __unmapVoice(seqp, &vs->voice);
                    }
                    seqp->state = AL_STOPPED;
                }
                break;
            case AL_SEQP_STOPPING_EVT:
                if (seqp->state == AL_PLAYING) {
                    /* drop the sequence's pending events and release its notes */
                    alEvtqFlushType(&seqp->evtq, AL_SEQ_REF_EVT);
                    alEvtqFlushType(&seqp->evtq, AL_CSP_NOTEOFF_EVT);
                    for (vs = seqp->vAllocHead; vs != 0; vs = vs->next) {
                        __seqpReleaseVoice(seqp, &vs->voice, vs->sound->envelope->releaseTime);
                    }
                    evt.type = AL_SEQP_STOP_EVT;
                    alEvtqPostEvent(&seqp->evtq, &evt, AL_EVTQ_END);
                    seqp->state = AL_STOPPING;
                }
                break;
            case AL_SEQP_PRIORITY_EVT:
                chan = seqp->nextEvent.msg.sppriority.chan;
                seqp->chanState[chan].priority = seqp->nextEvent.msg.sppriority.priority;
                break;
            case AL_SEQP_SEQ_EVT:
                seqp->target = (ALCSeq *)seqp->nextEvent.msg.spseq.seq;
                __setUsptFromTempo(seqp, 500000.0f);
                if (seqp->bank) __initFromBank(seqp, seqp->bank);
                break;
            case AL_SEQP_BANK_EVT:
                seqp->bank = seqp->nextEvent.msg.spbank.bank;
                __initFromBank(seqp, seqp->bank);
                break;
            default:
                break;
        }
        seqp->nextDelta = alEvtqNextEvent(&seqp->evtq, &seqp->nextEvent);
    } while (seqp->nextDelta == 0);

    seqp->curTime += seqp->nextDelta;
    return seqp->nextDelta;
}

static void __CSPHandleMIDIMsg(ALCSPlayer *seqp, ALEvent *event) { /* 8007ED94 */
    ALVoice *voice;
    ALVoiceState *vs, *vstate;
    s32 status;
    u8 chan, key, vel, byte1, byte2;
    ALMIDIEvent *midi = &event->msg.midi;
    s16 vol;
    ALEvent evt = {0};  /* every byte set: copies of it end up in the game's memory (port/src/testmode.cpp) */
    ALMicroTime deltaTime;
    ALPan pan;

    status = midi->status & AL_MIDI_StatusMask;
    chan = midi->status & AL_MIDI_ChannelMask;
    byte1 = key = midi->byte1;
    byte2 = vel = midi->byte2;

    switch (status) {
        case AL_MIDI_NoteOn:
            if (vel != 0) {
                ALVoiceConfig config;
                ALSound *sound;
                s16 cents;
                f32 pitch;
                u8 fxmix;

                if (seqp->state != AL_PLAYING) break;
                sound = __lookupSoundQuick(seqp, key, vel, chan);
                if (!sound) break;
                config.priority = seqp->chanState[chan].priority;
                config.fxBus = 0;
                config.unityPitch = 0;
                vstate = __mapVoice(seqp, key, vel, chan);
                if (!vstate) break;
                voice = &vstate->voice;
                alSynAllocVoice(seqp->drvr, voice, &config);

                vstate->sound = sound;
                vstate->envPhase = AL_PHASE_ATTACK;
                vstate->phase = seqp->chanState[chan].sustain > AL_SUSTAIN ? AL_PHASE_SUSTAIN : AL_PHASE_NOTEON;
                cents = (key - sound->keyMap->keyBase) * 100 + sound->keyMap->detune;
                vstate->pitch = alCents2Ratio(cents);
                vstate->envGain = sound->envelope->attackVolume;
                vstate->envEndTime = seqp->curTime + sound->envelope->attackTime;
                vstate->flags = 0;
                /* libultra's (u8)(f32)AL_VOL_FULL: 32767.0 into a byte, which C leaves undefined. The N64 converts to
                   a 32-bit integer and stores its low byte (cvt.w.s, sb), as MSVC's code does: 0xFF. Clang worked the
                   constant out at compile time as "no value" and stored 0 (the Linux build's first replay difference) */
                vstate->tremelo = (u8)(s32)(f32)AL_VOL_FULL;
                vstate->vibrato = 1.0f;

                pitch = vstate->pitch * seqp->chanState[chan].pitchBend * vstate->vibrato;
                fxmix = seqp->chanState[chan].fxmix;
                pan = __vsPan(vstate, seqp);
                vol = __vsVol(vstate, seqp);
                deltaTime = sound->envelope->attackTime;
                alSynStartVoiceParams(seqp->drvr, voice, sound->wavetable, pitch, vol, pan, fxmix, deltaTime);

                evt.type = AL_SEQP_ENV_EVT;
                evt.msg.vol.voice = voice;
                evt.msg.vol.vol = sound->envelope->decayVolume;
                evt.msg.vol.delta = sound->envelope->decayTime;
                alEvtqPostEvent(&seqp->evtq, &evt, sound->envelope->attackTime);

                if (midi->duration) {
                    evt.type = AL_CSP_NOTEOFF_EVT;
                    evt.msg.midi.status = chan | AL_MIDI_NoteOff;
                    evt.msg.midi.byte1 = key;
                    evt.msg.midi.byte2 = 0;
                    deltaTime = seqp->uspt * midi->duration;
                    alEvtqPostEvent(&seqp->evtq, &evt, deltaTime);
                }
                break;
            }
            /* fall through: note on with velocity 0 */
        case AL_MIDI_NoteOff:
            vstate = __lookupVoice(seqp, key, chan);
            if (!vstate) break;
            if (vstate->phase == AL_PHASE_SUSTAIN) {
                vstate->phase = AL_PHASE_SUSTREL;
            } else {
                vstate->phase = AL_PHASE_RELEASE;
                __seqpReleaseVoice(seqp, &vstate->voice, vstate->sound->envelope->releaseTime);
            }
            break;
        case AL_MIDI_PolyKeyPressure:
            vstate = __lookupVoice(seqp, key, chan);
            if (!vstate) break;
            vstate->velocity = byte2;
            alSynSetVol(seqp->drvr, &vstate->voice, __vsVol(vstate, seqp), __vsDelta(vstate, seqp->curTime));
            break;
        case AL_MIDI_ChannelPressure:
            for (vs = seqp->vAllocHead; vs != 0; vs = vs->next) {
                if (vs->channel == chan) {
                    vs->velocity = byte1;
                    alSynSetVol(seqp->drvr, &vs->voice, __vsVol(vs, seqp), __vsDelta(vs, seqp->curTime));
                }
            }
            break;
        case AL_MIDI_ControlChange:
            switch (byte1) {
                case AL_MIDI_PAN_CTRL:
                    seqp->chanState[chan].pan = byte2;
                    for (vs = seqp->vAllocHead; vs != 0; vs = vs->next) {
                        if (vs->channel == chan) alSynSetPan(seqp->drvr, &vs->voice, __vsPan(vs, seqp));
                    }
                    break;
                case AL_MIDI_VOLUME_CTRL:
                    seqp->chanState[chan].vol = byte2;
                    for (vs = seqp->vAllocHead; vs != 0; vs = vs->next) {
                        if (vs->channel == chan && vs->envPhase != AL_PHASE_RELEASE) {
                            alSynSetVol(seqp->drvr, &vs->voice, __vsVol(vs, seqp), __vsDelta(vs, seqp->curTime));
                        }
                    }
                    break;
                case AL_MIDI_PRIORITY_CTRL:
                    seqp->chanState[chan].priority = byte2;
                    break;
                case AL_MIDI_SUSTAIN_CTRL:
                    seqp->chanState[chan].sustain = byte2;
                    for (vs = seqp->vAllocHead; vs != 0; vs = vs->next) {
                        if (vs->channel == chan && vs->phase != AL_PHASE_RELEASE) {
                            if (byte2 > AL_SUSTAIN) {
                                if (vs->phase == AL_PHASE_NOTEON) vs->phase = AL_PHASE_SUSTAIN;
                            } else {
                                if (vs->phase == AL_PHASE_SUSTAIN) {
                                    vs->phase = AL_PHASE_NOTEON;
                                } else if (vs->phase == AL_PHASE_SUSTREL) {
                                    vs->phase = AL_PHASE_RELEASE;
                                    __seqpReleaseVoice(seqp, &vs->voice, vs->sound->envelope->releaseTime);
                                }
                            }
                        }
                    }
                    break;
                case AL_MIDI_FX1_CTRL:
                    seqp->chanState[chan].fxmix = byte2;
                    for (vs = seqp->vAllocHead; vs != 0; vs = vs->next) {
                        if (vs->channel == chan) alSynSetFXMix(seqp->drvr, &vs->voice, byte2);
                    }
                    break;
                default:
                    break;
            }
            break;
        case AL_MIDI_ProgramChange:
            if (key < seqp->bank->instCount) __setInstChanState(seqp, seqp->bank->instArray[key], chan);
            break;
        case AL_MIDI_PitchBendChange: {
            s32 bendVal = ((byte2 << 7) + byte1) - 8192;
            s32 cents = (seqp->chanState[chan].bendRange * bendVal) / 8192;
            f32 bendRatio = alCents2Ratio(cents);
            seqp->chanState[chan].pitchBend = bendRatio;
            for (vs = seqp->vAllocHead; vs != 0; vs = vs->next) {
                if (vs->channel == chan) alSynSetPitch(seqp->drvr, &vs->voice, vs->pitch * bendRatio * vs->vibrato);
            }
            break;
        }
        default:
            break;
    }
}

static void __CSPRepostEvent(ALEventQueue *evtq, ALEventListItem *item) {
    ALLink *node;
    ALEventListItem *nextItem;
    for (node = &evtq->allocList; node != 0; node = node->next) {
        if (!node->next) {
            alLink(&item->node, node);
            break;
        }
        nextItem = (ALEventListItem *)node->next;
        if (item->delta < nextItem->delta) {
            nextItem->delta -= item->delta;
            alLink(&item->node, node);
            break;
        }
        item->delta -= nextItem->delta;
    }
}

static void __CSPHandleMetaMsg(ALCSPlayer *seqp, ALEvent *event) { /* 8007EBC4 */
    ALTempoEvent *tevt = &event->msg.tempo;
    s32 tempo, oldUspt;
    u32 ticks;
    ALMicroTime tempDelta, curDelta = 0;
    ALEventListItem *thisNode, *nextNode, *firstTemp = 0;

    if (tevt->status != AL_MIDI_Meta || tevt->type != AL_MIDI_META_TEMPO) return;
    oldUspt = seqp->uspt;
    tempo = (tevt->byte1 << 16) | (tevt->byte2 << 8) | tevt->byte3;
    __setUsptFromTempo(seqp, (f32)tempo);

    /* pending note-offs were timed with the old tempo: take them out and re-time them */
    thisNode = (ALEventListItem *)seqp->evtq.allocList.next;
    while (thisNode) {
        curDelta += thisNode->delta;
        nextNode = (ALEventListItem *)thisNode->node.next;
        if (thisNode->evt.type == AL_CSP_NOTEOFF_EVT) {
            alUnlink(&thisNode->node);
            if (firstTemp) {
                alLink(&thisNode->node, &firstTemp->node);
            } else {
                thisNode->node.next = 0;
                thisNode->node.prev = 0;
                firstTemp = thisNode;
            }
            tempDelta = curDelta;
            if (nextNode) {
                curDelta -= thisNode->delta;
                nextNode->delta += thisNode->delta;
            }
            thisNode->delta = tempDelta;
        }
        thisNode = nextNode;
    }
    thisNode = firstTemp;
    while (thisNode) {
        nextNode = (ALEventListItem *)thisNode->node.next;
        ticks = thisNode->delta / oldUspt;
        thisNode->delta = ticks * seqp->uspt;
        __CSPRepostEvent(&seqp->evtq, thisNode);
        thisNode = nextNode;
    }
}

/* the player API: each posts an event for the handler */
static void __cspPost(ALCSPlayer *seqp, ALEvent *evt) {
    alEvtqPostEvent(&seqp->evtq, evt, 0);
}
void alCSPSetBank(ALCSPlayer *seqp, ALBank *b) { /* 8007E9D8 */
    ALEvent evt = {0};  /* every byte set: copies of it end up in the game's memory (port/src/testmode.cpp) */
    evt.type = AL_SEQP_BANK_EVT;
    evt.msg.spbank.bank = b;
    __cspPost(seqp, &evt);
}
void alCSPSetChlPriority(ALCSPlayer *seqp, u8 chan, u8 priority) { /* 8007EA18 */
    ALEvent evt = {0};  /* every byte set: copies of it end up in the game's memory (port/src/testmode.cpp) */
    evt.type = AL_SEQP_PRIORITY_EVT;
    evt.msg.sppriority.chan = chan;
    evt.msg.sppriority.priority = priority;
    __cspPost(seqp, &evt);
}
void alCSPSetSeq(ALCSPlayer *seqp, ALCSeq *seq) { /* 8007EA68 */
    ALEvent evt = {0};  /* every byte set: copies of it end up in the game's memory (port/src/testmode.cpp) */
    evt.type = AL_SEQP_SEQ_EVT;
    evt.msg.spseq.seq = seq;
    __cspPost(seqp, &evt);
}
void alCSPPlay(ALCSPlayer *seqp) { /* 8007E5E8 */
    ALEvent evt = {0};  /* every byte set: copies of it end up in the game's memory (port/src/testmode.cpp) */
    evt.type = AL_SEQP_PLAY_EVT;
    __cspPost(seqp, &evt);
}
s32 alCSPGetState(ALCSPlayer *seqp) { /* 8007E5D8 */
    return seqp->state;
}
void alCSPSetVol(ALCSPlayer *seqp, s16 vol) { /* 8007EAA8 */
    ALEvent evt = {0};  /* every byte set: copies of it end up in the game's memory (port/src/testmode.cpp) */
    evt.type = AL_SEQP_VOL_EVT;
    evt.msg.spvol.vol = vol;
    __cspPost(seqp, &evt);
}
void alCSPStop(ALCSPlayer *seqp) { /* 8007EAE8 */
    ALEvent evt = {0};  /* every byte set: copies of it end up in the game's memory (port/src/testmode.cpp) */
    evt.type = AL_SEQP_STOPPING_EVT;
    __cspPost(seqp, &evt);
}

/* ================================================================ sound player (this ROM's early 2.0 version) */
enum { SNDP_PLAY, SNDP_STOP, SNDP_PAN, SNDP_VOL, SNDP_PITCH, SNDP_API, SNDP_DECAY, SNDP_END, SNDP_FX };
static f32 sMinPitch = 0.0f;
static f64 sMinPitchTest = 0.0;

static ALMicroTime __timeOverPitch(s32 t, f32 pitch) {
    f64 d = (f64)((f32)t / pitch);
    return d > 2147483647.0 ? 0x7FFFFFFF : (ALMicroTime)d;
}

static ALPan __sndPan(ALSoundState *state, ALSound *snd) {
    s16 v = (s16)(state->pan + snd->samplePan - AL_PAN_CENTER);
    if (v <= 0) v = 0;
    return v < 127 ? (ALPan)v : 127;
}

/* drop the queued events of one sound (80081D08) */
static void __removeEvents(ALEventQueue *evtq, ALSoundState *state) {
    ALLink *thisNode = evtq->allocList.next, *nextNode;
    while (thisNode) {
        ALEventListItem *thisItem = (ALEventListItem *)thisNode;
        nextNode = thisNode->next;
        if (thisItem->evt.msg.snd.state == state) {
            if (nextNode) ((ALEventListItem *)nextNode)->delta += thisItem->delta;
            alUnlink(thisNode);
            alLink(thisNode, &evtq->freeList);
        }
        thisNode = nextNode;
    }
}

static void __sndpPost(ALSndPlayer *sndp, s16 type, s32 data, ALMicroTime delta) {
    ALEvent evt = {0};  /* every byte set: copies of it end up in the game's memory (port/src/testmode.cpp) */
    evt.type = type;
    evt.msg.snd.state = (ALSoundState *)sndp->sndState + sndp->target;
    evt.msg.snd.data = data;
    alEvtqPostEvent(&sndp->evtq, &evt, delta);
}

static void __sndpHandleEvent(ALSndPlayer *sndp, ALEvent *event) {
    ALSoundState *state = event->msg.snd.state;
    ALSound *snd = state->sound;
    ALVoiceConfig vc;
    ALEvent evt = {0};  /* every byte set: copies of it end up in the game's memory (port/src/testmode.cpp) */
    ALMicroTime delta;
    s16 vol;

    switch (event->type) {
        case SNDP_PLAY:
            if (state->state != AL_STOPPED || !snd) break;
            vc.fxBus = 0;
            vc.priority = state->priority;
            vc.unityPitch = 0;
            alSynAllocVoice(sndp->drvr, &state->voice, &vc);
            vol = (s16)((snd->envelope->attackVolume * state->vol) / 127);
            alSynStartVoice(sndp->drvr, &state->voice, snd->wavetable);
            state->state = AL_PLAYING;
            alSynSetPan(sndp->drvr, &state->voice, __sndPan(state, snd));
            alSynSetVol(sndp->drvr, &state->voice, vol, snd->envelope->attackTime);
            alSynSetPitch(sndp->drvr, &state->voice, state->pitch);
            alSynSetFXMix(sndp->drvr, &state->voice, state->fxMix);
            evt.type = SNDP_DECAY;
            evt.msg.snd.state = state;
            alEvtqPostEvent(&sndp->evtq, &evt, __timeOverPitch(snd->envelope->attackTime, state->pitch));
            break;
        case SNDP_STOP:
            if (state->state != AL_PLAYING || !snd) break;
            delta = __timeOverPitch(snd->envelope->releaseTime, state->pitch);
            alSynSetVol(sndp->drvr, &state->voice, 0, delta);
            if (delta) {
                evt.type = SNDP_END;
                evt.msg.snd.state = state;
                alEvtqPostEvent(&sndp->evtq, &evt, delta);
                state->state = AL_STOPPING;
            } else {
                alSynStopVoice(sndp->drvr, &state->voice);
                alSynFreeVoice(sndp->drvr, &state->voice);
                __removeEvents(&sndp->evtq, state);
                state->state = AL_STOPPED;
            }
            break;
        case SNDP_PAN:
            state->pan = (ALPan)event->msg.snd.data;
            if (state->state == AL_PLAYING && snd) alSynSetPan(sndp->drvr, &state->voice, __sndPan(state, snd));
            break;
        case SNDP_PITCH: {
            union { f32 f; s32 i; } p;
            p.i = event->msg.snd.data;
            state->pitch = p.f;
            if ((f64)state->pitch < sMinPitchTest) state->pitch = sMinPitch;
            if (state->state == AL_PLAYING) alSynSetPitch(sndp->drvr, &state->voice, state->pitch);
            break;
        }
        case SNDP_FX:
            state->fxMix = (u8)event->msg.snd.data;
            if (state->state == AL_PLAYING) alSynSetFXMix(sndp->drvr, &state->voice, state->fxMix);
            break;
        case SNDP_VOL:
            state->vol = (s16)event->msg.snd.data;
            if (state->state == AL_PLAYING && snd) {
                alSynSetVol(sndp->drvr, &state->voice, (s16)((snd->envelope->decayVolume * state->vol) / 127), 1000);
            }
            break;
        case SNDP_DECAY:
            if (snd->envelope->decayTime == -1) break;
            vol = (s16)((snd->envelope->decayVolume * state->vol) / 127);
            delta = __timeOverPitch(snd->envelope->decayTime, state->pitch);
            alSynSetVol(sndp->drvr, &state->voice, vol, delta);
            evt.type = SNDP_STOP;
            evt.msg.snd.state = state;
            alEvtqPostEvent(&sndp->evtq, &evt, delta);
            break;
        case SNDP_END:
            alSynStopVoice(sndp->drvr, &state->voice);
            alSynFreeVoice(sndp->drvr, &state->voice);
            __removeEvents(&sndp->evtq, state);
            state->state = AL_STOPPED;
            break;
    }
}

static ALMicroTime __sndpVoiceHandler(void *node) { /* 80081D94 */
    ALSndPlayer *sndp = (ALSndPlayer *)node;
    ALEvent evt = {0};  /* every byte set: copies of it end up in the game's memory (port/src/testmode.cpp) */
    do {
        if (sndp->nextEvent.type == SNDP_API) {
            evt.type = SNDP_API;
            alEvtqPostEvent(&sndp->evtq, &evt, sndp->frameTime);
        } else {
            __sndpHandleEvent(sndp, &sndp->nextEvent);
        }
        sndp->nextDelta = alEvtqNextEvent(&sndp->evtq, &sndp->nextEvent);
    } while (sndp->nextDelta == 0);
    sndp->curTime += sndp->nextDelta;
    return sndp->nextDelta;
}

void alSndpNew(ALSndPlayer *sndp, ALSndpConfig *c) { /* 800822DC */
    ALSoundState *sState;
    ALEvent evt = {0};  /* every byte set: copies of it end up in the game's memory (port/src/testmode.cpp) */
    s32 i;
    const u8 *k;

    /* the pitch floor the ROM's handler uses (its constants at 8004CE98 / 8004CEA0) */
    if ((k = xg2_image(0x8004CE98, 12)) != 0) {
        u8 b[8];
        f64 d;
        f32 f;
        for (i = 0; i < 8; i++) b[i] = k[7 - i];
        memcpy(&d, b, 8);
        for (i = 0; i < 4; i++) b[i] = k[11 - i];
        memcpy(&f, b, 4);
        sMinPitchTest = d;
        sMinPitch = f;
    }

    sndp->target = -1;
    sndp->frameTime = AL_USEC_PER_FRAME;
    sndp->maxSounds = c->maxSounds;
    sState = (ALSoundState *)alHeapAlloc(c->heap, 1, c->maxSounds * sizeof(ALSoundState));
    sndp->sndState = sState;
    for (i = 0; i < c->maxSounds; i++) sState[i].sound = 0;
    alEvtqNew(&sndp->evtq, (ALEventListItem *)alHeapAlloc(c->heap, 1, c->maxEvents * sizeof(ALEventListItem)), c->maxEvents);
    sndp->node.next = 0;
    sndp->node.handler = __sndpVoiceHandler;
    sndp->node.clientData = sndp;
    sndp->drvr = &alGlobals->drvr;
    alSynAddPlayer(sndp->drvr, &sndp->node);
    evt.type = SNDP_API;
    alEvtqPostEvent(&sndp->evtq, &evt, sndp->frameTime);
    sndp->nextDelta = alEvtqNextEvent(&sndp->evtq, &sndp->nextEvent);
}

s32 alSndpAllocate(ALSndPlayer *sndp, ALSound *sound) { /* 80082418 */
    ALSoundState *sState = (ALSoundState *)sndp->sndState;
    s32 i;
    for (i = 0; i < sndp->maxSounds; i++) {
        if (sState[i].sound == 0) {
            sState[i].sound = sound;
            sState[i].priority = AL_DEFAULT_PRIORITY;
            sState[i].state = AL_STOPPED;
            sState[i].pitch = 1.0f;
            sState[i].pan = AL_PAN_CENTER;
            sState[i].fxMix = 0;
            sState[i].vol = (s16)((sound->sampleVolume * AL_VOL_FULL) / 127);
            return i;
        }
    }
    return -1;
}

void alSndpDeallocate(ALSndPlayer *sndp, s32 id) { /* 800824B8 */
    ALSoundState *sState = (ALSoundState *)sndp->sndState + (s16)id;
    if (sState->state == AL_STOPPED) {
        sState->sound = 0;
        if ((s16)id == sndp->target) sndp->target = -1;
    }
}

void alSndpSetSound(ALSndPlayer *sndp, s32 id) { /* 80082508 */
    sndp->target = (s16)id;
}

void alSndpPlay(ALSndPlayer *sndp) { /* 80082528 */
    ALSoundState *sState = (ALSoundState *)sndp->sndState + sndp->target;
    if (sState->state == AL_STOPPED) __sndpPost(sndp, SNDP_PLAY, 0, 0);
}

void alSndpStop(ALSndPlayer *sndp) { /* 80082598 */
    __sndpPost(sndp, SNDP_STOP, 0, 0);
}

s32 alSndpGetState(ALSndPlayer *sndp) { /* 800825E8 */
    return ((ALSoundState *)sndp->sndState + sndp->target)->state;
}

void alSndpSetPitch(ALSndPlayer *sndp, f32 pitch) { /* 80082608 */
    union { f32 f; s32 i; } p;
    p.f = pitch;
    __sndpPost(sndp, SNDP_PITCH, p.i, 0);
}

void alSndpSetPriority(ALSndPlayer *sndp, s32 id, u8 priority) { /* 80082668 */
    ((ALSoundState *)sndp->sndState + (s16)id)->priority = priority;
}

void alSndpSetVol(ALSndPlayer *sndp, s16 vol) { /* 80082698 */
    __sndpPost(sndp, SNDP_VOL, vol, 0);
}

void alSndpSetPan(ALSndPlayer *sndp, ALPan pan) { /* 800826F8 */
    __sndpPost(sndp, SNDP_PAN, (s8)pan, 0);
}

void alSndpSetFXMix(ALSndPlayer *sndp, u8 mix) { /* 80082758 */
    __sndpPost(sndp, SNDP_FX, (s8)mix, 0);
}
