// port/src/ui/portui.cpp: see portui.h
#define IMGUI_DEFINE_MATH_OPERATORS
#include "portui.h"

#include <imgui_internal.h>  // the gamepad / keyboard cursor between the page list and the page (below)

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <vector>

namespace PortUi {
namespace {

Theme sTheme;
std::vector<ImFont*> sFonts;  // the sizes, smallest first (empty: ImGui's default font)
// the font sizes in the atlas: about 15% apart, enough for body text (20 at 1080 lines), headings (30) and small
// text (16) from 800 lines (scale 0.85) to 4K and above (2.5)
constexpr float kSizes[] = { 15, 17, 20, 23, 26, 30, 34, 39, 45, 51, 58, 66, 75 };
// Latin-1, and the dashes, quotes, bullet and ellipsis that text tends to have
constexpr ImWchar kRanges[] = { 0x0020, 0x00FF, 0x2013, 0x2014, 0x2018, 0x201D, 0x2022, 0x2022, 0x2026, 0x2026, 0 };

// the style pushed by each PushStyle (so PopStyle pops the same)
struct Pushed {
    int colors, vars;
    bool font;
};
std::vector<Pushed> sPushed;

// the footer's description, from Describe this frame: the control under the mouse, else under the cursor
const char* sHoverText = nullptr;
const char* sFocusText = nullptr;
const char* sAnnounce = nullptr;  // from Announce: shown over both
bool sFillPadding = false;        // a whole-window screen's edge margin is pushed (BeginScreen, until Header)
bool sBackBlocked = false;  // last frame had a popup open or a value being edited (B closes those first)
bool sSidebar = false;      // a page list was just drawn (the body goes beside it)
int sSideIndex = 0;         // the page list's items so far this frame
int sSideCount = 0;         // ... and all of them, the last time it was drawn
int sFocusItem = -1;        // put the cursor on this page list item (LB / RB, or back from the page)
float sSideItemH = 0;

// The gamepad / keyboard cursor and the page list. ImGui moves left or right only to a control at the same
// height, and the list's names seldom line up with a page's controls: Right found nothing, and Up or Down could
// jump between the list and the page. So the two are kept apart: the cursor moves within the one it is in (the
// other's items are left out of ImGui's moves), and crosses only on purpose: Right or A on a page's name goes to
// its first control, Left (with nothing further left) or B on the page back to its name.
ImGuiWindow* sSideWin = nullptr;  // the page list's and the page's windows (as last drawn)
ImGuiWindow* sBodyWin = nullptr;
int sArea = -1;                   // where the cursor is this frame: 0 the page list, 1 the page, -1 neither
int sSelectedItem = -1;           // the open page's place in the list, this frame
bool sEnterBody = false;          // put the cursor on the page's first control
bool sEnterVisible = false;       // with sEnterBody: the first control in view (the page was scrolled), not the top
int sBodyPage = -1;               // the page last drawn (BeginBody's page)
int sScreenFrame = -100;          // the frame a screen was last drawn (BeginScreen)
int sStickDir = -1;               // the left stick's direction as the d-pad (BeforeNewFrame): 0 L, 1 R, 2 U, 3 D
bool sLockSide = false, sLockBody = false;  // that one's items are left out of the cursor's moves this frame
bool sBodyBesideList = false;     // the page being drawn is beside a page list
// the cursor is being moved to the page list this frame: the page's items are left out too, or the control it
// leaves (drawn later in the frame, still the cursor's) would take ImGui back to the page and cancel the move
bool sLeavingBody = false;

int NavArea() {
    const ImGuiContext& g = *ImGui::GetCurrentContext();
    for (const ImGuiWindow* w = g.NavWindow; w; w = w->ParentWindow) {
        if (w == sSideWin) return 0;
        if (w == sBodyWin) return 1;
        if (!(w->Flags & ImGuiWindowFlags_ChildWindow)) break;  // (a drop-down list's popup: neither)
    }
    return -1;
}

// the cursor is being moved this frame in that direction (by the d-pad, the stick or the arrow keys)
bool NavMoving(ImGuiDir dir) {
    const ImGuiContext& g = *ImGui::GetCurrentContext();
    return g.NavMoveSubmitted && g.NavMoveDir == dir &&
           !(g.NavMoveFlags & (ImGuiNavMoveFlags_IsTabbing | ImGuiNavMoveFlags_FocusApi));
}

// as ImGui::SetKeyboardFocusHere(): the cursor goes to the next control drawn in this window, but without
// pressing it (that would open a drop-down list or flip a tick box)
void FocusNextItem() {
    ImGuiContext& g = *ImGui::GetCurrentContext();
    if (g.DragDropActive || g.MovingWindow != nullptr) return;
    ImGui::SetNavWindow(g.CurrentWindow);
    ImGui::NavMoveRequestSubmit(ImGuiDir_None, ImGuiDir_Down,
                                ImGuiNavMoveFlags_IsTabbing | ImGuiNavMoveFlags_FocusApi | ImGuiNavMoveFlags_NoSelect,
                                ImGuiScrollFlags_KeepVisibleEdgeX | ImGuiScrollFlags_KeepVisibleEdgeY);
    g.NavTabbingDir = 1;
    g.NavTabbingCounter = 1;
}
// the cursor goes to the first control in view in this (scrolled) window: a move down from the window's visible
// top edge (as ImGui does after a scroll, when the cursor's control is out of view)
void FocusFirstVisible() {
    ImGuiContext& g = *ImGui::GetCurrentContext();
    if (g.DragDropActive || g.MovingWindow != nullptr) return;
    ImGuiWindow* w = g.CurrentWindow;
    ImGui::SetNavWindow(w);
    ImGui::NavMoveRequestSubmit(ImGuiDir_Down, ImGuiDir_Down, ImGuiNavMoveFlags_NoSelect,
                                ImGuiScrollFlags_KeepVisibleEdgeY);
    const float top = w->InnerRect.Min.y;
    g.NavScoringRect = ImRect(w->InnerRect.Min.x, top, w->InnerRect.Max.x, top);
    g.NavScoringNoClipRect = g.NavScoringRect;
}

ImU32 Col(const ImVec4& c, float alpha = 1.0f) {
    return ImGui::ColorConvertFloat4ToU32(ImVec4(c.x, c.y, c.z, c.w * alpha));
}
ImVec4 Lighter(const ImVec4& c, float d) {
    return ImVec4((std::min)(1.0f, c.x + d), (std::min)(1.0f, c.y + d), (std::min)(1.0f, c.z + d), c.w);
}
ImVec4 Alpha(const ImVec4& c, float a) {
    return ImVec4(c.x, c.y, c.z, a);
}
ImVec4 Mix(const ImVec4& a, const ImVec4& b, float t) {
    return ImVec4(a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t, a.z + (b.z - a.z) * t, a.w + (b.w - a.w) * t);
}

float FooterHeight() {  // Footer's parts and the spacing before each: 0.4 + line + 0.4 + 2.5 + 0.4 + 0.8 em
    return Em() * 4.6f;
}

}  // namespace

bool Init(const Theme& theme, const void* ttf, int ttfSize) {
    sTheme = theme;
    ImGuiIO& io = ImGui::GetIO();
    if (io.Fonts->TexID) {  // already uploaded: adding fonts now would not reach the renderer
        std::fprintf(stderr, "[ui] the font atlas was already built: using ImGui's default font\n");
        return false;
    }
    for (float px : kSizes) {
        ImFontConfig cfg;
        cfg.FontDataOwnedByAtlas = false;  // static data: ImGui must not free it
        cfg.OversampleH = px < 30 ? 2 : 1;  // big text needs no sub-pixel positions (and the atlas stays small)
        cfg.OversampleV = 1;
        cfg.PixelSnapH = px >= 30;
        std::snprintf(cfg.Name, sizeof cfg.Name, "PortUi %.0fpx", px);
        if (ImFont* f = io.Fonts->AddFontFromMemoryTTF(const_cast<void*>(ttf), ttfSize, px, &cfg, kRanges)) {
            sFonts.push_back(f);
        }
    }
    return !sFonts.empty();
}

float Scale() {
    const float h = ImGui::GetMainViewport()->Size.y;
    return h > 0.0f ? std::clamp(h / 1080.0f, 0.85f, 2.5f) : 1.0f;
}

ImFont* Font(float sizeAt1080) {
    if (sFonts.empty()) return ImGui::GetFont();
    const float want = sizeAt1080 * Scale();
    ImFont* best = sFonts[0];
    for (ImFont* f : sFonts) {  // the nearest, by ratio
        if (std::fabs(std::log(f->FontSize / want)) < std::fabs(std::log(best->FontSize / want))) best = f;
    }
    return best;
}

float Em() {
    return Font(20)->FontSize;
}

void PushStyle() {
    const Theme& t = sTheme;
    const float s = Em() / 20.0f;
    const ImVec4 none(0, 0, 0, 0), line(1, 1, 1, 0.08f);
    const std::pair<ImGuiCol, ImVec4> colors[] = {
        { ImGuiCol_Text, t.text },
        { ImGuiCol_TextDisabled, t.dim },
        { ImGuiCol_WindowBg, t.panel },
        { ImGuiCol_ChildBg, none },
        { ImGuiCol_PopupBg, Alpha(Lighter(t.panel, 0.03f), 0.99f) },
        { ImGuiCol_Border, line },
        { ImGuiCol_BorderShadow, none },
        { ImGuiCol_FrameBg, t.control },
        { ImGuiCol_FrameBgHovered, Lighter(t.control, 0.05f) },
        { ImGuiCol_FrameBgActive, Lighter(t.control, 0.09f) },
        { ImGuiCol_TitleBg, t.side },
        { ImGuiCol_TitleBgActive, t.side },
        { ImGuiCol_TitleBgCollapsed, t.side },
        { ImGuiCol_ScrollbarBg, none },
        { ImGuiCol_ScrollbarGrab, ImVec4(1, 1, 1, 0.12f) },
        { ImGuiCol_ScrollbarGrabHovered, ImVec4(1, 1, 1, 0.20f) },
        { ImGuiCol_ScrollbarGrabActive, ImVec4(1, 1, 1, 0.28f) },
        { ImGuiCol_CheckMark, t.accent },
        { ImGuiCol_SliderGrab, t.accent },
        { ImGuiCol_SliderGrabActive, Lighter(t.accent, 0.12f) },
        { ImGuiCol_Button, t.control },
        { ImGuiCol_ButtonHovered, Lighter(t.control, 0.07f) },
        { ImGuiCol_ButtonActive, Alpha(t.accent, 0.55f) },
        { ImGuiCol_Header, Alpha(t.accent, 0.22f) },
        { ImGuiCol_HeaderHovered, Alpha(t.accent, 0.32f) },
        { ImGuiCol_HeaderActive, Alpha(t.accent, 0.45f) },
        { ImGuiCol_Separator, line },
        { ImGuiCol_SeparatorHovered, line },
        { ImGuiCol_SeparatorActive, line },
        { ImGuiCol_ResizeGrip, none },
        { ImGuiCol_ResizeGripHovered, none },
        { ImGuiCol_ResizeGripActive, none },
        { ImGuiCol_TableHeaderBg, t.side },
        { ImGuiCol_TableBorderStrong, line },
        { ImGuiCol_TableBorderLight, line },
        { ImGuiCol_TableRowBg, none },
        { ImGuiCol_TableRowBgAlt, ImVec4(1, 1, 1, 0.02f) },
        { ImGuiCol_TextSelectedBg, Alpha(t.accent, 0.35f) },
        { ImGuiCol_PlotHistogram, t.accent },
        { ImGuiCol_NavCursor, t.accent },
        { ImGuiCol_ModalWindowDimBg, ImVec4(0, 0, 0, 0.55f) },
    };
    for (auto& c : colors) ImGui::PushStyleColor(c.first, c.second);
    const std::pair<ImGuiStyleVar, ImVec2> vec[] = {
        { ImGuiStyleVar_WindowPadding, ImVec2(22, 18) * s },
        { ImGuiStyleVar_FramePadding, ImVec2(10, 6) * s },
        { ImGuiStyleVar_ItemSpacing, ImVec2(10, 8) * s },
        { ImGuiStyleVar_ItemInnerSpacing, ImVec2(8, 6) * s },
        { ImGuiStyleVar_CellPadding, ImVec2(6, 5) * s },
        { ImGuiStyleVar_SeparatorTextPadding, ImVec2(0, 4) * s },
    };
    for (auto& v : vec) ImGui::PushStyleVar(v.first, v.second);
    const std::pair<ImGuiStyleVar, float> one[] = {
        { ImGuiStyleVar_WindowRounding, 10 * s },
        { ImGuiStyleVar_WindowBorderSize, 1.0f },
        { ImGuiStyleVar_ChildRounding, 8 * s },
        { ImGuiStyleVar_ChildBorderSize, 0.0f },
        { ImGuiStyleVar_PopupRounding, 8 * s },
        { ImGuiStyleVar_PopupBorderSize, 1.0f },
        { ImGuiStyleVar_FrameRounding, 6 * s },
        { ImGuiStyleVar_FrameBorderSize, 0.0f },
        { ImGuiStyleVar_IndentSpacing, 20 * s },
        { ImGuiStyleVar_ScrollbarSize, 12 * s },
        { ImGuiStyleVar_ScrollbarRounding, 6 * s },
        { ImGuiStyleVar_GrabMinSize, 12 * s },
        { ImGuiStyleVar_GrabRounding, 4 * s },
    };
    for (auto& v : one) ImGui::PushStyleVar(v.first, v.second);
    const bool font = !sFonts.empty();
    if (font) ImGui::PushFont(Font(20));
    sPushed.push_back({ (int)IM_ARRAYSIZE(colors), (int)(IM_ARRAYSIZE(vec) + IM_ARRAYSIZE(one)), font });
}

void PopStyle() {
    if (sPushed.empty()) return;
    const Pushed p = sPushed.back();
    sPushed.pop_back();
    if (p.font) ImGui::PopFont();
    ImGui::PopStyleVar(p.vars);
    ImGui::PopStyleColor(p.colors);
}

void BeginScreen(float widthEm, float heightEm) {
    sHoverText = sFocusText = sAnnounce = nullptr;
    sSidebar = false;
    sArea = sSelectedItem = -1;  // (until a page list says otherwise)
    sScreenFrame = ImGui::GetFrameCount();
    const ImGuiViewport* vp = ImGui::GetMainViewport();
    const bool fill = widthEm <= 0.0f || heightEm <= 0.0f;
    if (fill) {
        ImGui::SetNextWindowPos(vp->Pos, ImGuiCond_Always);
        ImGui::SetNextWindowSize(vp->Size, ImGuiCond_Always);
    } else {
        const ImVec2 size((std::min)(W(widthEm), vp->Size.x * 0.94f), (std::min)(W(heightEm), vp->Size.y * 0.92f));
        ImGui::SetNextWindowPos(vp->Pos + vp->Size * 0.5f, ImGuiCond_Always, ImVec2(0.5f, 0.5f));
        ImGui::SetNextWindowSize(size, ImGuiCond_Always);
    }
    PushStyle();
    if (fill) {  // square, and the content kept off the edges (a TV can crop a few percent of the picture)
        const float em = Em();
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
        sPushed.back().vars += 2;
        // the margin is for the screen's own window only: Header (the first thing in it) takes it off again, or
        // the drop-down lists and popups opened from it would get it too
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2((std::max)(em * 1.5f, vp->Size.x * 0.04f),
                                                                (std::max)(em * 1.0f, vp->Size.y * 0.04f)));
        sFillPadding = true;
    }
}

