// Types in slope's own editor, one frame at a time on a clock that this program owns, and sends the frames to ffmpeg.
// It reaches private members of slope, so build it with -fno-access-control. It edits the files, so run it on a copy:
//   LIVE=deck OUT=deck.mp4 ./live --project_path copy_of/deck --resolution 1920x1080 --hidden_window --no_slide_numbers
#include "geo.h"
#include "slides/core/Slideshow.h"
#include "slides/output/Outputs.h"
#include "slides/output/VideoEncoder.h"
#include "imgui_internal.h"
#include <dlfcn.h>
#include <time.h>
#include <unistd.h>
#include <random>

static bool owned = false;
static timespec fake;
static pid_t main_thread = 0;
extern "C" int clock_gettime(clockid_t id, timespec* t) noexcept {
    static auto real = (int (*)(clockid_t, timespec*))dlsym(RTLD_NEXT, "clock_gettime");
    if (!owned || gettid() != main_thread)
        return real(id, t);
    if (++fake.tv_nsec >= 1000000000) fake.tv_nsec -= 1000000000, fake.tv_sec++; // waiting loops still end
    *t = fake;
    return 0;
}

constexpr int fps = 60;
DeckLoader deck;
Slideshow* show;
output::VideoEncoder* video = nullptr;
bool recording = false;
int frames = 0;
std::string stills;
float seconds() { return frames / float(fps); }

ImVec2 win_pos, win_size;
bool pane = false;
std::string name_;
std::string badge; float badge_time = 0;
ImVec2 mouse(-100, -100);

// Moves the editor up so that its title and its toolbar leave the picture. What goes below the picture still does.
void onlyCode() {
    auto& windows = ImGui::GetCurrentContext()->Windows;
    float up = 0;
    for (ImGuiWindow* w : windows)
        if (w->Active && std::string(w->Name).find("/##body") != std::string::npos) up = w->Pos.y - 6;
    for (ImGuiWindow* w : windows)
        if (w->Active && w->RootWindow && std::string(w->RootWindow->Name) == "Hot-reload files (E)") {
            for (auto& v : w->DrawList->VtxBuffer)
                if (v.pos.y < 1079) v.pos.y -= up;
            for (auto& cmd : w->DrawList->CmdBuffer) {
                cmd.ClipRect.y -= up;
                if (cmd.ClipRect.w < 1079) cmd.ClipRect.w -= up;
            }
        }
}

// Direction ball of the first sun of the Tuner, below the options, the background and the title of the group.
// The font has its size during a frame only, so the hook measures it.
ImVec2 ball_center;
float ball_radius = 0;
void findBall() {
    const ImGuiWindow* w = ImGui::FindWindowByName("Animation parameters");
    if (!w || !w->Active) return;
    const float gap = ImGui::GetStyle().ItemSpacing.y, row = ImGui::GetFrameHeight();
    ball_center = ImVec2(w->DC.CursorStartPos.x + 1.5f * row, w->DC.CursorStartPos.y + 3 * (row + gap) + 1 + gap + 1.5f * row);
    ball_radius = 1.5f * row - 2;
}

