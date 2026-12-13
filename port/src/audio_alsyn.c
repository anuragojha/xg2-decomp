/* PC port: libaudio core - heap, lists, event queues, the synthesizer driver and its voice calls.
 * Functional C written from the ROM's libaudio 2.0 code (the addresses are the N64 functions they replace). */
#include "audio_al.h"

#include <math.h>
#include <stddef.h>
#include <string.h>

ALGlobals *P32 alGlobals = 0;  /* (as audio_al.h declares it: 4 bytes, the game's own slot size) */

void alLink(ALLink *ln, ALLink *to) { /* 8007DA48 */
    ln->next = to->next;
    ln->prev = to;
    if (to->next) to->next->prev = ln;
    to->next = ln;
}

void alUnlink(ALLink *ln) { /* 8007DA18 */
    if (ln->next) ln->next->prev = ln->prev;
    if (ln->prev) ln->prev->next = ln->next;
}

void *alHeapDBAlloc(u8 *file, s32 line, ALHeap *hp, s32 num, s32 size) { /* 8007FD48 */
    s32 bytes = (num * size + AL_CACHE_ALIGN) & ~AL_CACHE_ALIGN;
    u8 *ptr = 0;
    (void)file;
    (void)line;
    if (hp->cur + bytes <= hp->base + hp->len) {
        ptr = hp->cur;
        hp->cur += bytes;
    }
    hp->count++;
    return ptr;
}

void alCopy(void *src, void *dest, s32 len) { /* 8007E958 */
    memcpy(dest, src, (size_t)len);
}

/* ---------------------------------------------------------------- event queues */
void alEvtqNew(ALEventQueue *evtq, ALEventListItem *items, s32 itemCount) { /* 8007E8E4 */
    s32 i;
    evtq->eventCount = 0;
    evtq->allocList.next = evtq->allocList.prev = 0;
    evtq->freeList.next = evtq->freeList.prev = 0;
    for (i = 0; i < itemCount; i++) alLink(&items[i].node, &evtq->freeList);
}

ALMicroTime alEvtqNextEvent(ALEventQueue *evtq, ALEvent *evt) { /* 8007E858 */
    ALEventListItem *item = (ALEventListItem *)evtq->allocList.next;
    ALMicroTime delta;
    if (item) {
        alUnlink(&item->node);
        alCopy(&item->evt, evt, sizeof(*evt));
        alLink(&item->node, &evtq->freeList);
        delta = item->delta;
    } else {
        evt->type = -1;
        delta = 0;
    }
    return delta;
}

void alEvtqPostEvent(ALEventQueue *evtq, ALEvent *evt, ALMicroTime delta) { /* 8007E734 */
    ALEventListItem *item, *nextItem;
    ALLink *node;
    s32 postAtEnd = 0;
    item = (ALEventListItem *)evtq->freeList.next;
    if (!item) return;
    alUnlink(&item->node);
    alCopy(evt, &item->evt, sizeof(*evt));
    /* the two bytes after the s16 type are padding, copied from the caller's stack: zeroed, so the game's memory is
       the same on every run (replay tests compare it: port/src/testmode.cpp) */
    ((u8 *)&item->evt)[2] = ((u8 *)&item->evt)[3] = 0;
    if (delta == 0x7FFFFFFF) postAtEnd = -1;
    for (node = &evtq->allocList; node != 0; node = node->next) {
        if (!node->next) {
            item->delta = postAtEnd ? 0 : delta;
            alLink(&item->node, node);
            break;
        }
        nextItem = (ALEventListItem *)node->next;
        if (delta < nextItem->delta) {
            item->delta = delta;
            nextItem->delta -= delta;
            alLink(&item->node, node);
            break;
        }
        delta -= nextItem->delta;
    }
}

void alEvtqFlush(ALEventQueue *evtq) { /* 8007E6C4 */
    ALLink *thisNode = evtq->allocList.next, *nextNode;
    while (thisNode) {
        nextNode = thisNode->next;
        alUnlink(thisNode);
        alLink(thisNode, &evtq->freeList);
        thisNode = nextNode;
    }
}

