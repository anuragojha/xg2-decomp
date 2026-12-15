// port/src/menu.h: the options menu (port/src/menu.cpp)
#pragma once
#include <memory>
#include <string>
#include <vector>

namespace Ship {
class Context;
class ConsoleVariable;
class Window;
class ControlDeck;
}  // namespace Ship

// frame-rate and game-speed numbers for the menu's speed check (filled in by port/src/main.cpp)
struct Xg2Stats {
    float framesPerSecond;     // frames shown
    float droppedPerSecond;    // frames the game handed over that the presenter dropped (too late: too slow)
    float raceTicksPerSecond;  // the race clock (D_80091E74 advances once per game tick)
    float ticksPerFrame;       // game ticks between two drawn frames
};
Xg2Stats xg2_stats();

void Xg2InstallMenu(std::shared_ptr<Ship::Context> ctx, std::shared_ptr<Ship::ConsoleVariable> cvars,
                    std::shared_ptr<Ship::Window> window, std::shared_ptr<Ship::ControlDeck> deck);
void Xg2ShowStartHint();  // the game has started: say how to open the menu (until it has been opened once)
int Xg2FrameRate(int displayHz);  // Graphics > Frame rate: 30 = original, above it in-between frames
bool Xg2HudEdges();   // Graphics > race HUD at the screen edges
void Xg2PictureApply(bool testMode);  // Graphics > Picture style: hands the setting to the renderer (every frame)
// port/src/input.cpp: the connected gamepads, in connection order, for Controls > Players
struct Xg2Pad {
    int id = -1;        // SDL's instance id
    std::string key;    // what gXg2.Player1Pad.. hold to choose it
    std::string name;   // its own name
    std::string label;  // the name, numbered when two have it
    int player = -1;    // the player it plays as (0-3), or -1
};
std::vector<Xg2Pad> Xg2Pads();  // (also applies the players' choices)
void Xg2Unassign(int player);   // the player lets go of its controller (players 2-4: or the keyboard)
int Xg2KeyboardPlayer();        // the player the keyboard plays as (player 1: with player 1's controller)
void Xg2ChooseInput(int player, int pad);  // the menu's choice: pad -1 for the keyboard (player 1: with its pad)
void Xg2InputUse(std::shared_ptr<Ship::Window> window, std::shared_ptr<Ship::ConsoleVariable> cvars);
int Xg2PadPressed();            // a gamepad being used now (its id), or -1
void Xg2PadBuzz(int id);        // a short buzz on that gamepad
void Xg2RumbleTest();                        // port/src/input.cpp: a short rumble at the chosen strength
int Xg2PortOfPlayer(int player);
bool Xg2PortHasN64Pad(int port);              // port/src/input.cpp: the libultraship port of a player (0-3)
bool Xg2GamepadHeld(bool* back);              // port/src/input.cpp: any gamepad input held; *back: View/guide
// port/src/input.cpp, for the music controls: one button (SDL's number) of any gamepad
int Xg2GamepadButtonDown();                            // the first button down, or -1
bool Xg2GamepadButtonHeld(int button);                 // whether player 1's controller has it down
std::string Xg2GamepadButtonKey(int button);           // as the settings keep it ("" for none), and back (-1)
int Xg2GamepadButtonFromKey(const std::string& key);
std::string Xg2GamepadButtonLabel(int button);         // as the menu names it
bool Xg2GamepadButtonIsMenu(int button);               // View or Home: not for a shortcut

// first run: ask for the ROM until a good one is chosen (port/src/rompicker.cpp); its UTF-8 path, or "" if the
// player closed the window
std::string Xg2PickRom(std::shared_ptr<Ship::ConsoleVariable> cvars, std::shared_ptr<Ship::Window> window,
                       const std::string& why);

// the Controller Pak (port/src/ultra.cpp, saves/xg2.mpk), for the Saves tab
struct Xg2PakEntry {
    int slot;          // directory slot (for Xg2PakDelete)
    std::string name;  // as the game names it
    int pages;         // 256-byte pages used (a pak has 123)
};
std::vector<Xg2PakEntry> Xg2PakList(int* freePages);
bool Xg2PakDelete(int slot);
bool Xg2PakExport(const std::string& path, std::string* err);  // the pak as a standard .mpk
bool Xg2PakImport(const std::string& path, std::string* err);  // replaces the pak (the old one is backed up first)
const char* Xg2PakPath();
bool Xg2PakSaveVolumes(int sfx, int music, int speech);  // into the game's save now (false: no save of it yet)
