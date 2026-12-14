// port/src/pcmusic.cpp: the PC version's soundtrack as the game's music (Options > Audio > Music).
//
// The 1999 Windows version of Extreme-G 2 has its own CD soundtrack: other arrangements, not a cleaner copy of the
// N64 music. A player who owns that version (Steam app 582260) can hear it here. Nothing of it is in this project
// or its releases: the tracks are read from the player's own install when they play, as the ROM is.
//
// How it fits the game. The game plays music through one sequence player (func_8005C9B4): it sets the tune's
// number (D_80092810), loads the sequence, plays, sets the volume every frame (fades, the music volume option)
// and stops. Those calls (port/src/audio_glue.c) are passed on here. When the tune has a PC track, that track
// plays and the N64 tune's voices are left out of the mix (audio_rsp.c envmixer; marked when a voice starts,
// audio_alfilters.c). The sequence itself still runs, so everything the game reads back is as it always is and a
// race plays the same either way. A tune with no PC track (the arenas, the menus) is the N64's, as always.
//
// The same install also holds the music of the series' other games (Extreme-G, XG3, XGRA). Those are not tied to
// this game's worlds, so they play by lot (the user's design, 2026-12-10): each race gets one of the chosen
// game's tracks, none again before all have had their turn, and "Jukebox" draws from all four sets. A race
// keeps its track, going round, unless the player changes it with the music controls (Options > Audio: a key or
// controller button each for Previous, Next and Pause, used in the race). Arenas, menus and results stay the
// N64's.
//
// A CD track ends; an N64 tune goes round for ever. Near its end a track is faded into its own start
// (kFadeSeconds), so there is no stop. A tune with two tracks (Anville) starts with either and they take turns.
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <random>
#include <string>
#include <vector>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif

#include "pcmusic.h"

extern "C" {
#define STB_VORBIS_HEADER_ONLY
#include "../third_party/stb/stb_vorbis.c"
extern int32_t D_80092810;  // the tune the game wants (-1: none); func_8005C88C sets it
// the game's own request for a tune: the one playing is faded out and stopped, then this one starts (func_8005C9B4)
void func_8005C88C(int32_t tune);
}

namespace fs = std::filesystem;

