/* ShadowMount+ Doctor: the on-screen app. Replaces the starter's main.cpp. */
#include "buttons.hpp"
#include "image.hpp"
#include "link.hpp"
#include "pad.hpp"
#include "paths.hpp"
#include "screen.hpp"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

using namespace starter;
using font::Face;
using screen::Color;

namespace
{
constexpr int port = 8095, per_page = 5;
struct Item { int kind; char path[160], what[200], fix[200]; };
Item items[per_page];
int shown, checked, problems, page, row;
int confirm; // 0 nothing, 1 fix the selected one, 2 fix all
const char *message = "";
image::Image logo;
bool online, started, rescan = true;
std::uint64_t next_ms;

void copy_field(char *out, std::size_t cap, const char *&s) noexcept
{
    const std::size_t n = strcspn(s, "\t\n");
    snprintf(out, cap, "%.*s", static_cast<int>(n), s);
    s += n;
    if (*s) ++s;
}

void fetch() noexcept
{
    static char body[4096];
    char path[16];
    snprintf(path, sizeof path, "/%c%d", rescan ? 'r' : 'p', page);
    online = link::http_get(port, path, body, sizeof body) == 200 &&
             sscanf(body, "smdoctor %d %d", &checked, &problems) == 2;
    if (!online)
    {
        if (!started)
            started = link::start_payload(STARTER_APP0 "/assets/service.elf") == 0;
        return;
    }
    rescan = false;
    shown = 0;
    const char *s = strchr(body, '\n');
    s = s ? s + 1 : "";
    while (*s && shown < per_page)
    {
        Item &it = items[shown++];
        it.kind = atoi(s);
        s += strcspn(s, "\t");
        if (*s) ++s;
        copy_field(it.path, sizeof it.path, s);
        copy_field(it.what, sizeof it.what, s);
        copy_field(it.fix, sizeof it.fix, s);
    }
}

int pages() noexcept
{
    const int listed = problems < 200 ? problems : 200;
    return listed ? (listed + per_page - 1) / per_page : 1;
}

// Asks the scanner to repair, then reloads the list.
void repair() noexcept
{
    static char body[4096];
    char path[16];
    if (confirm == 2)
        snprintf(path, sizeof path, "/a0");
    else
        snprintf(path, sizeof path, "/f%d", page * per_page + row);
    int c = 0, p = 0, fixed = 0;
    const bool ok = link::http_get(port, path, body, sizeof body) == 200 &&
                    sscanf(body, "smdoctor %d %d %d", &c, &p, &fixed) == 3 && fixed > 0;
    message = ok ? "Fixed. Scanned again." : "Couldn't fix that. Nothing was deleted.";
    page = row = confirm = 0;
    next_ms = 0;
}

bool update() noexcept
{
    const unsigned pressed = pad::poll();
    const std::uint64_t now = screen::now_ms();
    if (pressed && online)
    {
        if (confirm)
        {
            if (pressed & pad::cross) repair();
            else if (pressed & pad::circle) confirm = 0;
        }
        else
        {
            message = "";
            if (pressed & pad::square) { rescan = true; page = row = 0; next_ms = 0; }
            if (pressed & pad::down)
            {
                if (row + 1 < shown) ++row;
                else if (page + 1 < pages()) { ++page; row = 0; next_ms = 0; }
            }
            if (pressed & pad::up)
            {
                if (row > 0) --row;
                else if (page > 0) { --page; row = per_page - 1; next_ms = 0; }
            }
            if ((pressed & pad::cross) && row < shown)
            {
                if (items[row].kind) confirm = 1;
                else message = "This one has to be fixed by hand. See the line in blue.";
            }
            if ((pressed & pad::triangle) && problems) confirm = 2;
        }
    }
    if (pressed && now < next_ms)
        return true;
    if (now < next_ms)
        return false;
    fetch();
    // Once connected, only ask again after a button press.
    next_ms = online ? UINT64_MAX : screen::now_ms() + 1000;
    return true;
}

void centred(screen::Canvas &c, float cx, float y, const char *t, Face face, int px, Color col) noexcept
{
    c.text(cx - screen::Canvas::text_width(t, face, px) / 2, y, t, face, px, col);
}

void draw(screen::Canvas &c) noexcept
{
    char line[256];
    c.clear(Color::bg);

    // Header
    c.rect(0, 0, 1920, 180, Color::surface);
    c.rect(0, 180, 1920, 2, Color::line);
    if (logo.loaded())
        c.image(80, 36, 108, 108, logo);
    c.text(216, 94, "ShadowMount+ Doctor", Face::bold, 46, Color::text, 255, -0.02f);
    c.text(216, 134, "Health check for your homebrew and game folders", Face::regular, 22, Color::muted);

    if (!online)
    {
        centred(c, 960, 520, "Starting the scanner...", Face::semibold, 36, Color::text);
        centred(c, 960, 570, "If this stays, make sure your ELF loader is running on port 9021.",
                Face::regular, 22, Color::muted);
        return;
    }

    // Summary
    const Color state = problems ? Color::orange : Color::green;
    c.round_rect(1490, 46, 350, 90, 45, state, 36);
    c.round_frame(1490, 46, 350, 90, 45, 2, state, 140);
    snprintf(line, sizeof line, "%d", problems);
    centred(c, 1548, 108, line, Face::bold, 46, state);
    c.text(1606, 86, problems == 1 ? "problem found" : "problems found", Face::semibold, 22, Color::text);
    snprintf(line, sizeof line, "%d folders checked", checked);
    c.text(1606, 116, line, Face::regular, 19, Color::muted);

    if (!problems)
    {
        c.circle(960, 500, 110, Color::green, 36);
        c.ring(960, 500, 110, 6, Color::green);
        const float tick[] = {908, 500, 946, 538, 1018, 462};
        c.polyline(tick, 3, 14, Color::green);
        centred(c, 960, 690, checked ? "All healthy" : "No folders found", Face::bold, 44, Color::text);
    }
    for (int i = 0; i < shown; ++i)
    {
        const int y = 208 + i * 148;
        const bool on = i == row, can = items[i].kind != 0;
        c.round_rect(80, y, 1760, 132, 22, on ? Color::hover : Color::surface);
        c.round_frame(80, y, 1760, 132, 22, on ? 4 : 2, on ? Color::accent : Color::line);
        c.circle(146, y + 66, 32, Color::orange, 40);
        centred(c, 146, y + 78, "!", Face::bold, 34, Color::orange);
        c.clip(208, y, 1390, 132);
        c.text(208, y + 44, items[i].what, Face::semibold, 26, Color::text);
        c.text(208, y + 78, items[i].path, Face::mono_medium, 19, Color::faint);
        c.text(208, y + 112, items[i].fix, Face::regular, 20, Color::muted);
        c.unclip();
        const Color tag = can ? Color::green : Color::muted;
        c.round_rect(1630, y + 40, 170, 52, 26, tag, 34);
        if (can && on)
        {
            buttons::draw(c, buttons::cross, 1656, y + 48, 36);
            c.text(1708, y + 74, "Fix", Face::semibold, 22, tag);
        }
        else
            centred(c, 1715, y + 74, can ? "Auto-fix" : "Manual", Face::semibold, 21, tag);
    }

    // Footer
    c.rect(0, 978, 1920, 102, Color::surface);
    c.rect(0, 978, 1920, 2, Color::line);
    const buttons::Hint normal[] = {{buttons::cross, buttons::none, "fix selected"},
                                    {buttons::triangle, buttons::none, "fix all"},
                                    {buttons::square, buttons::none, "scan again"},
                                    {buttons::dpad, buttons::none, "move"}};
    buttons::hints(c, 80, 1029, normal);
    centred(c, 1180, 1037, message, Face::medium, 21, Color::accent);
    snprintf(line, sizeof line, "Page %d of %d", page + 1, pages());
    c.text(1710, 1037, line, Face::medium, 22, Color::muted);

    if (confirm)
    {
        c.rect(0, 0, 1920, 1080, Color::bg, 210);
        c.round_rect(510, 370, 900, 320, 24, Color::surface2);
        c.text(560, 450, confirm == 2 ? "Fix everything that can be fixed?" : "Fix this problem?",
               Face::bold, 34, Color::text);
        c.text(560, 510, "It may change permissions or move a folder up one level.",
               Face::regular, 24, Color::muted);
        c.text(560, 548, "Nothing is deleted or overwritten.", Face::regular, 24, Color::muted);
        const buttons::Hint ask[] = {{buttons::cross, buttons::none, "yes, fix"},
                                     {buttons::circle, buttons::none, "cancel"}};
        buttons::hints(c, 560, 630, ask);
    }
}
} // namespace

int main()
{
    if (!font::load(STARTER_APP0 "/assets/fonts/"))
        screen::notify("ShadowMount+ Doctor: fonts are missing");
    (void)pad::init();
    buttons::load();
    (void)image::load(STARTER_APP0 "/sce_sys/icon0.png", logo);
    screen::run(update, draw);
}