static void PopFillPadding() {
    if (!sFillPadding) return;
    ImGui::PopStyleVar();
    sFillPadding = false;
}

void EndScreen() {
    PopFillPadding();
    sBackBlocked = ImGui::IsPopupOpen(nullptr, ImGuiPopupFlags_AnyPopupId | ImGuiPopupFlags_AnyPopupLevel) ||
                   ImGui::IsAnyItemActive();
    PopStyle();
}

void Header(const char* title, const char* subtitle) {
    PopFillPadding();  // (the window has its padding now: see BeginScreen)
    ImDrawList* dl = ImGui::GetWindowDrawList();
    const ImVec2 p = ImGui::GetCursorScreenPos();
    const float w = ImGui::GetContentRegionAvail().x, em = Em();
    ImFont* big = Font(30);
    const float bh = big->FontSize;
    dl->AddText(big, bh, p, Col(sTheme.text), title);
    const float tw = big->CalcTextSizeA(bh, FLT_MAX, 0.0f, title).x;
    if (subtitle && *subtitle) {
        ImFont* small = Font(16);
        const ImVec2 sz = small->CalcTextSizeA(small->FontSize, FLT_MAX, 0.0f, subtitle);
        dl->AddText(small, small->FontSize, ImVec2(p.x + w - sz.x, p.y + bh - small->FontSize * 1.15f),
                    Col(sTheme.dim), subtitle);
    }
    // under it: a hairline across, and a slanted bar in the accent colour under the title
    const float y = p.y + bh + em * 0.3f, th = em * 0.2f, k = th;
    dl->AddRectFilled(ImVec2(p.x, y + th - 1.0f), ImVec2(p.x + w, y + th), Col(ImVec4(1, 1, 1, 0.08f)));
    const float bw = tw + em;
    dl->AddQuadFilled(ImVec2(p.x, y), ImVec2(p.x + bw, y), ImVec2(p.x + bw - k, y + th), ImVec2(p.x, y + th),
                      Col(sTheme.accent));
    ImGui::Dummy(ImVec2(w, bh + em * 0.3f + th + em * 0.5f));
}

