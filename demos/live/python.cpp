// Records the clip of the Python page: types in the script of a running Python deck.
// This program holds the Python interpreter and slope's Python module, and takes the place of the window loop.
// Link it with the objects of slope's python/ folder, libpython and -Wl,--wrap=_ZN5slope9Slideshow3runEv, then:
//   OUT=python.mp4 PYTHONPATH=slope_dev/python:site-packages ./live_python copy_of/python/talk.py --resolution 1920x1080 --hidden_window --no_slide_numbers
#include <Python.h>
#define LIVE_PYTHON
#include "live.cpp"

extern "C" PyObject* PyInit__slope();

// Types as someone who knows the code: words come in bursts, and the hand stops before a line, a symbol or a number.
// The speed drifts slowly. "{wrong}" is a slip: typed, noticed, then erased.
void write(const std::string& text) {
    static float drift = 0;
    const auto spread = [](float s) { return std::lognormal_distribution<float>(0, s)(rng); };
    const auto isWord = [](char c) { return std::isalpha(c) || c == '_'; };
    const auto key = [](char c) {
        if (c == '\n') tap(ImGuiKey_Enter);
        else { ImGui::GetIO().AddInputCharacter(c); frame(); }
    };
    char before = '\n';
    int wrong = -1, in_word = 0;
    float late = 0;
    for (char c : text) {
        if (c == '{') { wrong = 0; continue; }
        if (c == '}') {
            hold(0.22f + 0.15f * chance()); // sees it
            for (; wrong > 0; wrong--) { tap(ImGuiKey_Backspace); frame(3 + int(3 * chance())); }
            wrong = -1;
            hold(0.1f);
            continue;
        }
        if (wrong >= 0) wrong++;
        drift = 0.93f * drift + 0.09f * std::normal_distribution<float>()(rng);
        in_word = isWord(c) ? in_word + 1 : 0;
        float s = 0.052f * spread(0.35f);
        if (c == before) s *= 0.8f;
        if (in_word == 1 && before != ' ') s += 0.05f * spread(0.4f);
        if (in_word == 1 && before == ' ') s += 0.07f * spread(0.6f);
        if (in_word > 3) s *= 0.8f;                                      // the end of a word goes by itself
        if (std::isdigit(c)) s += 0.09f * spread(0.4f);
        if (std::ispunct(c) && c != '_' && c != '.') s += 0.06f * spread(0.5f); // Shift, or a far key
        if (c == ' ' && before == ' ') s = 0.07f;                        // indentation
        else if (before == '\n' && c != '\n') s += 0.3f + 0.35f * chance(); // what comes next?
        else if (c == '\n') s += 0.1f + 0.1f * chance();
        else if (before == '=' || (before == ' ' && chance() < 0.12f)) s += 0.12f + 0.2f * chance();
        late += 0.62f * s * std::exp(drift) * fps - 1; // the key itself takes a frame
        const int n = std::max(0, int(late));
        late = std::max(-1.f, late - n);
        frame(n);
        key(c);
        before = c;
    }
}

extern "C" void __wrap__ZN5slope9Slideshow3runEv(Slideshow* s) {
    const std::string out = getenv("OUT");
    name_ = "python";
    show = s;
    show->display_slide_number = false;
    main_thread = gettid();
    clock_gettime(CLOCK_MONOTONIC, &fake);
    TimeObject::keyframes = &show->keyframes;
    TimeObject::slide_times = &show->slide_times;
    Shader::CompileAll();
    polyscope::state::userCallback = hook;
    ImGui::GetStyle().FontScaleMain = 1.25f;
    owned = true;
    pane = true; // the code alone
    win_pos = ImVec2(-277, 0);
    win_size = ImVec2(1240, 1200);
    video = new output::VideoEncoder(out, fps);

    editing("talk.py", 1.65f);
    hold(1);
    recording = true;
    hold(0.6);

    // the modes of the Laplacian, with the usual Python packages
    caretAfter("bunny.getFaces()\n");
    write("\nL, M = robust_laplacian.mesh_lap{al}lacian(V, F)\n_, modes = eigsh(L, 20, M, sigma=-1e-8)\nphi = mode{[}s[:, 4]\nq = bunny.pc.add_vertex_scalar_quan{ity}tity(\"mode\", phi)\nq.set_enabled(True)\n");
    save();
    hold(1.3);

    select("4]");
    write("9]");
    save();
    hold(1.3);

    caretAfter("set_enabled(True)\n");
    write("\ndef vibrate(t):\n");
    write("    a = 0.3 * np.sin(5 * t.from_{ne}begin)\nbunny.updateMesh(V * (1 + a * phi[:, None]))\n");
    for (int i = 0; i < 4; i++) tap(ImGuiKey_Backspace);
    write("bunny.updater = vibrate\n");
    save();
    hold(3.8);

    if (!video->finish()) std::_Exit(1);
    std::cout << seconds() << " s\n" << show->file_editor.buffer << std::endl;
    std::_Exit(0);
}

int main(int argc, char** argv) {
    PyImport_AppendInittab("slope._slope", PyInit__slope);
    return Py_BytesMain(argc, argv);
}