namespace {
constexpr double kFadeSeconds = 3.0;
constexpr int kTunes = 32;
// The game's volume for the sequence player at full: music volume option at its top, no fade (func_8005C9B4:
// volume option x 0.75 x fade x 256 / 2^25). The track plays at kLevel then, and in proportion below it.
constexpr float kFullVol = 12288.0f;
constexpr float kLevel = 0.70f;

struct Entry {
    int track = 0;    // trackNN.ogg; 0: none (the N64 tune plays)
    bool loop = true;
    int other = 0;    // a second track for the same tune: one of the two starts (by chance), then they take turns
};

// The game's tunes (func_800602A0: one per world, in the order of the track select; the arenas' 2-7 and the
// menus' 21 have no PC track) -> the PC soundtrack's track numbers (the CD's: Soundtracks/XG2/PC/OGG/trackNN.ogg).
// pcmusic.txt beside the game ("tune track [once]" per line) replaces entries: for trying a pairing by ear.
Entry sTable[kTunes];
void DefaultTable() {
    static const struct { int tune, track; bool loop; int other; } k[] = {
        { 0, 3, true },    // Aquanor
        { 1, 14, true },   // Sensara
        { 12, 7, true },   // Farron
        { 13, 11, true },  // Lumania
        { 14, 13, true },  // Mesa Virs
        { 15, 4, true },   // Canous
        { 8, 15, true },   // Tethra
        { 9, 2, true, 10 },  // Anville: "Outlet 360" and "Breakers" (the user, 2026-12-10: either starts, then in turn)
        { 10, 8, true },   // Hydra Prime
        { 11, 16, true },  // Tox City
        { 19, 5, true },   // Cordilon (Crystal Forest; track 9, "Inlet", 35 s, is not used: the user, 2026-12-10)
        { 20, 6, true },   // Eschaton
        { 16, 12, true },  // results
        { 22, 18, true },  // results, won ("Victory" without its fade-out; track 17 has it)
    };
    for (auto& e : sTable) e = Entry();
    for (auto& e : k) sTable[e.tune] = { e.track, e.loop, e.other };
}

std::mutex sLock;
// A track is a number: 100 x its set + NN of trackNN.ogg. The sets, and where each is under the install:
// kN64 is not a set of files: the game's own tunes, for the music controls (100 x kN64 + the tune's number)
enum { kPc, kXg1, kXg3, kXgra, kSets, kN64 = kSets };
const char* const kSetDir[kSets] = { "Soundtracks/XG2/PC/OGG", "Soundtracks/XG1/OGG", "Soundtracks/XG3/OGG",
                                     "Soundtracks/XGRA/OGG" };
const char* const kSetName[kSets + 1] = { "PC", "XG1", "XG3", "XGRA", "N64" };
// The tracks of each set that are race music (lengths and names compared with the install's named MP3 copies,
// 2026-12-10). Left out: menu and end-of-race pieces, and the files that fill up the other sets' folders with
// this game's PC tracks (XG1 09-10 and 13-18, XG3 09 and 14-18; XGRA 22 is as long as 11 and has no MP3).
const int kRace[kSets][24] = {
    { 2, 3, 4, 5, 6, 7, 8, 10, 11, 13, 14, 15, 16 },
    { 2, 3, 4, 5, 6, 7, 8, 11 },
    { 2, 3, 4, 5, 6, 7, 8, 10, 11, 13 },
    { 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 23, 24 },
};
// what a track is called (the install's MP3 copies are named so; Extreme-G's have no names)
const char* TrackName(int id) {
    static const char* const pc[] = { "", "", "Anville (Outlet 360)", "Aquanor", "Canous", "Cordilon (Crystal Forest)",
        "Eschaton", "Farron", "Hydra Prime", "Cordilon (Inlet)", "Anville (Breakers)", "Lumania", "Results",
        "Mesa Virs", "Sensara", "Tethra", "Tox City", "Victory", "Victory" };
    static const char* const xg3[] = { "", "", "Muon Harbor", "Verdegrand", "Crystalaria", "Atradaitoshi", "Siris Canyon",
        "Oceania", "Tundaria", "", "Pasiphae 6", "Megalopis 7", "", "Pion 6" };
    static const char* const xgra[] = { "", "", "Dreaming", "Godspeed", "Mad Skillz", "Mercury and Solace",
        "Never Gonna Come Back Down", "Hit the Decks", "Push That Thing", "Sound Barrier", "Proactive", "The Rush",
        "Dirty Pretty Picture", "One Good Reason", "Own Little World", "The Last Firstborn", "The Stars of Orion",
        "Far Away", "Accelerator", "Over You", "Colorblind", "Radioactive (Mix)", "", "Stop and Panic",
        "The Sound Barrier (Deepsky Mix)" };
    // the N64's tunes have no names of their own: their worlds' (func_800602A0)
    static const char* const n64[] = { "Aquanor", "Sensara", "", "", "", "", "", "", "Tethra", "Anville", "Hydra Prime",
        "Tox City", "Farron", "Lumania", "Mesa Virs", "Canous", "", "", "", "Cordilon", "Eschaton" };
    const int set = id / 100, n = id % 100;
    if (set == kN64 && n < 21) return n64[n];
    if (set == kPc && n < 19) return pc[n];
    if (set == kXg3 && n < 14) return xg3[n];
    if (set == kXgra && n < 25) return xgra[n];
    return "";
}

std::string sDir;                // the folder holding the PC set's trackNN.ogg ("" = not found)
std::string sFiles[kSets][32];   // trackNN.ogg's full path, by set and NN
int sFound[kSets];
int sMode = 0;                   // the option: 0 N64, 1 PC, 2 XG1, 3 XG3, 4 XGRA, 5 Jukebox
const std::string& File(int id) {
    static const std::string none;
    return id > 0 && id < kSets * 100 && id % 100 < 32 ? sFiles[id / 100][id % 100] : none;
}
std::atomic<bool> sMute{ false };  // a PC track is playing: the N64 tune's voices are left out

struct Stream {
    stb_vorbis* v = nullptr;
    unsigned total = 0, pos = 0, rate = 44100;
    void Close() {
        if (v) stb_vorbis_close(v);
        v = nullptr;
    }
    bool Open(const std::string& path) {
        Close();
        int err = 0;
        v = stb_vorbis_open_filename(path.c_str(), &err, nullptr);
        if (!v) {
            std::fprintf(stderr, "[xg2] PC music: cannot open %s (stb_vorbis error %d)\n", path.c_str(), err);
            return false;
        }
        total = stb_vorbis_stream_length_in_samples(v);
        rate = stb_vorbis_get_info(v).sample_rate;
        pos = 0;
        return total > 0 && rate > 0;
    }
    // n stereo frames at the file's rate into out (zeros past the end)
    void Read(int16_t* out, int n) {
        int got = 0;
        while (v && got < n) {
            int r = stb_vorbis_get_samples_short_interleaved(v, 2, out + got * 2, (n - got) * 2);
            if (r <= 0) break;
            got += r;
        }
        pos += (unsigned)got;
        if (got < n) {
            std::memset(out + got * 2, 0, (size_t)(n - got) * 4);
            pos = total;
        }
    }
};
Stream sA, sB;            // the track, and (during the fade into its start) the track again
int sTune = -1;           // the tune the game is playing (-1: stopped)
int sStreamTune = -1;     // the tune sA plays
int sTrack = 0;           // ... from this track (100 x set + NN)
bool sLoop = true;
float sGain = 0;          // from the game's volume
float sHold = 0;          // (see xg2_pcm_play)
int sUserVol = 100;
std::vector<int16_t> sBufA, sBufB;
bool sPaused = false;     // the player's pause (the music controls): the track waits where it is
// The tracks heard, in order (modes 2-5), for the music controls' Previous and Next: sPast[sAt] is the one playing
std::vector<int> sPast;
int sAt = -1;
std::atomic<int> sStarts{ 0 };  // goes up each time a race's music starts with a track (its name is shown then)
// N64 music and the music controls: the tune asked of the game. sWant waits for the game's audio thread to pass it
// on (xg2_pcm_mix); sAsked stays until the game starts it (it is named and listed when asked for, not then).
int sWant = -1, sAsked = -1;

void StopStream() {
    sA.Close();
    sB.Close();
    sStreamTune = -1;
    sMute = false;
    sPaused = false;  // (a pause lasts as long as its track: the next race's music starts by itself)
}
// a newly drawn track is the one playing: after the one before it (what was ahead of that, after Previous, goes)
void Heard(int track) {
    if (sAt + 1 < (int)sPast.size()) sPast.resize((size_t)(sAt + 1));
    sPast.push_back(track);
    if (sPast.size() > 64) sPast.erase(sPast.begin());
    sAt = (int)sPast.size() - 1;
}

// By lot (modes 2-5). The lot is this program's own (seeded from the clock), nothing of the game's, so a race is
// the same whichever track plays.
std::mt19937& Rng() {
    static std::mt19937 r((unsigned)std::chrono::steady_clock::now().time_since_epoch().count());
    return r;
}
std::vector<int> sBag[6];  // per mode: the tracks still to come, in the order drawn
int sLastDrawn = 0;
bool IsRaceTune(int tune);
std::vector<int> ModeTracks(int mode) {  // every race track of the mode's sets that is on disk
    std::vector<int> all;
    if (mode == 0) {  // N64: the twelve worlds' own tunes, which are in the game
        for (int tune = 0; tune < kTunes; tune++)
            if (IsRaceTune(tune)) all.push_back(kN64 * 100 + tune);
        return all;
    }
    for (int set = 0; set < kSets; set++) {
        if (mode != 5 && set != mode - 1) continue;
        for (int n : kRace[set])
            if (n && !sFiles[set][n].empty()) all.push_back(set * 100 + n);
    }
    return all;
}
int Draw(int mode) {
    auto& bag = sBag[mode];
    if (bag.empty()) {  // all have had their turn (or none yet): a new order, not starting with the last one heard
        bag = ModeTracks(mode);
        std::shuffle(bag.begin(), bag.end(), Rng());
        if (bag.size() > 1 && bag.back() == sLastDrawn) std::swap(bag.front(), bag.back());
    }
    if (bag.empty()) return 0;
    sLastDrawn = bag.back();
    bag.pop_back();
    return sLastDrawn;
}
// the tunes of the twelve worlds' races (func_800602A0): what the other games' music stands in for
bool IsRaceTune(int tune) {
    return tune == 0 || tune == 1 || (tune >= 8 && tune <= 15) || tune == 19 || tune == 20;
}

void StartStream(int tune) {
    StopStream();
    if (sMode <= 0 || tune < 0 || tune >= kTunes) return;
    bool loop = true;
    if (sMode == 1) {
        const Entry& e = sTable[tune];
        if (File(e.track).empty()) return;
        sTrack = !File(e.other).empty() && Rng()() % 2 ? e.other : e.track;
        loop = e.loop;
    } else {
        if (!IsRaceTune(tune)) return;
        sTrack = Draw(sMode);
        if (!sTrack) return;
    }
    if (!sA.Open(File(sTrack))) {
        sA.Close();
        return;
    }
    if (IsRaceTune(tune)) {  // (PC: its results music is not a track to go back to, or to name on screen)
        Heard(sTrack);
        sStarts++;
    }
    sStreamTune = tune;
    sLoop = loop;
    sMute = true;
    std::fprintf(stderr, "[xg2] PC music: tune %d -> %s track %02d %s\n", tune, kSetName[sTrack / 100], sTrack % 100,
                 TrackName(sTrack));
}
// the track that follows the one playing: itself, or (PC set) the tune's other track. A track the player went to
// with the music controls, which is neither of the tune's own, stays.
int NextTrack() {
    if (sMode != 1) return sTrack;
    const Entry& e = sTable[sStreamTune];
    if (!File(e.other).empty() && (sTrack == e.track || sTrack == e.other)) return sTrack == e.track ? e.other : e.track;
    return sTrack;
}
// (sLock held) what is playing, as a track number: the track, or with N64 chosen the race tune the game plays
// (or was just asked for); 0: nothing that has a name (the menus' and arenas' N64 music, or none)
int Playing() {
    if (sA.v && sStreamTune >= 0) return sTrack;
    const int tune = sAsked >= 0 ? sAsked : sTune;
    return sMode == 0 && tune >= 0 && IsRaceTune(tune) ? kN64 * 100 + tune : 0;
}

void Scan(const std::string& dir, int set) {
    for (auto& f : sFiles[set]) f.clear();
    sFound[set] = 0;
    if (set == kPc) sDir.clear();
    std::error_code ec;
    if (dir.empty() || !fs::is_directory(dir, ec)) return;
    for (auto& ent : fs::directory_iterator(dir, ec)) {  // (names as they are on disk: Linux tells case apart)
        std::string name;
        try {
            name = ent.path().filename().string();
        } catch (const std::system_error&) {  // Windows: a name the code page cannot hold (never a track's)
            continue;
        }
        std::string low = name;
        std::transform(low.begin(), low.end(), low.begin(), [](unsigned char c) { return (char)std::tolower(c); });
        int n = 0;
        if (low.size() == 11 && low.compare(0, 5, "track") == 0 && low.compare(7, 4, ".ogg") == 0 &&
            std::sscanf(low.c_str() + 5, "%2d", &n) == 1 && n > 0 && n < 32 && sFiles[set][n].empty()) {
            sFiles[set][n] = ent.path().string();
            sFound[set]++;
        }
    }
    if (sFound[set] && set == kPc) sDir = dir;
}

// the folders that may hold the tracks, under a PC-version install (or the folder itself)
bool ScanInstall(const std::string& root) {
    static const char* const kSub[] = { "Soundtracks/XG2/PC/OGG", "Music", "" };
    for (int set = 1; set < kSets; set++) Scan("", set);
    for (const char* sub : kSub) {
        Scan((fs::path(root) / sub).string(), kPc);
        if (sFound[kPc] >= 12) {
            for (int set = 1; set < kSets; set++) Scan((fs::path(root) / kSetDir[set]).string(), set);
            for (auto& bag : sBag) bag.clear();
            sPast.clear();
            sAt = -1;
            return true;
        }
    }
    Scan("", kPc);
    return false;
}

std::vector<std::string> SteamLibraries() {
    std::vector<std::string> roots, libs;
#ifdef _WIN32
    char buf[1024];
    DWORD len = sizeof buf;
    if (RegGetValueA(HKEY_CURRENT_USER, "Software\\Valve\\Steam", "SteamPath", RRF_RT_REG_SZ, nullptr, buf, &len) ==
        ERROR_SUCCESS)
        roots.push_back(buf);
    roots.push_back("C:/Program Files (x86)/Steam");
#else
    if (const char* home = std::getenv("HOME")) {
        roots.push_back(std::string(home) + "/.steam/steam");
        roots.push_back(std::string(home) + "/.local/share/Steam");
        roots.push_back(std::string(home) + "/.var/app/com.valvesoftware.Steam/.local/share/Steam");
    }
#endif
    for (auto& r : roots) {
        libs.push_back(r);
        std::ifstream f(r + "/steamapps/libraryfolders.vdf");  // every library folder: "path"  "D:\\SteamLibrary"
        std::string line;
        while (std::getline(f, line)) {
            size_t k = line.find("\"path\"");
            if (k == std::string::npos) continue;
            size_t a = line.find('"', k + 6), b = a == std::string::npos ? a : line.find('"', a + 1);
            if (b == std::string::npos) continue;
            std::string p = line.substr(a + 1, b - a - 1), q;
            for (size_t i = 0; i < p.size(); i++) q += (p[i] == '\\' && i + 1 < p.size() && p[i + 1] == '\\') ? p[++i] : p[i];
            libs.push_back(q);
        }
    }
    return libs;
}

void LoadOverrides() {
    std::ifstream f("pcmusic.txt");
    std::string line;
    while (std::getline(f, line)) {
        int tune = -1, track = -1;
        char word[16] = "";  // "once", or a second track's number
        if (std::sscanf(line.c_str(), "%d %d %15s", &tune, &track, word) >= 2 && tune >= 0 && tune < kTunes &&
            track >= 0 && track < 32)
            sTable[tune] = { track, std::strcmp(word, "once") != 0, std::atoi(word) };
    }
}
}  // namespace