bool BeginSidebar(float widthEm) {
    sSideIndex = 0;
    sSelectedItem = -1;
    sArea = NavArea();
    const float em = Em(), h = ImGui::GetContentRegionAvail().y - FooterHeight();
    ImGui::PushStyleColor(ImGuiCol_ChildBg, sTheme.side);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(em * 0.45f, em * 0.55f));
    const bool open = ImGui::BeginChild("##pages", ImVec2(W(widthEm), (std::max)(h, em * 4)),
                                        ImGuiChildFlags_NavFlattened | ImGuiChildFlags_AlwaysUseWindowPadding,
                                        ImGuiWindowFlags_NoScrollbar);
    ImGui::PopStyleVar();
    ImGui::PopStyleColor();
    sSideWin = ImGui::GetCurrentWindow();
    sLockSide = sArea == 1 && sFocusItem < 0;  // the cursor is on the page (and stays there)
    if (sLockSide) ImGui::PushItemFlag(ImGuiItemFlags_NoNav, true);
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0, em * 0.2f));
    sSideItemH = em * 1.9f;
    return open;
}

bool SidebarItem(const char* label, bool selected, bool follow) {
    const int index = sSideIndex++;
    if (selected) sSelectedItem = index;
    ImDrawList* dl = ImGui::GetWindowDrawList();
    const float em = Em(), h = sSideItemH, w = ImGui::GetContentRegionAvail().x;
    const ImVec2 p = ImGui::GetCursorScreenPos();
    ImGui::PushID(index);
    // ImGui draws none of its own highlights here (rectangles, which clash with the slanted bands below)
    const ImVec4 none(0, 0, 0, 0);
    ImGui::PushStyleColor(ImGuiCol_Header, none);
    ImGui::PushStyleColor(ImGuiCol_HeaderHovered, none);
    ImGui::PushStyleColor(ImGuiCol_HeaderActive, none);
    ImGui::PushStyleColor(ImGuiCol_NavCursor, none);
    bool chosen = ImGui::Selectable("##item", false, ImGuiSelectableFlags_None, ImVec2(w, h));
    ImGui::PopStyleColor(4);
    ImGui::PopID();
    const ImGuiContext& g = *ImGui::GetCurrentContext();
    if (index == sFocusItem) {  // (only moves the cursor: the item is not pressed)
        ImGui::FocusItem();
        sFocusItem = -1;
        sLeavingBody = true;
    }
    if (selected && follow) ImGui::SetItemDefaultFocus();  // the cursor starts on the open page
    const bool cursor = ImGui::IsItemFocused() && ImGui::GetIO().NavVisible;  // the gamepad / keyboard cursor
    // A (or Enter) on a page's name, or Right: to the page's first control (the cursor may still count as hidden
    // on the first press after the menu opens, so only where it is matters here)
    const ImGuiID id = ImGui::GetItemID();
    const bool byPad = chosen && (g.NavActivateId == id || g.NavActivatePressedId == id);  // (not the mouse)
    if (follow && ImGui::IsItemFocused() && (byPad || NavMoving(ImGuiDir_Right))) {
        sEnterBody = true;
        sEnterVisible = true;  // (scrolled with the right stick first: to what is in view)
    }
    if (follow && !selected && cursor) chosen = true;
    // a band with rounded corners and a bar down its left side: the open page (dimmer while the cursor is on the
    // page itself), or an action under the cursor; a faint one under the mouse
    const bool open = selected || (follow && cursor);  // (the page the cursor just reached opens this frame)
    const bool held = ImGui::IsItemActive();
    const float r = em * 0.3f;
    const auto band = [&](ImU32 c) { dl->AddRectFilled(p, ImVec2(p.x + w, p.y + h), c, r); };
    const auto edge = [&](ImU32 c) {
        dl->AddRectFilled(p, ImVec2(p.x + em * 0.22f, p.y + h), c, r, ImDrawFlags_RoundCornersLeft);
    };
    const ImVec4 white(1, 1, 1, 1);
    // Only the cursor's item is lit in the list (user, 12-15: with the cursor on Resume or Quit Game, the open
    // page's band beside it looked like two things chosen): on Resume or Quit Game it is that one's in orange, and
    // the open page shows none; on the page itself the open page keeps its dimmer band, to say which page it is.
    // The mouse's faint band only while the mouse is what is used (not under a resting pointer while the
    // controller or keys move the cursor)
    const bool cursorElsewhere = sArea == 0 && !ImGui::IsItemFocused();  // (on another item of the list)
    if (open && !cursorElsewhere) {
        const bool here = sArea != 1;
        band(Col(sTheme.accent, here ? 0.20f : 0.10f));
        edge(Col(sTheme.accent, here ? 1.0f : 0.45f));
    } else if (cursor) {
        band(Col(sTheme.accent, held ? 0.28f : 0.20f));
        edge(Col(sTheme.accent));
    } else if (ImGui::IsItemHovered() && !ImGui::GetIO().NavVisible) {
        band(Col(white, held ? 0.09f : 0.05f));
    }
    const ImVec4 tc = (open && !cursorElsewhere) || cursor ? sTheme.text : Mix(sTheme.text, sTheme.dim, 0.35f);
    dl->AddText(ImVec2(p.x + em * 0.9f, p.y + (h - em) * 0.5f), Col(tc), label);
    return chosen;
}

