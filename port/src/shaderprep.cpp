// port/src/shaderprep.cpp: before the game starts, the renderer's shaders are compiled (on all cores) and kept in
// cache/shader_cache.bin, so none is compiled during play (a compile takes 10-30 ms: a visible hitch at high frame
// rates). Only the first start (or the first after an update that changes the shaders) has any to do; this screen
// shows how far it is meanwhile. The list of shaders the game uses ships as assets/xg2_shaders.txt (made with
// tools/shader_list.py from a shader_cache.bin); any shader not on it is compiled once when first needed.
#include <ship/window/Window.h>
#include <ship/window/gui/Gui.h>
#include <ship/window/gui/GuiWindow.h>
#include <ship/config/ConsoleVariable.h>
#include <ship/core/Context.h>
#include <fast/Fast3dWindow.h>
#include <imgui.h>
#include <SDL3/SDL_filesystem.h>

#include "version.h"
#include "ui/portui.h"

#include <atomic>
#include <cfloat>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <string>
#include <thread>
#include <vector>

namespace Fast {
#ifdef _WIN32
int Xg2ShadersBegin(const std::string& cacheFile, const std::vector<std::string>& listFiles);  // gfx_direct3d11.cpp
int Xg2ShadersLeft();
#else
// Linux renders with OpenGL, whose driver keeps its own shader cache on disk: nothing to prepare here
int Xg2ShadersBegin(const std::string&, const std::vector<std::string>&) {
    return 0;
}
int Xg2ShadersLeft() {
    return 0;
}
#endif
}  // namespace Fast

namespace {
class ShaderPrep : public Ship::GuiWindow {
  public:
    ShaderPrep(std::shared_ptr<Ship::ConsoleVariable> cvars, std::shared_ptr<Ship::Window> window, int total)
        : GuiWindow(cvars, window, "gXg2.ShaderPrepOpen", true, XG2_NAME, ImVec2(-1, -1),
                    PortUi::kScreenFlags | ImGuiWindowFlags_NoNav),
          mTotal(total) {
    }
    std::atomic<int> mLeft{ 0 };
    void Draw() override {
        if (!IsVisible()) return;
        PortUi::BeginScreen(30.0f, 11.0f);
        GuiWindow::Draw();
        PortUi::EndScreen();
    }

  protected:
    void UpdateElement() override {
    }
    void DrawElement() override {
        const int done = mTotal - mLeft.load();
        PortUi::Header(XG2_NAME, "first start");
        ImGui::TextUnformatted("Preparing shaders");
        char text[64];
        std::snprintf(text, sizeof text, "%d / %d", done, mTotal);
        ImGui::ProgressBar(mTotal > 0 ? (float)done / mTotal : 1.0f, ImVec2(-FLT_MIN, 0), text);
        PortUi::Hint("Only on the first start (and after updates), so the game never pauses to prepare one while "
                     "you play.");
    }

  private:
    int mTotal;
};
}  // namespace

void Xg2PrepareShaders(std::shared_ptr<Ship::ConsoleVariable> cvars, std::shared_ptr<Ship::Window> window) {
    std::vector<std::string> lists{ Ship::Context::GetPathRelativeToAppDirectory("assets/xg2_shaders.txt") };
    if (const char* base = SDL_GetBasePath()) {
        lists.push_back((std::filesystem::u8path(base) / "assets" / "xg2_shaders.txt").string());
    }
    // the cache lives in the data folder's cache/: RecompLauncher's guide puts caches under {data}/cache, which its
    // backups and cloud saves leave out (12-12). One from before, beside the settings, is moved there.
    const std::string cacheFile = Ship::Context::GetPathRelativeToAppDirectory("cache/shader_cache.bin");
#ifdef _WIN32
    {
        std::error_code ec;
        const auto now = std::filesystem::u8path(cacheFile);
        const auto old = std::filesystem::u8path(Ship::Context::GetPathRelativeToAppDirectory("shader_cache.bin"));
        std::filesystem::create_directories(now.parent_path(), ec);
        if (!std::filesystem::exists(now, ec) && std::filesystem::exists(old, ec)) std::filesystem::rename(old, now, ec);
    }
#endif
    const int total = Fast::Xg2ShadersBegin(cacheFile, lists);
    if (total <= 0) {
        return;
    }
    cvars->SetInteger("gXg2.ShaderPrepOpen", 1);
    auto prep = std::make_shared<ShaderPrep>(cvars, window, total);
    prep->mLeft = total;
    window->GetGui()->AddGuiWindow(prep);
    // an empty frame (only G_ENDDL) draws the GUI; each frame also takes in the finished shaders (StartFrame)
    static uint32_t kEmptyList[2] = { 0xDF000000u, 0 };
    auto fast = std::dynamic_pointer_cast<Fast::Fast3dWindow>(window);
    while (window->IsRunning()) {
        window->HandleEvents();
        if (fast) fast->DrawAndRunGraphicsCommands((Gfx*)kEmptyList, {});
        else window->RunGuiOnly();
        prep->mLeft = Fast::Xg2ShadersLeft();
        if (prep->mLeft.load() == 0) break;
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    prep->Hide();
    if (!window->IsRunning()) {  // closed while preparing: what is done is kept
        std::fprintf(stderr, "[xg2] closed normally\n");  // (as main.cpp's kClosedNormally: the next start checks)
        std::fflush(nullptr);
        std::quick_exit(0);
    }
}