void hook() {
    ImGui::SetWindowPos("Hot-reload files (E)", win_pos);
    ImGui::SetWindowSize("Hot-reload files (E)", win_size);
    if (ImGui::FindWindowByName("Animation parameters"))
        ImGui::SetWindowPos("Animation parameters", ImVec2(60, 60));
    show->play();
    findBall();
    if (pane)
        onlyCode();
    if (badge_time > 0) {
        badge_time -= 1.f / fps;
        const float size = 54;
        const ImVec2 box = ImGui::GetFont()->CalcTextSizeA(size, FLT_MAX, 0, badge.c_str());
        const int a = int(255 * std::min(1.f, badge_time / 0.25f));
        ImGui::GetForegroundDrawList()->AddText(ImGui::GetFont(), size, ImVec2(1920 - 60 - box.x, 1080 - 60 - box.y), IM_COL32(60, 60, 60, a), badge.c_str());
    }
}
void frame(int n = 1) {
    while (n--) {
        fake.tv_nsec += 1000000000 / fps;
        if (fake.tv_nsec >= 1000000000) fake.tv_nsec -= 1000000000, fake.tv_sec++;
        ImGui::GetIO().AddMousePosEvent(mouse.x, mouse.y);
        const auto px = output::captureToBuffer();
        if (!recording) continue;
        if (video && !video->add(px, polyscope::view::bufferWidth, polyscope::view::bufferHeight)) std::exit(1);
        frames++;
    }
}
void hold(float s) { frame(int(s * fps)); }
void tap(ImGuiKey k) { auto& io = ImGui::GetIO(); io.AddKeyEvent(k, true); frame(); io.AddKeyEvent(k, false); frame(); }
void say(const std::string& s) { badge = s; badge_time = 0.9; }
// Seconds between two keys, never regular. The seed is fixed, so two recordings are the same.
std::mt19937 rng(11);
float chance() { return std::uniform_real_distribution<float>(0, 1)(rng); }
void pause(float s) { hold(s * (0.7f + 0.7f * chance())); }
float beat(char c, char before) {
    float s = std::lognormal_distribution<float>(std::log(0.055f), 0.5f)(rng);
    if (c == before) s *= 0.6f;                                     // the finger is there already
    if (std::ispunct(c) || std::isdigit(c)) s *= 1.5f;              // far from the other keys
    if (before == ' ' && chance() < 0.35f) s += 0.08f + 0.14f * chance(); // looks for the next word
    else if (chance() < 0.04f) s += 0.1f + 0.1f * chance();
    return std::clamp(s, 0.02f, 0.35f);
}
void type(const std::string& s) {
    char before = 0;
    static float late = 0; // what is lost when a beat is rounded to frames
    for (char c : s) {
        late += beat(c, before) * fps;
        const int n = std::max(1, int(late));
        late -= n;
        frame(n);
        if (c == '\n') tap(ImGuiKey_Enter);
        else ImGui::GetIO().AddInputCharacter(c);
        before = c;
    }
    frame();
}
void newItem() {
    type("\n");
    for (int i = 0; i < 2; i++) { frame(2 + int(3 * chance())); tap(ImGuiKey_Backspace); }
}
void save() {
    pause(0.25);
    auto& io = ImGui::GetIO();
    say("Ctrl+S");
    io.AddKeyEvent(ImGuiMod_Ctrl, true);
    tap(ImGuiKey_S);
    io.AddKeyEvent(ImGuiMod_Ctrl, false);
    frame();
}
size_t find(const std::string& s) {
    const size_t at = show->file_editor.buffer.find(s);
    if (at == std::string::npos) { std::cerr << "not in the file: " << s << "\n"; std::exit(1); }
    return at;
}
void caret(size_t at) { show->file_editor.jump_to = int(at); frame(6); }
void caretAfter(const std::string& s) { caret(find(s) + s.size()); }
// selects s as Shift and the arrows do
void select(const std::string& s) {
    caret(find(s));
    auto& io = ImGui::GetIO();
    io.AddKeyEvent(ImGuiMod_Shift, true);
    for (size_t i = 0; i < s.size(); i++) tap(ImGuiKey_RightArrow);
    io.AddKeyEvent(ImGuiMod_Shift, false);
    frame(8);
}
std::mt19937 hand(23); // apart from the typing, which stays the same
float rnd(float a, float b) { return std::uniform_real_distribution<float>(a, b)(hand); }
// One move of a hand: curved, quick at first and slow near the end, a bit shaky.
void stroke(ImVec2 to, float s, float bow) {
    const ImVec2 from = mouse, d(to.x - from.x, to.y - from.y);
    const float length = std::hypot(d.x, d.y), peak = rnd(0.35f, 0.6f), a = rnd(0, 6), b = rnd(0, 6);
    const float shake = std::min(2.f, 0.012f * length);
    const int n = std::max(2, int(s * fps));
    for (int i = 1; i <= n; i++) {
        const float x = std::pow(i / float(n), 0.72f);
        const float e = x * x * x * (10 - 15 * x + 6 * x * x);
        const float side = bow * std::sin(M_PI * std::pow(e, 0.5f + peak)), t = i / fps, k = shake * std::sin(M_PI * e);
        mouse = ImVec2(from.x + e * d.x - side * d.y + k * std::sin(23 * t + a), from.y + e * d.y + side * d.x + k * std::sin(17 * t + b));
        frame();
    }
}
float curve = 1; // more than 1 for paths further from a straight line
void glide(ImVec2 to, float s) {
    const ImVec2 d(to.x - mouse.x, to.y - mouse.y);
    const float length = std::hypot(d.x, d.y), bow = curve * rnd(0.03f, 0.09f) * (rnd(0, 1) < 0.7f ? 1 : -1);
    s *= rnd(0.7f, 0.95f);
    if (length > 150) {
        // lands next to the target, then corrects
        const float miss = rnd(-0.035f, 0.03f), off = rnd(-0.015f, 0.015f);
        stroke(ImVec2(to.x + miss * d.x - off * d.y, to.y + miss * d.y + off * d.x), s, bow);
        frame(int(rnd(1, 5)));
        stroke(to, rnd(0.12f, 0.22f), 0);
    } else
        stroke(to, s, bow);
}
void click() { auto& io = ImGui::GetIO(); frame(int(rnd(4, 10))); io.AddMouseButtonEvent(0, true); frame(4); io.AddMouseButtonEvent(0, false); frame(2); }
ImGuiWindow* window(const std::string& part) {
    for (ImGuiWindow* w : ImGui::GetCurrentContext()->Windows)
        if (std::string(w->Name).find(part) != std::string::npos) return w;
    std::cerr << "no window " << part << "\n"; std::exit(1);
}
void editing(const std::string& file, float scale) {
    auto& e = show->file_editor;
    e.show_tips = name_ == "deck";
    e.text_scale = scale;
    if (!show->wm.isOpen(WindowType::FileEditor)) show->wm.Toggle(WindowType::FileEditor);
    frame(3);
    e.open(Options::ProjectPath + file);
    frame(3);
}