void SidebarBottom(int items) {
    const float spacing = ImGui::GetStyle().ItemSpacing.y;
    const float y = ImGui::GetWindowHeight() - ImGui::GetStyle().WindowPadding.y - items * (sSideItemH + spacing) + spacing;
    if (y > ImGui::GetCursorPosY()) ImGui::SetCursorPosY(y);
}

void EndSidebar() {
    sSideCount = sSideIndex;
    ImGui::PopStyleVar();
    if (sLockSide) ImGui::PopItemFlag();
    sLockSide = false;
    ImGui::EndChild();
    sSidebar = true;
}

void PageKeys(int* page, int count) {
    if (count <= 0 || ImGui::IsAnyItemActive() ||
        ImGui::IsPopupOpen(nullptr, ImGuiPopupFlags_AnyPopupId | ImGuiPopupFlags_AnyPopupLevel))
        return;
    // (the triggers too: on an N64 controller R is the right trigger, and Z the left)
    const int d = ImGui::IsKeyPressed(ImGuiKey_GamepadL1, false) || ImGui::IsKeyPressed(ImGuiKey_GamepadL2, false)   ? -1
                  : ImGui::IsKeyPressed(ImGuiKey_GamepadR1, false) || ImGui::IsKeyPressed(ImGuiKey_GamepadR2, false) ? 1
                                                                                                                      : 0;
    if (d == 0) return;
    *page = (*page + d + count) % count;
    if (sArea == 1) {
        sEnterBody = true;  // the cursor was on the page: to the new page's first control
    } else {
        sFocusItem = *page;  // to the new page's name
    }
}