std::string Xg2PcMusicFind(const std::string& chosen) {
    std::lock_guard<std::mutex> g(sLock);
    DefaultTable();
    LoadOverrides();
    if (!chosen.empty() && ScanInstall(chosen)) return sDir;
    for (auto& lib : SteamLibraries())
        if (ScanInstall(lib + "/steamapps/common/Extreme-G 2")) return sDir;
    return "";
}
int Xg2PcMusicTracks() {
    std::lock_guard<std::mutex> g(sLock);
    return sFound[kPc];
}
int Xg2PcMusicCount(int mode) {
    std::lock_guard<std::mutex> g(sLock);
    if (mode == 1) return sFound[kPc] >= 12 ? sFound[kPc] : 0;
    return mode >= 2 && mode <= 5 ? (int)ModeTracks(mode).size() : 0;
}
std::string Xg2PcMusicNow() {
    std::lock_guard<std::mutex> g(sLock);
    const int id = Playing();
    if (!id) return "";
    const char* name = TrackName(id);
    return std::string(kSetName[id / 100]) + (*name ? std::string(": ") + name : " track " + std::to_string(id % 100));
}
// The music controls (Options > Audio: a key or controller button each, for use in the race).
// Next and Previous work during a race's music, whichever choice plays it. With PC, where a world has its own
// track, Next goes to another of the PC set's race tracks by lot for this race only: the next race starts with
// its world's own again (the user, 2026-12-10).
// With N64 chosen they work on the game's own music (the user, 2026-12-10): Next asks the game for another world's
// tune, by the game's own request (func_8005C88C, as it asks for the results music when a race ends): the tune
// playing fades out and the other starts. That is the one place the music controls write to the game's memory
// (the tune it wants, and its music state), and only on the player's key: never in a replay test.
namespace {
bool CanChange() {  // (sLock held) a race's music is playing
    if (sMode == 0) return Playing() != 0;
    return sA.v && sStreamTune >= 0 && IsRaceTune(sStreamTune);
}
int DrawOther(int mode) {  // a track by lot that is not the one playing (0: the set has no other)
    for (int tries = 0; tries < 2; tries++) {  // (two draws running are never the same track: see Draw)
        const int track = Draw(mode);
        if (track != Playing()) return track;
    }
    return 0;
}
bool PlayNow(int track, const char* why) {  // (sLock held) the track playing gives way to this one, from its start
    if (track / 100 == kN64) {  // the game's own tune: asked of the game (xg2_pcm_mix passes it on)
        sWant = sAsked = track % 100;
        sPaused = false;
        sMute = false;
        std::fprintf(stderr, "[xg2] music: %s: N64 tune %d %s\n", why, sWant, TrackName(track));
        return true;
    }
    if (!track || File(track).empty()) return false;
    sB.Close();
    if (!sA.Open(File(track))) {
        StopStream();
        return false;
    }
    sTrack = track;
    sPaused = false;  // (asking for a track is asking to hear it)
    std::fprintf(stderr, "[xg2] PC music: %s: %s track %02d %s\n", why, kSetName[sTrack / 100], sTrack % 100,
                 TrackName(sTrack));
    return true;
}
bool Next() {  // (sLock held)
    if (!CanChange()) return false;
    if (sAt >= 0 && sAt + 1 < (int)sPast.size()) {
        if (!PlayNow(sPast[(size_t)sAt + 1], "next")) return false;
        sAt++;
        return true;
    }
    const int next = DrawOther(sMode);
    if (!PlayNow(next, "next")) return false;
    Heard(next);
    return true;
}
}  // namespace
// the next track now: the one after it if Previous went back, else a new one by lot
bool Xg2PcMusicNext() {
    std::lock_guard<std::mutex> g(sLock);
    return Next();
}
// the track heard before this one; when there is none, this one again from its start
bool Xg2PcMusicPrevious() {
    std::lock_guard<std::mutex> g(sLock);
    if (!CanChange()) return false;
    if (sAt > 0) {
        if (!PlayNow(sPast[(size_t)sAt - 1], "previous")) return false;
        sAt--;
        return true;
    }
    return PlayNow(Playing(), "again");
}
// pause, or carry on: 1 now paused, 0 now playing, -1 there is no music. A track waits where it is. The N64's
// music (with N64 chosen, and the menus' and arenas' with any choice) cannot stand still, as the game plays it
// note by note: it goes on unheard, and is further on when it comes back.
int Xg2PcMusicPause() {
    std::lock_guard<std::mutex> g(sLock);
    const bool track = sA.v && sStreamTune >= 0;
    if (!track && sTune < 0) return -1;
    sPaused = !sPaused;
    if (!track) sMute = sPaused;
    std::fprintf(stderr, "[xg2] music: %s\n", sPaused ? "paused" : "playing again");
    return sPaused ? 1 : 0;
}
bool Xg2PcMusicPaused() {
    std::lock_guard<std::mutex> g(sLock);
    return sPaused;
}
int Xg2PcMusicStarts() {
    return sStarts.load(std::memory_order_relaxed);
}
std::string Xg2PcMusicDir() {
    std::lock_guard<std::mutex> g(sLock);
    return sDir;
}
void Xg2PcMusicSet(int mode, int volume) {
    std::lock_guard<std::mutex> g(sLock);
    sUserVol = volume;
    if (mode < 0 || mode > 5) mode = 0;
    if (mode == sMode) return;
    sMode = mode;
    if (mode) sBag[mode].clear();  // (a set chosen anew starts a new round)
    sPast.clear();                 // (and Previous does not reach back into another set)
    sAt = -1;
    sWant = sAsked = -1;
    StartStream(sTune);            // (the tune already playing changes over at once; mode 0 only stops)
    if (const int id = mode == 0 ? Playing() : 0) {  // N64 chosen in a race: its tune is what plays from here on
        Heard(id);
        sStarts++;
    }
}

