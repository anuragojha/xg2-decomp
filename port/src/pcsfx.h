// port/src/pcsfx.h: the PC version's sound effects in the N64 ones' place (port/src/pcsfx.cpp)
#pragma once
bool Xg2PcSfxAvailable();    // the player's PC copy has the sound files (looked for beside its music)
void Xg2PcSfxSet(bool on);   // the option (Options > Audio > Experimental); at once, for sounds started from then on