bool BeginBody(int page) {
    const float em = Em();
    sBodyBesideList = sSidebar;
    if (sSidebar) ImGui::SameLine(0.0f, em * 0.8f);
    sSidebar = false;
    const float h = ImGui::GetContentRegionAvail().y - FooterHeight();
    if (page >= 0 && page != sBodyPage) ImGui::SetNextWindowScroll(ImVec2(0.0f, 0.0f));  // a new page: its top
    if (page >= 0) sBodyPage = page;
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(em * 0.3f, em * 0.2f));
    const bool open = ImGui::BeginChild("##body", ImVec2(0, (std::max)(h, em * 4)),
                                        ImGuiChildFlags_NavFlattened | ImGuiChildFlags_AlwaysUseWindowPadding);
    ImGui::PopStyleVar();
    if (sBodyBesideList) {
        sBodyWin = ImGui::GetCurrentWindow();
        sLockBody = (sArea == 0 && !sEnterBody) || sLeavingBody;  // the cursor is (going) on the page list
        sLeavingBody = false;
        if (sLockBody) ImGui::PushItemFlag(ImGuiItemFlags_NoNav, true);
        if (sEnterBody) {
            if (sEnterVisible && ImGui::GetScrollY() > 0.5f) {
                FocusFirstVisible();
            } else {
                FocusNextItem();
            }
        }
        sEnterBody = sEnterVisible = false;
    }
    return open;
}

