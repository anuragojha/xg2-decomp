// port/src/ui/portui.h: a small, plain look for Dear ImGui screens, kept apart from the game so other ports can use
// it as it is. It needs only Dear ImGui (1.91).
//
//   - one theme: colours and spacing, pushed around our own windows only (other ImGui windows keep theirs)
//   - one font in several sizes, the one used picked to suit the window's height, so the text is the same size on
//     the screen at 720p, 1080p, 4K or on a Steam Deck
//   - the pieces of a settings screen: a panel centred over the game, a header, a list of pages down the side
//     (LB / RB change page; Right or A goes into the page, Left or B back to the list), rows of settings (name on
//     the left, control on the right), a line at the bottom that
//     says what the setting under the cursor does, and the controls to use (a gamepad's or the keyboard's,
//     whichever was used last)
//   - a short message that fades out (Toast)
//
// Sizes are in ems (the body text's height), so everything scales together: W(12) is twelve lines of text wide.
#pragma once
#include <imgui.h>

namespace PortUi {

struct Theme {
    ImVec4 accent{ 1.00f, 0.52f, 0.12f, 1.00f };    // the chosen page, ticks, sliders, the gamepad cursor, headings
    ImVec4 panel{ 0.067f, 0.075f, 0.098f, 0.97f };  // the panel
    ImVec4 side{ 0.043f, 0.050f, 0.067f, 0.97f };   // the page list
    ImVec4 control{ 0.14f, 0.16f, 0.20f, 1.00f };   // combo boxes, checkboxes, buttons
    ImVec4 text{ 0.92f, 0.94f, 0.97f, 1.00f };
    ImVec4 dim{ 0.56f, 0.60f, 0.68f, 1.00f };       // hints
};

// Once, after ImGui's context exists and before its first frame (the renderer uploads the font atlas then).
// ttf: a TrueType font's bytes, used where they are (not copied: give it static data). Returns false if the
// atlas was already uploaded: the screens then use ImGui's default font at its one size.
bool Init(const Theme& theme, const void* ttf, int ttfSize);

float Scale();                   // 1 at 1080 lines, following the window's height (0.85 at 800 lines and below, up to 2.5)
ImFont* Font(float sizeAt1080);  // the font size nearest that size at the current scale (body text is 20)
float Em();                      // the body text's height in pixels now
inline float W(float em) {       // ems to pixels
    return em * Em();
}

// The theme (colours, spacing, the body font) for any window: PushStyle before its Begin, PopStyle after its End
void PushStyle();
void PopStyle();

// A screen: a panel centred in the window, widthEm x heightEm (smaller if the window is), or with 0 x 0 the whole
// window (its content kept a little off the edges, for TVs). BeginScreen goes before the window's Begin (with
// kScreenFlags), EndScreen after its End.
constexpr ImGuiWindowFlags kScreenFlags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                                          ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse |
                                          ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoDocking |
                                          ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse;
void BeginScreen(float widthEm, float heightEm);
void EndScreen();

// Inside a screen, top to bottom
void Header(const char* title, const char* subtitle);  // the title, and small text at the right
bool BeginSidebar(float widthEm);                      // the page list; EndSidebar always
// a page (follow = true: chosen as the gamepad or keyboard cursor reaches it) or an action (follow = false);
// true when chosen
bool SidebarItem(const char* label, bool selected, bool follow = true);
void SidebarBottom(int items);  // the next `items` items go at the bottom of the list
void EndSidebar();
// LB / RB (or the triggers): the previous / next page (pages are the list's first items)
void PageKeys(int* page, int count);
// the page itself, scrolling, beside the list if there is one; EndBody always. page: which page it is (a new one
// starts at its top), or -1. The right stick scrolls it, wherever the cursor is
bool BeginBody(int page = -1);
void EndBody();
// Between the platform backend's NewFrame (input queued) and ImGui::NewFrame, each frame: the left stick moves
// the cursor as the d-pad does while a screen is up (ImGui itself only scrolls with it)
void BeforeNewFrame();
// the bottom: what the control under the cursor does (from Describe; `text` when none), then the controls to
// use, padKeys or keyKeys after whichever input was used last
void Footer(const char* text, const char* padKeys, const char* keyKeys);
// B on a gamepad, when there is nothing else (an open list, a value being edited, a page beside a page list: B
// goes back to the list first) to back out of
bool BackPressed();

// Rows of settings
bool BeginRows(const char* id, float labelEm = 12.0f);  // EndRows if true
void EndRows();
void Row(const char* label, float controlEm = 15.0f);  // a new row: the name, then the next control at that width
void Section(const char* title);                       // a heading row
void Hint(const char* text);                           // small grey wrapped text
void Describe(const char* text);  // what the control just drawn does: the footer shows it while the control is
                                  // under the mouse or the gamepad / keyboard cursor
void Announce(const char* text);  // the footer shows this, this frame, whatever is under the cursor
// one of a few choices drawn side by side (e.g. Keyboard | Controller), the chosen one filled; true when clicked
bool Tab(const char* label, bool selected, float widthEm);
// one of a row of choices, as a button: filled with the accent colour when it is the one chosen
bool Choice(const char* label, bool selected, float widthEm);

bool UsingGamepad();  // the last input was a gamepad's

// A short message at the bottom of the window, faded by alpha (0 to 1). Its own window: draw it any time.
void Toast(const char* id, const char* text, float alpha);

}  // namespace PortUi
