#include "td/app/Widgets.hpp"

namespace td::ui {

static bool hover(const Context& c, Rectangle r) {
    return CheckCollisionPointRec(c.mouse, r);
}

bool textInput(const Context& c, Rectangle r, const std::string& lbl,
               std::string& value, int maxLen) {
    const Theme& t = *c.theme;
    DrawRectangleRec(r, t.panel);
    DrawRectangleLinesEx(r, 2.f, t.accent);
    label(c, r.x + 12, r.y + r.height / 2 - t.fs(18) / 2.f, lbl, 18, t.text);

    bool changed = false;
    int ch = GetCharPressed();
    while (ch > 0) {
        if (ch >= 32 && ch <= 125 && (int)value.size() < maxLen) {
            value += static_cast<char>(ch);
            changed = true;
        }
        ch = GetCharPressed();
    }
    if (IsKeyPressed(KEY_BACKSPACE) && !value.empty()) { value.pop_back(); changed = true; }

    // Value box on the right with a blinking caret
    float bw = 220;
    Rectangle box{r.x + r.width - bw - 12, r.y + 6, bw, r.height - 12};
    DrawRectangleRec(box, Color{12, 14, 20, 255});
    DrawRectangleLinesEx(box, 1.f, t.panelEdge);
    int fs = t.fs(18);
    DrawText(value.c_str(), (int)(box.x + 8), (int)(box.y + box.height / 2 - fs / 2.f), fs, t.gold);
    if (((int)(GetTime() * 2)) % 2 == 0) {
        int cw = MeasureText(value.c_str(), fs);
        DrawRectangle((int)(box.x + 10 + cw), (int)(box.y + 6), 2, (int)(box.height - 12), t.text);
    }
    return changed;
}

void label(const Context& c, float x, float y, const std::string& text,
           int size, Color col) {
    DrawText(text.c_str(), (int)x, (int)y, c.theme->fs(size), col);
}

void labelCentered(const Context& c, float cx, float y, const std::string& text,
                   int size, Color col) {
    int fs = c.theme->fs(size);
    int w  = MeasureText(text.c_str(), fs);
    DrawText(text.c_str(), (int)(cx - w / 2.f), (int)y, fs, col);
}

bool button(const Context& c, Rectangle r, const std::string& lbl, bool enabled) {
    const Theme& t = *c.theme;
    bool h = enabled && hover(c, r);
    Color bg   = !enabled ? Color{40, 42, 52, 200}
               : h        ? t.accent
                          : t.panel;
    Color edge = h ? WHITE : t.panelEdge;
    DrawRectangleRec(r, bg);
    DrawRectangleLinesEx(r, h ? 2.f : 1.f, edge);
    int fs = t.fs(20);
    int tw = MeasureText(lbl.c_str(), fs);
    Color tc = !enabled ? t.textDim : (h ? Color{15, 18, 24, 255} : t.text);
    DrawText(lbl.c_str(), (int)(r.x + r.width / 2 - tw / 2.f),
             (int)(r.y + r.height / 2 - fs / 2.f), fs, tc);
    return enabled && h && c.clicked;
}

bool toggle(const Context& c, Rectangle r, const std::string& lbl, bool& value) {
    const Theme& t = *c.theme;
    bool h = hover(c, r);
    DrawRectangleRec(r, t.panel);
    DrawRectangleLinesEx(r, h ? 2.f : 1.f, h ? WHITE : t.panelEdge);
    label(c, r.x + 12, r.y + r.height / 2 - t.fs(18) / 2.f, lbl, 18, t.text);

    // Switch on the right
    float sw = 52, sh = 26;
    Rectangle sw_r{r.x + r.width - sw - 12, r.y + r.height / 2 - sh / 2, sw, sh};
    DrawRectangleRounded(sw_r, 0.5f, 8, value ? t.good : Color{70, 74, 90, 255});
    float knob = value ? sw_r.x + sw - sh / 2 : sw_r.x + sh / 2;
    DrawCircle((int)knob, (int)(sw_r.y + sh / 2), sh / 2 - 3, WHITE);
    label(c, sw_r.x - 42, r.y + r.height / 2 - t.fs(14) / 2.f,
          value ? "ON" : "OFF", 14, value ? t.good : t.textDim);

    if (h && c.clicked) { value = !value; return true; }
    return false;
}

bool slider(const Context& c, Rectangle r, const std::string& lbl,
            float& value, float lo, float hi) {
    const Theme& t = *c.theme;
    label(c, r.x + 12, r.y + 6, lbl, 18, t.text);

    float trackY = r.y + r.height - 14;
    Rectangle track{r.x + 12, trackY, r.width - 24, 6};
    DrawRectangleRec(track, Color{60, 64, 82, 255});

    float frac = (value - lo) / (hi - lo);
    if (frac < 0) frac = 0; if (frac > 1) frac = 1;
    float knobX = track.x + frac * track.width;
    DrawRectangleRec({track.x, track.y, frac * track.width, track.height}, t.accent);
    DrawCircle((int)knobX, (int)(track.y + 3), 9, WHITE);

    char buf[16];
    snprintf(buf, sizeof(buf), "%d%%", (int)(frac * 100));
    int fs = t.fs(16);
    DrawText(buf, (int)(r.x + r.width - 12 - MeasureText(buf, fs)), (int)(r.y + 6), fs, t.textDim);

    Rectangle hot{track.x - 6, track.y - 10, track.width + 12, 26};
    if (c.down && hover(c, hot)) {
        float nf = (c.mouse.x - track.x) / track.width;
        if (nf < 0) nf = 0; if (nf > 1) nf = 1;
        float nv = lo + nf * (hi - lo);
        if (nv != value) { value = nv; return true; }
    }
    return false;
}

bool selector(const Context& c, Rectangle r, const std::string& lbl,
              int& index, const std::vector<std::string>& options) {
    const Theme& t = *c.theme;
    if (options.empty()) return false;
    DrawRectangleRec(r, t.panel);
    DrawRectangleLinesEx(r, 1.f, t.panelEdge);
    label(c, r.x + 12, r.y + r.height / 2 - t.fs(18) / 2.f, lbl, 18, t.text);

    Rectangle lt{r.x + r.width - 200, r.y + 4, 32, r.height - 8};
    Rectangle rt{r.x + r.width - 40,  r.y + 4, 32, r.height - 8};
    bool lh = hover(c, lt), rh = hover(c, rt);
    DrawRectangleRec(lt, lh ? t.accent : Color{60, 64, 82, 255});
    DrawRectangleRec(rt, rh ? t.accent : Color{60, 64, 82, 255});
    labelCentered(c, lt.x + 16, lt.y + lt.height / 2 - t.fs(18) / 2.f, "<", 18, t.text);
    labelCentered(c, rt.x + 16, rt.y + rt.height / 2 - t.fs(18) / 2.f, ">", 18, t.text);

    if (index < 0) index = 0;
    if (index >= (int)options.size()) index = (int)options.size() - 1;
    labelCentered(c, r.x + r.width - 120, r.y + r.height / 2 - t.fs(18) / 2.f,
                  options[index], 18, t.gold);

    int n = (int)options.size();
    if (lh && c.clicked) { index = (index - 1 + n) % n; return true; }
    if (rh && c.clicked) { index = (index + 1) % n; return true; }
    return false;
}

} // namespace td::ui