void EndBody() {
    if (sBodyBesideList) {
        // Left with nothing further left on the page (ImGui found nowhere to go): back to the page's name
        const ImGuiContext& g = *ImGui::GetCurrentContext();
        // developer aid: XG2_NAV_LOG=1 writes each cursor move to nav_log.txt
        static FILE* sNavLog = std::getenv("XG2_NAV_LOG") ? std::fopen("nav_log.txt", "w") : nullptr;
        if (sNavLog && (g.NavMoveSubmitted || g.NavActivateId || ImGui::IsKeyPressed(ImGuiKey_GamepadFaceRight, false))) {
            std::fprintf(sNavLog,
                         "frame %d area %d selected %d nav \"%s\" id %08X dir %d flags %X scoring %d local %08X other %08X "
                         "rect %.0f,%.0f-%.0f,%.0f\n",
                         ImGui::GetFrameCount(), sArea, sSelectedItem, g.NavWindow ? g.NavWindow->Name : "-", g.NavId,
                         (int)g.NavMoveDir, (unsigned)g.NavMoveFlags, (int)g.NavMoveScoringItems,
                         g.NavMoveResultLocal.ID, g.NavMoveResultOther.ID, g.NavScoringRect.Min.x,
                         g.NavScoringRect.Min.y, g.NavScoringRect.Max.x, g.NavScoringRect.Max.y);
            std::fflush(sNavLog);
        }
        if (sArea == 1 && sSelectedItem >= 0 && NavMoving(ImGuiDir_Left) && g.NavMoveResultLocal.ID == 0 &&
            g.NavMoveResultOther.ID == 0) {
            ImGui::NavMoveRequestCancel();
            sFocusItem = sSelectedItem;
        }
        // Up from the page list's top, or Down from its bottom (nothing further that way): round to the other
        // end, so Quit Game is one press up from the first page (user, 12-14)
        const bool up = NavMoving(ImGuiDir_Up), down = NavMoving(ImGuiDir_Down);
        if (sArea == 0 && sSideCount > 1 && (up || down) && g.NavMoveResultLocal.ID == 0 &&
            g.NavMoveResultOther.ID == 0) {
            ImGui::NavMoveRequestCancel();
            sFocusItem = up ? sSideCount - 1 : 0;
        }
        if (sLockBody) ImGui::PopItemFlag();
        sLockBody = false;
        sBodyBesideList = false;
    }
    // the right stick scrolls the page, wherever the cursor is: on the page list too (user, 12-12; as Steam's Big
    // Picture). Faster the further it is pushed; the cursor's next move starts from what is in view
    const ImGuiContext& g = *ImGui::GetCurrentContext();
    if ((g.IO.ConfigFlags & ImGuiConfigFlags_NavEnableGamepad) &&
        !ImGui::IsPopupOpen(nullptr, ImGuiPopupFlags_AnyPopupId | ImGuiPopupFlags_AnyPopupLevel)) {
        const float s = ImGui::GetKeyData(ImGuiKey_GamepadRStickDown)->AnalogValue -
                        ImGui::GetKeyData(ImGuiKey_GamepadRStickUp)->AnalogValue;
        if (s != 0.0f) {
            ImGui::SetScrollY(ImGui::GetScrollY() + s * std::fabs(s) * Em() * 45.0f * g.IO.DeltaTime);
        }
    }
    ImGui::EndChild();
}