extern "C" {
// alCSPPlay: the game starts the tune D_80092810. It also does when a tune's sequence has reached its end, to go
// round again, and fades it in from nothing each time: a PC track that is already playing that tune carries on,
// at the volume it had, until the game's fade has come back up to it.
void xg2_pcm_play(void) {
    std::lock_guard<std::mutex> g(sLock);
    const int tune = D_80092810;
    if (tune == sTune && sStreamTune == tune && sA.v) {
        sHold = sGain;
        return;
    }
    const bool again = tune == sTune;   // the same tune going round: the game does not stop it first
    const bool paused = sPaused;
    const bool asked = tune == sAsked;  // the music controls asked for it: named and listed then
    sAsked = -1;
    sTune = tune;
    sHold = 0;
    StartStream(tune);
    if (sStreamTune >= 0) return;  // (a track plays in its place)
    // the N64 tune itself is heard
    if (again) {  // (a pause lasts through its going round)
        sPaused = paused;
        sMute = paused;
    } else if (sMode == 0 && IsRaceTune(tune)) {  // N64 chosen: a race's music starts
        std::fprintf(stderr, "[xg2] music: N64 tune %d %s%s\n", tune, TrackName(kN64 * 100 + tune),
                     asked ? " (asked for)" : "");
        if (!asked) {
            Heard(kN64 * 100 + tune);
            sStarts++;
        }
    }
}
void xg2_pcm_stop(void) {  // alCSPStop
    std::lock_guard<std::mutex> g(sLock);
    sTune = -1;
    sHold = 0;
    StopStream();
}
void xg2_pcm_vol(short vol) {  // alCSPSetVol
    std::lock_guard<std::mutex> g(sLock);
    sGain = (std::max)(0.0f, (float)vol / kFullVol);
    if (sHold > 0 && sGain >= sHold) sHold = 0;
}
int xg2_pcm_muted(void) {
    return sMute.load(std::memory_order_relaxed);
}

// the N64 tune's voices: an envelope mixer's state block (ENVMIX_STATE, one per synthesizer voice) -> whether the
// voice now sounding through it is the sequence player's (noted when a voice starts)
static const void* sStates[64];
static unsigned char sIsMusic[64];
void xg2_pcm_voice(const void* state, int music) {
    int free = -1;
    for (int i = 0; i < 64; i++) {
        if (sStates[i] == state) {
            sIsMusic[i] = (unsigned char)music;
            return;
        }
        if (!sStates[i] && free < 0) free = i;
    }
    if (free >= 0) {
        sStates[free] = state;
        sIsMusic[free] = (unsigned char)music;
    }
}
int xg2_pcm_voice_muted(const void* state) {
    if (!sMute.load(std::memory_order_relaxed)) return 0;
    for (int i = 0; i < 64; i++)
        if (sStates[i] == state) return sIsMusic[i];
    return 0;
}

// the game's finished buffer on its way to the device (main.cpp): add the track. frames stereo frames at rate.
void xg2_pcm_mix(short* out, int frames, int rate) {
    std::lock_guard<std::mutex> g(sLock);
    // developer aid: XG2_MUSIC_TEST=N presses Next by itself every N seconds of sound (the log shows what it did)
    static const int sTestEvery = std::getenv("XG2_MUSIC_TEST") ? std::atoi(std::getenv("XG2_MUSIC_TEST")) : 0;
    if (sTestEvery > 0 && frames > 0 && rate > 0) {
        static double sSince = 0;
        sSince += (double)frames / rate;
        if (sSince >= sTestEvery) {
            sSince = 0;
            Next();
        }
    }
    if (sWant >= 0) {  // the music controls' N64 tune: asked here, on the game's audio thread, between two steps
        func_8005C88C(sWant);  // of its music (func_8005C9B4 has run for this buffer)
        sWant = -1;
    }
    if (!sA.v || frames <= 0 || sPaused) return;  // (paused: nothing is added and the track stays where it is)
    // the file's rate against the device's: the same, or twice it (44100 into the game's own 22050: pairs averaged)
    const int step = (int)sA.rate >= rate * 2 ? 2 : 1;
    const int n = frames * step;
    const unsigned fade = (unsigned)(kFadeSeconds * sA.rate);
    const bool fades = sLoop && sA.total > fade * 3;
    sBufA.resize((size_t)n * 2);
    sBufB.resize((size_t)n * 2);
    const unsigned start = sA.pos;
    sA.Read(sBufA.data(), n);
    const unsigned fadeAt = fades ? sA.total - fade : sA.total;
    bool two = false;
    if (fades && start + (unsigned)n > fadeAt) {
        if (!sB.v && sStreamTune >= 0) {
            sB.Open(File(NextTrack()));
        }
        if (sB.v) {
            const int lead = start < fadeAt ? (int)(fadeAt - start) : 0;  // frames before the fade starts
            std::memset(sBufB.data(), 0, (size_t)lead * 4);
            sB.Read(sBufB.data() + lead * 2, n - lead);
            two = true;
        }
    }
    const float gain = (sHold > 0 ? sHold : sGain) * kLevel * (float)sUserVol / 100.0f;
    {  // for bug reports (12-11: tracks started but nothing was heard): each track's level, 3 s into it
        static int sLevelTrack = -1;
        static long long sLevelFrames = 0;
        if (sTrack != sLevelTrack) {
            sLevelTrack = sTrack;
            sLevelFrames = 0;
        }
        const long long before = sLevelFrames;
        sLevelFrames += frames;
        if (before < (long long)rate * 3 && sLevelFrames >= (long long)rate * 3) {
            std::fprintf(stderr, "[xg2] PC music: level %.3f (the game's music volume %.3f, held %.3f, setting %d%%)\n",
                         gain, sGain, sHold, sUserVol);
        }
    }
    for (int i = 0; i < frames; i++) {
        float l = 0, r = 0;
        for (int k = 0; k < step; k++) {
            const int j = i * step + k;
            float a = 1, b = 0;
            if (two) {
                const unsigned at = start + (unsigned)j;
                const float t = at <= fadeAt ? 0.0f : (std::min)(1.0f, (float)(at - fadeAt) / (float)fade);
                a = std::cos(t * 1.5707963f);
                b = std::sin(t * 1.5707963f);
            }
            l += sBufA[j * 2] * a + (two ? sBufB[j * 2] * b : 0.0f);
            r += sBufA[j * 2 + 1] * a + (two ? sBufB[j * 2 + 1] * b : 0.0f);
        }
        const float sl = out[i * 2] + l / step * gain, sr = out[i * 2 + 1] + r / step * gain;
        out[i * 2] = (short)(std::max)(-32768.0f, (std::min)(32767.0f, sl));
        out[i * 2 + 1] = (short)(std::max)(-32768.0f, (std::min)(32767.0f, sr));
    }
    if (sA.pos >= sA.total) {  // the end: the copy that faded in is the track now; a tune played once is over
        sA.Close();
        if (sB.v) {
            sTrack = NextTrack();
            sA = sB;
            sB = Stream();
        } else if (sLoop && sStreamTune >= 0) {
            sTrack = NextTrack();
            sA.Open(File(sTrack));  // (too short to fade: straight on)
        } else {
            sMute = false;  // (nothing more to play; the N64 tune, if it still runs, is heard again)
            sStreamTune = -1;
        }
    }
}
}  // extern "C"