void alEvtqFlushType(ALEventQueue *evtq, s16 type) { /* 8007E618 */
    ALLink *thisNode = evtq->allocList.next, *nextNode;
    ALEventListItem *thisItem, *nextItem;
    while (thisNode) {
        nextNode = thisNode->next;
        thisItem = (ALEventListItem *)thisNode;
        nextItem = (ALEventListItem *)nextNode;
        if (thisItem->evt.type == type) {
            if (nextItem) nextItem->delta += thisItem->delta;
            alUnlink(thisNode);
            alLink(thisNode, &evtq->freeList);
        }
        thisNode = nextNode;
    }
}

/* ---------------------------------------------------------------- parameters, physical voices */
ALParam *__allocParam(void) { /* 800828C8 */
    ALParam *update = 0;
    ALSynth *drvr = &alGlobals->drvr;
    if (drvr->paramList) {
        update = drvr->paramList;
        drvr->paramList = drvr->paramList->next;
        update->next = 0;
    }
    return update;
}

void __freeParam(ALParam *param) { /* 800828B0 */
    ALSynth *drvr = &alGlobals->drvr;
    param->next = drvr->paramList;
    drvr->paramList = param;
}

void _freePVoice(ALSynth *drvr, PVoice *pvoice) { /* 80082818 */
    alUnlink((ALLink *)pvoice);
    alLink((ALLink *)pvoice, &drvr->pLameList);
}

void _collectPVoices(ALSynth *drvr) { /* 80082850 */
    ALLink *dl;
    while ((dl = drvr->pLameList.next) != 0) {
        alUnlink(dl);
        alLink(dl, &drvr->pFreeList);
    }
}

s32 _timeToSamples(ALSynth *synth, s32 micros) { /* 800827C0 */
    return (s32)((f32)micros * synth->outputRate / 1000000.0f + 0.5f) & ~0xF;
}

static s32 _timeToSamplesNoRound(ALSynth *synth, s32 micros) {
    return (s32)((f32)micros * synth->outputRate / 1000000.0f + 0.5f);
}

ALMicroTime _samplesToTime(ALSynth *synth, s32 samples) {
    return (ALMicroTime)((f32)samples * 1000000.0f / synth->outputRate);
}

f32 alCents2Ratio(s32 cents) { /* 80086698 */
    f32 x, ratio = 1.0f;
    if (cents >= 0) {
        x = 1.00057779f; /* 2^(1/1200) */
    } else {
        x = 0.9994225441f;
        cents = -cents;
    }
    while (cents) {
        if (cents & 1) ratio *= x;
        x *= x;
        cents >>= 1;
    }
    return ratio;
}

/* ---------------------------------------------------------------- driver */
void alInit(ALGlobals *g, ALSynConfig *c) { /* 8007DAA4 */
    if (!alGlobals) {
        alGlobals = g;
        alSynNew(&alGlobals->drvr, c);
    }
}

void alClose(ALGlobals *glob) { /* 8007DA6C */
    if (alGlobals) {
        alGlobals = 0;
    }
    (void)glob;
}