void BeforeNewFrame() {
    ImGuiContext* ctx = ImGui::GetCurrentContext();
    if (!ctx) return;
    ImGuiContext& g = *ctx;
    static const ImGuiKey kStick[4] = { ImGuiKey_GamepadLStickLeft, ImGuiKey_GamepadLStickRight,
                                        ImGuiKey_GamepadLStickUp, ImGuiKey_GamepadLStickDown };
    static const ImGuiKey kPad[4] = { ImGuiKey_GamepadDpadLeft, ImGuiKey_GamepadDpadRight, ImGuiKey_GamepadDpadUp,
                                      ImGuiKey_GamepadDpadDown };
    if (!(g.IO.ConfigFlags & ImGuiConfigFlags_NavEnableGamepad) || g.FrameCount - sScreenFrame > 2) {
        sStickDir = -1;  // (no screen up: ImGui gets the stick as it is)
        return;
    }
    // the stick's events, taken out: ImGui would scroll the page with them. The backend queues an analog key's
    // value only when it differs from ImGui's: kept at 0 here, a stick pushed is queued every frame, and one let go
    // (0) isn't, so no event means centred
    float v[4] = {};
    for (ImGuiInputEvent& e : g.InputEventsQueue) {
        if (e.Type != ImGuiInputEventType_Key) continue;
        for (int k = 0; k < 4; k++) {
            if (e.Key.Key == kStick[k]) {
                v[k] = e.Key.AnalogValue;
                e.Key.Down = false;
                e.Key.AnalogValue = 0.0f;
            }
        }
    }
    // its direction: the stronger axis, past half way (let go below 0.3, so it doesn't flicker at the edge)
    const float x = v[1] - v[0], y = v[3] - v[2];
    if (sStickDir < 0 || v[sStickDir] < 0.3f) {
        sStickDir = -1;
        if ((std::max)(std::fabs(x), std::fabs(y)) >= 0.5f) {
            sStickDir = std::fabs(y) >= std::fabs(x) ? (y < 0.0f ? 2 : 3) : (x < 0.0f ? 0 : 1);
        }
    }
    // merged into the d-pad (held, it repeats at the d-pad's rate). A d-pad key with no event this frame is as
    // the pad's own button is (the backend queues only changes)
    for (int k = 0; k < 4; k++) {
        const bool want = sStickDir == k;
        bool queued = false;
        for (ImGuiInputEvent& e : g.InputEventsQueue) {
            if (e.Type == ImGuiInputEventType_Key && e.Key.Key == kPad[k]) {
                queued = true;
                e.Key.Down = e.Key.Down || want;
                e.Key.AnalogValue = e.Key.Down ? 1.0f : 0.0f;
            }
        }
        if (!queued && want && !ImGui::GetKeyData(kPad[k])->Down) g.IO.AddKeyEvent(kPad[k], true);
    }
}

// (FooterHeight above is what this takes, with the item spacing before each part: 0.4 em at 20 px text)
void Footer(const char* text, const char* padKeys, const char* keyKeys) {
    const float em = Em();
    ImDrawList* dl = ImGui::GetWindowDrawList();
    const ImVec2 p = ImGui::GetCursorScreenPos();
    const float w = ImGui::GetContentRegionAvail().x;
    dl->AddRectFilled(p, ImVec2(p.x + w, p.y + 1.0f), Col(ImVec4(1, 1, 1, 0.08f)));
    ImGui::Dummy(ImVec2(w, 1.0f));
    // what the control under the cursor does: two lines at most (clipped)
    const char* d = sAnnounce ? sAnnounce : sHoverText ? sHoverText : sFocusText ? sFocusText : text;
    ImGui::BeginChild("##describe", ImVec2(w, em * 2.5f), ImGuiChildFlags_None,
                      ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoNav | ImGuiWindowFlags_NoInputs);
    if (d && *d) {
        ImGui::PushStyleColor(ImGuiCol_Text, Mix(sTheme.text, sTheme.dim, 0.3f));
        ImGui::TextWrapped("%s", d);
        ImGui::PopStyleColor();
    }
    ImGui::EndChild();
    // the controls, at the right of the bottom line
    ImFont* small = Font(16);
    const ImVec2 at = ImGui::GetCursorScreenPos();
    const char* keys = UsingGamepad() ? padKeys : keyKeys;
    if (keys && *keys) {
        const ImVec2 sz = small->CalcTextSizeA(small->FontSize, FLT_MAX, 0.0f, keys);
        dl->AddText(small, small->FontSize, ImVec2(at.x + w - sz.x, at.y), Col(sTheme.dim), keys);
    }
    ImGui::Dummy(ImVec2(w, small->FontSize));
}

