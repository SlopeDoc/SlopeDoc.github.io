if (name == "deck") {
    editing("deck.yaml", 1.25f); // the formula fits on one line
    caret(show->file_editor.buffer.size() - 1);
    curve = 3;
    hold(1);
    recording = true;
    hold(0.4);
    newItem();
    type("- object: bunny");
    save();
    pause(0.9);
    newItem();
    type("- sun: morning");
    save();
    pause(0.9);

    // A new sun has a default direction, so aim it in the Tuner. One window is open at a time.
    auto& io = ImGui::GetIO();
    const auto press = [&](bool down) { frame(int(rnd(4, 11))); io.AddMouseButtonEvent(0, down); frame(int(rnd(4, 8))); };
    const auto closeEditor = [&] {
        say("Esc");
        tap(ImGuiKey_Escape); // leaves the text
        hold(0.35);
        say("E");
        tap(ImGuiKey_E);
        hold(0.4);
    };
    closeEditor();
    mouse = ImVec2(900, 800);
    io.MouseDrawCursor = true;
    ImGui::GetStyle().MouseCursorScale = 1.5f;
    ImGui::GetStyle().FontScaleMain = 2.f;
    say("A");
    tap(ImGuiKey_A);
    hold(0.5);
    const auto tip = [&](const vec& d) {
        const glm::vec3 v = glm::mat3(polyscope::view::getCameraViewMatrix()) * glm::normalize(glm::vec3(d[0], d[1], d[2]));
        return ImVec2(ball_center.x + v.x * ball_radius, ball_center.y - v.y * ball_radius);
    };
    glide(tip(vec(1, -1, 2)), 0.8);
    press(true);
    glide(tip(vec(-0.3, -1, 1)), 1.1);
    pause(0.15);
    glide(tip(vec(-1, -0.2, 0.9)), 1.0);
    press(false);
    const vec sun = std::dynamic_pointer_cast<Params::DirEntry>(Params::registry.at("morning"))->value;
    if ((sun - vec(-1, -0.2, 0.9).normalized()).norm() > 0.1) { std::cerr << "the mouse missed the sun\n"; std::exit(1); }
    hold(0.4);
    save();
    hold(0.6);
    say("A");
    tap(ImGuiKey_A);
    hold(0.3);
    io.MouseDrawCursor = false;
    mouse = ImVec2(-100, -100);
    ImGui::GetStyle().FontScaleMain = 1.25f;

    say("E");
    tap(ImGuiKey_E);
    frame(3);
    caret(show->file_editor.buffer.size() - 1);
    hold(0.4);
    newItem();
    type("- formula: \\|\\nabla \\phi\\| = 1\nat: eq");
    save();
    pause(0.6);

    // A new label is at the center. Ctrl+click takes it, the wheel scales it and a click drops it.
    closeEditor();
    mouse = ImVec2(1150, 760);
    io.MouseDrawCursor = true;
    const ImVec2 from(0.5f * 1920 + 12, 0.5f * 1080 + 4), to(0.805f * 1920 + 12, 0.92f * 1080 + 4);
    glide(from, 0.7);
    hold(0.15);
    say("Ctrl+click");
    io.AddKeyEvent(ImGuiKey_LeftCtrl, true);
    io.AddKeyEvent(ImGuiMod_Ctrl, true);
    press(true);
    press(false);
    io.AddKeyEvent(ImGuiMod_Ctrl, false);
    io.AddKeyEvent(ImGuiKey_LeftCtrl, false);
    frame(6);
    glide(to, 1.4);
    hold(0.25);
    for (int i = 0; i < 5; i++) { // 1.1^5 = 1.6
        io.AddMouseWheelEvent(0, 1);
        frame(int(rnd(5, 9)));
    }
    hold(0.35);
    press(true);
    press(false);
    glide(ImVec2(to.x - 330, to.y - 60), 0.6);
    save();
    hold(0.6);
    io.MouseDrawCursor = false;
    hold(1.6);
}
if (name == "snippets") {
    editing("snippets.lua", 2.5f);
    caretAfter("local z = 0");
    hold(1);
    recording = true;
    hold(0.4);
    tap(ImGuiKey_Backspace);
    type("0.2*math.cos(12*r - s)");
    save();
    hold(1.4);
    select("p:norm()");
    type("1.5*p.x*p.y");
    save();
    hold(2);
}
if (name == "editor") {
    show->file_editor.text_scale = 1.4f;
    win_pos = ImVec2(20, 40);
    win_size = ImVec2(860, 1000);
    hold(1);
    mouse = ImVec2(1200, 900);
    recording = true;
    hold(0.8);
    say("E");
    tap(ImGuiKey_E);
    hold(0.25);
    ImGui::GetIO().MouseDrawCursor = true;
    ImGuiWindow* list = window("/list_");
    glide(ImVec2(list->Pos.x + 110, list->Pos.y + 20 + 3.5f * ImGui::GetTextLineHeightWithSpacing()), 0.55);
    click();
    const ImGuiWindow* doc = window("Documentation##file-editor");
    glide(ImVec2(doc->Pos.x + 120, window("/texts_")->Pos.y - 18), 0.5);
    click();
    type("torus");
    ImGui::GetIO().MouseDrawCursor = false;
    mouse = ImVec2(-100, -100);
    hold(0.6);
    select("length(p) - 1.0");
    type("sdTorus(p, vec2(0.8, 0.3))");
    save();
    hold(2);
}
if (name == "tuner") {
    mouse = ImVec2(1100, 950);
    show->wm.Toggle(WindowType::Tuner);
    hold(0.5);
    show->wm.Toggle(WindowType::Tuner);
    hold(1);
    recording = true;
    hold(0.6);
    say("A");
    tap(ImGuiKey_A);
    hold(0.15);
    auto& io = ImGui::GetIO();
    io.MouseDrawCursor = true;
    ImGui::GetStyle().MouseCursorScale = 1.5f;
    const auto press = [&](bool down) { frame(int(rnd(4, 11))); io.AddMouseButtonEvent(0, down); frame(int(rnd(4, 8))); };
    const auto push = [&](float x, float y, double s) { glide(ImVec2(x, y), s); press(true); press(false); };
    // the 3D button, then the ball in the middle of the gizmo
    push(769, 333, 0.6);
    hold(0.15);
    const ImVec2 nose = pixel(vec(0, -0.7, 0.18));
    glide(nose, 0.6);
    press(true);
    glide(ImVec2(nose.x + 120, nose.y - 50), 0.6);
    pause(0.1);
    glide(ImVec2(nose.x + 190, nose.y + 60), 0.7);
    press(false);
    hold(0.2);
    // the list
    push(400, 285, 0.6);
    hold(0.15);
    push(200, 375, 0.4);
    hold(0.35);
    glide(ImVec2(230, 385), 0.4);
    press(true);
    glide(ImVec2(455, 392), 0.7);
    pause(0.1);
    glide(ImVec2(420, 388), 0.35);
    press(false);
    hold(0.2);
    // the color
    push(82, 237, 0.6);
    hold(0.15);
    const auto wheel = [](double a) { return ImVec2(312 + 200 * std::cos(a), 528 + 200 * std::sin(a)); };
    glide(wheel(0.3), 0.5);
    press(true);
    // around the wheel, a bit too far, then back
    const auto turn = [&](double from, double to, int n) {
        for (int i = 1; i <= n; i++) {
            const double x = i / double(n), s = x * x * (3 - 2 * x), a = from + (to - from) * (s + 0.035 * std::sin(4 * M_PI * x));
            const ImVec2 p = wheel(a);
            const double out = 0.09 * std::sin(2.3 * a + 1) - 0.09 * std::sin(2.3 * 0.3 + 1);
            mouse = ImVec2(p.x + out * (p.x - 312), p.y + out * (p.y - 528));
            frame();
        }
    };
    turn(0.3, -2.85, 75);
    pause(0.12);
    turn(-2.85, -2.6, 22);
    press(false);
    hold(0.15);
    push(980, 960, 0.5);
    hold(0.15);
    save();
    hold(1);
}