void alSynNew(ALSynth *drvr, ALSynConfig *c) { /* 80082B98 */
    s32 i;
    PVoice *pv, *pvoices;
    ALHeap *hp = c->heap;
    ALSave *save;
    ALParam *params, *paramPtr;

    drvr->head = 0;
    drvr->numPVoices = c->maxPVoices;
    drvr->curSamples = 0;
    drvr->paramSamples = 0;
    drvr->outputRate = c->outputRate;
    drvr->maxOutSamples = 160; /* AL_MAX_RSP_SAMPLES */
    drvr->dma = c->dmaproc;

    save = (ALSave *)alHeapAlloc(hp, 1, sizeof(ALSave));
    alSaveNew(save);
    drvr->outputFilter = &save->filter;

    drvr->auxBus = (ALAuxBus *)alHeapAlloc(hp, 1, sizeof(ALAuxBus));
    drvr->maxAuxBusses = 1;
    alAuxBusNew(drvr->auxBus, alHeapAlloc(hp, c->maxPVoices, sizeof(ALFilter *P32)), c->maxPVoices);

    drvr->mainBus = (ALMainBus *)alHeapAlloc(hp, 1, sizeof(ALMainBus));
    alMainBusNew(drvr->mainBus, alHeapAlloc(hp, c->maxPVoices, sizeof(ALFilter *P32)), c->maxPVoices);

    if (c->fxType != AL_FX_NONE) {
        alSynAllocFX(drvr, 0, c, hp);
    } else {
        alMainBusParam(drvr->mainBus, AL_FILTER_ADD_SOURCE, drvr->auxBus);
    }

    drvr->pFreeList.next = drvr->pFreeList.prev = 0;
    drvr->pLameList.next = drvr->pLameList.prev = 0;
    drvr->pAllocList.next = drvr->pAllocList.prev = 0;

    pvoices = (PVoice *)alHeapAlloc(hp, c->maxPVoices, sizeof(PVoice));
    for (i = 0; i < c->maxPVoices; i++) {
        pv = &pvoices[i];
        alLink((ALLink *)pv, &drvr->pFreeList);
        pv->vvoice = 0;
        alLoadNew(&pv->decoder, drvr->dma, hp);
        alLoadParam(&pv->decoder, AL_FILTER_SET_SOURCE, 0);
        alResampleNew(&pv->resampler, hp);
        alResampleParam(&pv->resampler, AL_FILTER_SET_SOURCE, &pv->decoder);
        alEnvmixerNew(&pv->envmixer, hp);
        alEnvmixerParam(&pv->envmixer, AL_FILTER_SET_SOURCE, &pv->resampler);
        alAuxBusParam(drvr->auxBus, AL_FILTER_ADD_SOURCE, &pv->envmixer);
        pv->channelKnob = (ALFilter *)&pv->envmixer;
    }

    alSaveParam(save, AL_FILTER_SET_SOURCE, drvr->mainBus);

    params = (ALParam *)alHeapAlloc(hp, c->maxUpdates, sizeof(ALParam));
    drvr->paramList = 0;
    for (i = 0; i < c->maxUpdates; i++) {
        paramPtr = &params[i];
        paramPtr->next = drvr->paramList;
        drvr->paramList = paramPtr;
    }
    drvr->heap = hp;
}

static s32 __nextSampleTime(ALSynth *drvr, ALPlayer **client) {
    ALMicroTime delta = 0x7FFFFFFF;
    ALPlayer *cl;
    *client = 0;
    for (cl = drvr->head; cl != 0; cl = cl->next) {
        if ((cl->samplesLeft - drvr->curSamples) < delta) {
            *client = cl;
            delta = cl->samplesLeft - drvr->curSamples;
        }
    }
    return (*client)->samplesLeft;
}

Acmd *alAudioFrame(Acmd *cmdList, s32 *cmdLen, s16 *outBuf, s32 outLen) { /* 80082900 */
    ALPlayer *client;
    ALFilter *output;
    ALSynth *drvr = &alGlobals->drvr;
    s16 tmp = 0;
    s32 nOut;
    s16 *lOutBuf = outBuf;
    Acmd *cmdlEnd = cmdList, *cmdPtr;

    if (drvr->head == 0) {
        *cmdLen = 0;
        return cmdList;
    }
    for (drvr->paramSamples = __nextSampleTime(drvr, &client); drvr->paramSamples - drvr->curSamples < outLen;
         drvr->paramSamples = __nextSampleTime(drvr, &client)) {
        drvr->paramSamples &= ~0xF;
        client->samplesLeft += _timeToSamplesNoRound(drvr, (*PC_FN(client->handler))(client));
    }
    drvr->paramSamples &= ~0xF;

    while (outLen > 0) {
        nOut = drvr->maxOutSamples < outLen ? drvr->maxOutSamples : outLen;
        cmdPtr = cmdlEnd;
        cmdPtr = aSegment(cmdPtr, 0, 0);
        output = drvr->outputFilter;
        (*PC_FN(output->setParam))(output, AL_FILTER_SET_DRAM, lOutBuf);
        cmdlEnd = (*PC_FN(output->handler))(output, &tmp, nOut, drvr->curSamples, cmdPtr);
        outLen -= nOut;
        lOutBuf += nOut << 1;
        drvr->curSamples += nOut;
    }
    *cmdLen = (s32)(cmdlEnd - cmdList);
    _collectPVoices(drvr);
    return cmdlEnd;
}