bool BackPressed() {
    if (sBackBlocked || ImGui::IsPopupOpen(nullptr, ImGuiPopupFlags_AnyPopupId | ImGuiPopupFlags_AnyPopupLevel) ||
        ImGui::IsAnyItemActive() || !ImGui::IsKeyPressed(ImGuiKey_GamepadFaceRight, false))
        return false;
    if (sArea == 1 && sSelectedItem >= 0) {  // on a page beside a page list: back to the page's name first
        sFocusItem = sSelectedItem;
        return false;
    }
    return true;
}

bool BeginRows(const char* id, float labelEm) {
    if (!ImGui::BeginTable(id, 2, ImGuiTableFlags_None)) return false;
    ImGui::TableSetupColumn("##name", ImGuiTableColumnFlags_WidthFixed, W(labelEm));
    ImGui::TableSetupColumn("##control", ImGuiTableColumnFlags_WidthStretch);
    return true;
}

void EndRows() {
    ImGui::EndTable();
}

void Row(const char* label, float controlEm) {
    ImGui::TableNextRow();
    ImGui::TableSetColumnIndex(0);
    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted(label);
    ImGui::TableSetColumnIndex(1);
    ImGui::SetNextItemWidth((std::min)(W(controlEm), ImGui::GetContentRegionAvail().x));
}

void Section(const char* title) {
    ImGui::TableNextRow();
    ImGui::TableSetColumnIndex(0);
    if (ImGui::TableGetRowIndex() > 0) ImGui::Dummy(ImVec2(0, Em() * 0.4f));
    if (title && *title) {
        ImGui::PushFont(Font(16));
        ImGui::TextColored(sTheme.accent, "%s", title);
        ImGui::PopFont();
    }
}

void Hint(const char* text) {
    ImGui::PushStyleColor(ImGuiCol_Text, sTheme.dim);
    ImGui::TextWrapped("%s", text);
    ImGui::PopStyleColor();
}

void Describe(const char* text) {
    if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled)) {
        sHoverText = text;
    } else if (ImGui::IsItemFocused() && ImGui::GetIO().NavVisible) {
        sFocusText = text;
    }
}

void Announce(const char* text) {
    sAnnounce = text;
}

bool Tab(const char* label, bool selected, float widthEm) {
    const ImVec4 bg = selected ? sTheme.accent : sTheme.control;
    ImGui::PushStyleColor(ImGuiCol_Button, bg);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, selected ? bg : Mix(sTheme.control, sTheme.text, 0.12f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, sTheme.accent);
    ImGui::PushStyleColor(ImGuiCol_Text, selected ? sTheme.panel : sTheme.text);
    const bool chosen = ImGui::Button(label, ImVec2(W(widthEm), 0.0f));
    ImGui::PopStyleColor(4);
    return chosen;
}

bool Choice(const char* label, bool selected, float widthEm) {
    if (selected) {
        ImGui::PushStyleColor(ImGuiCol_Button, sTheme.accent);
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, Lighter(sTheme.accent, 0.08f));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, Lighter(sTheme.accent, 0.12f));
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.06f, 0.07f, 0.09f, 1.0f));
    }
    const bool pressed = ImGui::Button(label, ImVec2(W(widthEm), 0));
    if (selected) ImGui::PopStyleColor(4);
    return pressed && !selected;
}

bool UsingGamepad() {
    static int frame = -1;
    static bool pad = (ImGui::GetIO().BackendFlags & ImGuiBackendFlags_HasGamepad) != 0;
    if (frame == ImGui::GetFrameCount()) return pad;
    frame = ImGui::GetFrameCount();
    // the keys run: the keyboard's, the gamepad's, then the mouse's and the modifiers
    for (int k = ImGuiKey_NamedKey_BEGIN; k <= ImGuiKey_GamepadRStickDown; k++) {
        if (ImGui::IsKeyPressed((ImGuiKey)k, false)) pad = k >= ImGuiKey_GamepadStart;
    }
    const ImVec2 d = ImGui::GetIO().MouseDelta;
    if (d.x != 0.0f || d.y != 0.0f || ImGui::IsMouseClicked(ImGuiMouseButton_Left)) pad = false;
    return pad;
}

void Toast(const char* id, const char* text, float alpha) {
    if (alpha <= 0.0f) return;
    const ImGuiViewport* vp = ImGui::GetMainViewport();
    PushStyle();
    ImGui::PushStyleVar(ImGuiStyleVar_Alpha, (std::min)(1.0f, alpha));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(Em() * 0.9f, Em() * 0.55f));
    ImGui::SetNextWindowPos(ImVec2(vp->Pos.x + vp->Size.x * 0.5f, vp->Pos.y + vp->Size.y - Em() * 2.0f),
                            ImGuiCond_Always, ImVec2(0.5f, 1.0f));
    ImGui::SetNextWindowBgAlpha(0.88f);
    ImGui::Begin(id, nullptr,
                 ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_NoNav |
                     ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_AlwaysAutoResize |
                     ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoDocking);
    ImGui::TextUnformatted(text);
    ImGui::End();
    ImGui::PopStyleVar(2);
    PopStyle();
}

}  // namespace PortUi
