inline void draw_header(Canvas& c, const Dash& d, int x, int y, int w, int h) {
    c.panel(x, y, w, h, 18, PANEL);
    int text_x = x + 24;
    int text_y = y + 20;

    int title_width = c.text(text_x, text_y, "NickLabs AI", 38, WHITE, true);
    std::string model_text = d.model.empty() ? "No model loaded" : d.model;
    int model_x = text_x + title_width + 28;
    int model_end = model_x + c.text(model_x, text_y + 7, model_text, 28, d.model.empty() ? AMBER : BLUE, false);

    // the temperatures, large, at the right end; white, amber from 78 °C, red from 85 °C
    int right = x + w - 28;
    auto heat = [&](const char* name, int v) {
        std::string s = v > 0 ? std::to_string(v) + " °C" : std::string("no reading");
        int size = v > 0 ? 34 : 24;
        right -= c.width(s, size, v > 0);
        c.text(right, text_y + (v > 0 ? 2 : 9), s, size, v <= 0 ? SOFT : v >= 85 ? RED : v >= 78 ? AMBER : WHITE, v > 0);
        right -= c.width(name, 24, false) + 10;
        c.text(right, text_y + 9, name, 24, SOFT, false);
        right -= 26;
    };
    heat("GPU", d.soc_c);
    heat("CPU", d.cpu_c);

    std::string info = d.address + "   " + d.build + "   on for " + duration(d.now);
    int size = 22;
    while (size > 15 && right - c.width(info, size, false) < model_end + 20) size--;
    c.text(right - c.width(info, size, false), text_y + 10 + (22 - size) / 2, info, size, SOFT, false);
}