extern s32 gAudioDbgStarts, gAudioDbgPlayers;
void alSynAddPlayer(ALSynth *drvr, ALPlayer *client) { /* 80086088 */
    gAudioDbgPlayers++;
    client->samplesLeft = drvr->curSamples;
    client->next = drvr->head;
    drvr->head = client;
}

static s32 _allocatePVoice(ALSynth *drvr, PVoice **pvoice, s16 priority) {
    ALLink *dl;
    PVoice *pv;
    s32 stolen = 0;
    if ((dl = drvr->pLameList.next) != 0) {
        *pvoice = (PVoice *)dl;
        alUnlink(dl);
        alLink(dl, &drvr->pAllocList);
    } else if ((dl = drvr->pFreeList.next) != 0) {
        *pvoice = (PVoice *)dl;
        alUnlink(dl);
        alLink(dl, &drvr->pAllocList);
    } else {
        for (dl = drvr->pAllocList.next; dl != 0; dl = dl->next) {
            pv = (PVoice *)dl;
            if (pv->vvoice->priority <= priority && pv->offset == 0) {
                *pvoice = pv;
                priority = pv->vvoice->priority;
                stolen = 1;
            }
        }
    }
    return stolen;
}

s32 alSynAllocVoice(ALSynth *drvr, ALVoice *voice, ALVoiceConfig *vc) {
    PVoice *pvoice = 0;
    ALFilter *f;
    ALParam *update;
    s32 stolen;

    voice->priority = vc->priority;
    voice->unityPitch = vc->unityPitch;
    voice->table = 0;
    voice->fxBus = vc->fxBus;
    voice->state = AL_STOPPED;
    voice->pvoice = 0;

    stolen = _allocatePVoice(drvr, &pvoice, vc->priority);
    if (pvoice) {
        if (stolen) {
            pvoice->offset = 512;
            pvoice->vvoice->pvoice = 0;
            pvoice->vvoice = voice;
            voice->pvoice = pvoice;
            /* ramp the stolen voice down, then stop it */
            update = __allocParam();
            if (update) {
                update->delta = drvr->paramSamples + pvoice->offset;
                update->type = AL_FILTER_SET_VOLUME;
                update->data.i = 0;
                update->moredata.i = pvoice->offset - 64;
                alEnvmixerParam(&pvoice->envmixer, AL_FILTER_ADD_UPDATE, update);
            }
            update = __allocParam();
            if (update) {
                update->delta = drvr->paramSamples + pvoice->offset;
                update->type = AL_FILTER_STOP_VOICE;
                update->next = 0;
                f = pvoice->channelKnob;
                (*PC_FN(f->setParam))(f, AL_FILTER_ADD_UPDATE, update);
            }
        } else {
            pvoice->offset = 0;
            pvoice->vvoice = voice;
            voice->pvoice = pvoice;
        }
    }
    return pvoice != 0;
}

static void __postUpdate(ALSynth *drvr, ALVoice *voice, ALParam *update) {
    ALFilter *f = voice->pvoice->channelKnob;
    update->delta = drvr->paramSamples + voice->pvoice->offset;
    (*PC_FN(f->setParam))(f, AL_FILTER_ADD_UPDATE, update);
}

void alSynFreeVoice(ALSynth *drvr, ALVoice *voice) { /* 800860D8 */
    ALFreeParam *update;
    if (voice->pvoice) {
        if (voice->pvoice->offset) {
            update = (ALFreeParam *)__allocParam();
            if (update) {
                update->type = AL_FILTER_FREE_VOICE;
                update->pvoice = voice->pvoice;
                __postUpdate(drvr, voice, (ALParam *)update);
                voice->pvoice = 0;
            }
        } else {
            _freePVoice(drvr, voice->pvoice);
            voice->pvoice = 0;
        }
    }
}

