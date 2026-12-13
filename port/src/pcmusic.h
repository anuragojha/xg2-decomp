// port/src/pcmusic.h: the PC version's soundtrack as the game's music (port/src/pcmusic.cpp)
#pragma once
#ifdef __cplusplus
#include <string>
// looks for the PC version's music (chosen: the folder from the options, or ""; then Steam's libraries);
// the folder with the tracks, or "" when there is none
std::string Xg2PcMusicFind(const std::string& chosen);
int Xg2PcMusicTracks();       // how many track files were found
std::string Xg2PcMusicDir();  // where
// the option (0 N64, 1 PC, 2 XG1, 3 XG3, 4 XGRA, 5 Jukebox: all four sets), and the track volume (percent)
void Xg2PcMusicSet(int mode, int volume);
int Xg2PcMusicCount(int mode);  // how many tracks that choice has on this computer (0: it cannot be chosen)
// what is playing ("XGRA: Dreaming"; with N64 chosen, in a race, "N64: Aquanor"), or "" when it has no name (the
// menus' and arenas' N64 music, or none)
std::string Xg2PcMusicNow();
// the music controls. Next and Previous: during a race's music, whichever choice plays it (PC and N64: for that
// race only; N64: another world's tune, asked of the game)
bool Xg2PcMusicNext();          // the next track now (after Previous: the one after it; else a new one by lot)
bool Xg2PcMusicPrevious();      // the track heard before this one (none: this one again from its start)
int Xg2PcMusicPause();          // pause, or carry on: 1 now paused, 0 now playing, -1 there is no music
bool Xg2PcMusicPaused();
int Xg2PcMusicStarts();         // goes up each time a race's music starts with a track (to name it on screen)
bool Xg2PcMusicFullRate();    // the sound device runs at the tracks' 44100 Hz (set at start-up, main.cpp)
extern "C" {
#endif
void xg2_pcm_play(void);
void xg2_pcm_stop(void);
void xg2_pcm_vol(short vol);
int xg2_pcm_muted(void);
void xg2_pcm_voice(const void* state, int music);
int xg2_pcm_voice_muted(const void* state);
void xg2_pcm_mix(short* out, int frames, int rate);
#ifdef __cplusplus
}
#endif