// Where a point of the scene is in the window.
ImVec2 pixel(const vec& p) {
    const glm::vec4 q = polyscope::view::getCameraPerspectiveMatrix() * polyscope::view::getCameraViewMatrix() * glm::vec4(p[0], p[1], p[2], 1);
    return ImVec2((q.x / q.w + 1) / 2 * polyscope::view::windowWidth, (1 - q.y / q.w) / 2 * polyscope::view::windowHeight);
}

#ifndef LIVE_PYTHON // python.cpp has its own main
int main(int argc, char** argv) {
    const std::string name = getenv("LIVE"), out = getenv("OUT");
    name_ = name;
    main_thread = gettid();
    clock_gettime(CLOCK_MONOTONIC, &fake);
    deck.init(name, "deck.yaml", argc, argv);
    show = &deck.slideshow();
    show->display_slide_number = false;

    if (name == "deck") {
        auto file = Mesh::Add("bunny.obj");
        vecs X = placed(file->getVertices());
        auto bunny = Mesh::Add(X, file->getFaces());
        const Geometry geo(bunny->getVertices(), bunny->getFaces());
        const int n = geo.V.size(), ear = 4053;
        const SMat once = geo.M + geo.edge * geo.edge * geo.L, poisson = geo.L + 1e-9 * geo.M;
        vecs flow = geo.gradient(Solver(once).solve(Vec(Vec::Unit(n, ear))));
        for (vec& x : flow) x = -x.normalized();
        Vec d = Solver(poisson).solve(Vec(-geo.divergence(flow)));
        d = d.array() - d[ear];
        if (d.sum() < 0) d = -d;
        auto* q = bunny->pc->addVertexDistanceQuantity("distance", d);
        q->setColorMap("coolwarm")->setMapRange({d.maxCoeff(), -d.maxCoeff()});
        q->setIsolinePeriod(0.09, false);
        q->setIsolineDarkness(0.6);
        q->setEnabled(true);
        deck.registerObject("bunny", bunny);
    }

    // the program of tuner/main.cpp
    if (name == "tuner") {
        // a point to drag in 3D, a list and a color picker
        Params::AddVec("handle", vec(0, -0.7, 0.18));
        Params::AddEnum("falloff", {"linear", "smooth"}, "linear");
        Color color("color", ColorType(0.88, 0.45, 0.27, 1));

        auto spot = Mesh::Add("spot.obj");
        spot->setColor(color);
        auto deform = Snippet::fn<vec(vec)>("deform");
        spot->updater = [=](TimeObject t) {
            spot->pc->updateVertexPositions(spot->eval(deform));
        };

        deck.registerObject("spot", spot);
    }

    show->recompose([](SlideManager& sm) { deck.build(sm); }, {}, {});
    show->onFrame = [] { deck.hotReload(*show); };
    TimeObject::keyframes = &show->keyframes;
    TimeObject::slide_times = &show->slide_times;
    Shader::CompileAll();
    polyscope::state::userCallback = hook;
    if (name != "snippets") ImGui::GetStyle().FontScaleMain = name == "tuner" ? 2.f : 1.25f;
    owned = true;
    win_pos = ImVec2(40, 40);
    win_size = ImVec2(1000, 1000);
    if (out != "-") video = new output::VideoEncoder(out, fps);
    if (name == "deck") {
        win_pos = ImVec2(10, 40); // the documentation ends before the bunny
        win_size = ImVec2(845, 1000);
    }
    if (name == "snippets") {
        pane = true;
        win_pos = ImVec2(-277, 0);
        win_size = ImVec2(1240, 1200);
    }
#include "scenes.h"
    if (video && !video->finish()) return 1;
    std::cout << name << " " << seconds() << " s\n";
    owned = false;
    std::_Exit(0);
}
#endif