void alSynStartVoice(ALSynth *drvr, ALVoice *voice, ALWaveTable *table) { /* 80086208 */
    ALStartParam *update;
    gAudioDbgStarts++;
    if (voice->pvoice) {
        update = (ALStartParam *)__allocParam();
        if (!update) return;
        update->type = AL_FILTER_START_VOICE;
        update->wave = table;
        update->next = 0;
        update->unity = voice->unityPitch;
        __postUpdate(drvr, voice, (ALParam *)update);
    }
}

void alSynStartVoiceParams(ALSynth *drvr, ALVoice *voice, ALWaveTable *w, f32 pitch, s16 vol, ALPan pan, u8 fxmix,
                           ALMicroTime t) { /* 80086298 */
    ALStartParamAlt *update;
    gAudioDbgStarts++;
    if (voice->pvoice) {
        update = (ALStartParamAlt *)__allocParam();
        if (!update) return;
        update->next = 0;
        update->type = AL_FILTER_START_VOICE_ALT;
        update->unity = voice->unityPitch;
        update->pan = pan;
        update->fxMix = (s8)fxmix < 0 ? (u8)-(s8)fxmix : fxmix;
        update->volume = vol;
        update->pitch = pitch;
        update->samples = _timeToSamples(drvr, t);
        update->wave = w;
        __postUpdate(drvr, voice, (ALParam *)update);
    }
}

void alSynStopVoice(ALSynth *drvr, ALVoice *voice) { /* 80086188 */
    ALParam *update;
    if (voice->pvoice) {
        update = __allocParam();
        if (!update) return;
        update->type = AL_FILTER_STOP_VOICE;
        update->next = 0;
        __postUpdate(drvr, voice, update);
    }
}

void alSynSetVol(ALSynth *drvr, ALVoice *voice, s16 vol, ALMicroTime t) { /* 80086418 */
    ALParam *update;
    if (voice->pvoice) {
        update = __allocParam();
        if (!update) return;
        update->type = AL_FILTER_SET_VOLUME;
        update->data.i = vol;
        update->moredata.i = _timeToSamples(drvr, t);
        update->next = 0;
        __postUpdate(drvr, voice, update);
    }
}

void alSynSetPitch(ALSynth *drvr, ALVoice *voice, f32 pitch) { /* 80086388 */
    ALParam *update;
    if (voice->pvoice) {
        update = __allocParam();
        if (!update) return;
        update->type = AL_FILTER_SET_PITCH;
        update->data.f = pitch;
        update->next = 0;
        __postUpdate(drvr, voice, update);
    }
}

void alSynSetPan(ALSynth *drvr, ALVoice *voice, ALPan pan) { /* 80086558 */
    ALParam *update;
    if (voice->pvoice) {
        update = __allocParam();
        if (!update) return;
        update->type = AL_FILTER_SET_PAN;
        update->data.i = pan;
        update->next = 0;
        __postUpdate(drvr, voice, update);
    }
}

void alSynSetFXMix(ALSynth *drvr, ALVoice *voice, u8 fxmix) { /* 800864B8 */
    ALParam *update;
    if (voice->pvoice) {
        update = __allocParam();
        if (!update) return;
        update->type = AL_FILTER_SET_FXAMT;
        update->data.i = (s8)fxmix < 0 ? -(s8)fxmix : fxmix;
        update->next = 0;
        __postUpdate(drvr, voice, update);
    }
}

void alSynSetPriority(ALSynth *drvr, ALVoice *voice, s16 priority) {
    (void)drvr;
    voice->priority = priority;
}

s16 alSynGetPriority(ALSynth *drvr, ALVoice *voice) {
    (void)drvr;
    return voice->priority;
}

ALFx *alSynAllocFX(ALSynth *s, s16 bus, ALSynConfig *c, ALHeap *hp) { /* 800865F8 */
    ALFx *fx = (ALFx *)alHeapAlloc(hp, 1, sizeof(ALFx));
    (void)bus;
    alFxNew(fx, c, hp);
    alFxParam(fx, AL_FILTER_SET_SOURCE, s->auxBus);
    alMainBusParam(s->mainBus, AL_FILTER_ADD_SOURCE, fx);
    return fx;
}
