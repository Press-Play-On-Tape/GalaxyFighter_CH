// The host stand-ins' bodies: CHGfx's drawing (with its clip) into a 128 x 128
// 4 bpp framebuffer, CHGame's 3 x 5 font, and CHSd reading sdcard/GALAXY.DAT.
#include <stdio.h>
#include <stdlib.h>
#include "CHGame.h"
#include "Fat.h"
#include "SdSpi.h"

HostChGame chgame;
uint8_t gfx_fb[GFX_FB_STRIDE * GFX_H];
int audio::sfxCount = 0, audio::melodies = 0; bool audio::music_ = false;
int save::stores = 0; uint8_t save::data[save::MAX_DATA]; bool save::have = false;
const uint16_t *pal::current = nullptr;
uint32_t micros() { static uint32_t t = 12345; return t += 25013; }
uint32_t millis() { return micros() / 1000; }


// --- the framebuffer ---------------------------------------------------------------

static int cx0 = 0, cy0 = 0, cx1 = GFX_W, cy1 = GFX_H;
void gfx_setClip(int x, int y, int w, int h) { cx0 = x; cy0 = y; cx1 = x + w; cy1 = y + h; }
void gfx_resetClip() { gfx_setClip(0, 0, GFX_W, GFX_H); }

void gfx_pixel(int x, int y, uint8_t c) {
    if (c > 15) { fprintf(stderr, "bad colour %d\n", c); abort(); }
    if (c == 15) { fprintf(stderr, "drew the clear colour (15) at %d, %d\n", x, y); abort(); }
    if (x < cx0 || y < cy0 || x >= cx1 || y >= cy1) return;
    uint8_t &b = gfx_fb[y * GFX_FB_STRIDE + x / 2];
    b = (x & 1) ? (b & 0x0F) | (c << 4) : (b & 0xF0) | c;
}
// The panel: what was last sent to it (all of it, or rows of it).
static uint8_t panel[GFX_FB_STRIDE * GFX_H];
long rowsSent = 0;
void gfx_flushAsync() { memcpy(panel, gfx_fb, sizeof panel); rowsSent += GFX_H; }
void gfx_flushRectAsync(int x, int y, int w, int h) {
    if (x != 0 || w != GFX_W || y < 0 || h <= 0 || y + h > GFX_H) { printf("flushRect %d %d %d %d: only whole rows here\n", x, y, w, h); abort(); }
    memcpy(panel + y * GFX_FB_STRIDE, gfx_fb + y * GFX_FB_STRIDE, h * GFX_FB_STRIDE); rowsSent += h;
}
uint8_t hostPixel(int x, int y) { uint8_t b = panel[y * GFX_FB_STRIDE + x / 2]; return (x & 1) ? b >> 4 : b & 15; }
void remapRect(int x, int y, int w, int h, const uint8_t *remap) {
    for (int j = y; j < y + h; j++) for (int i = x; i < x + w; i++)
        if (i >= 0 && j >= 0 && i < GFX_W && j < GFX_H) gfx_pixel(i, j, remap[hostPixel(i, j)]);
}
void gfx_clear(uint8_t c) { memset(gfx_fb, c | (c << 4), sizeof gfx_fb); }
void gfx_hline(int x, int y, int w, uint8_t c) { for (int i = 0; i < w; i++) gfx_pixel(x + i, y, c); }
void gfx_vline(int x, int y, int h, uint8_t c) { for (int i = 0; i < h; i++) gfx_pixel(x, y + i, c); }
void gfx_fillRect(int x, int y, int w, int h, uint8_t c) { for (int j = 0; j < h; j++) gfx_hline(x, y + j, w, c); }

long spritesDrawn = 0;
void sprite4(const uint8_t *spr, int x, int y, const uint8_t *remap, int scale, uint8_t flip) {
    if (scale != 256) { fprintf(stderr, "a sprite drawn at scale %d\n", scale); abort(); }
    int w = spr[0], h = spr[1]; const uint8_t *p = spr + 2;
    if (w == 0 || h == 0) { fprintf(stderr, "a sprite of %d x %d\n", w, h); abort(); }
    spritesDrawn++;
    for (int r = 0; r < h; r++) {
        int runs = *p++, col = 0;
        for (int k = 0; k < runs; k++) {
            uint8_t b = *p++; int len = (b >> 4) + 1, c = b & 15;
            if (c != 15) for (int i = 0; i < len; i++) {
                int xx = (flip & SPR_FLIP_H) ? x + w - 1 - (col + i) : x + col + i;
                gfx_pixel(xx, y + r, remap ? remap[c] : c);
            }
            col += len;
        }
        if (col > w) { fprintf(stderr, "sprite row %d is %d wide, not %d\n", r, col, w); abort(); }
    }
}

static uint32_t scratch[256];
uint8_t *gfx_chunkScratch() { return (uint8_t *)scratch; }


// --- CHGame's 3 x 5 font (run.sh copies it from Draw.cpp) ---------------------------

#include "font35.inc"
const uint8_t *glyph35(char ch) { return ch >= FONT35_FIRST && ch <= FONT35_LAST ? FONT35[ch - FONT35_FIRST] : nullptr; }
int text35(int x, int y, const char *s, uint8_t c) {
    int x0 = x;
    for (; *s; s++) {
        char ch = *s;
        if (ch == '\n') { x = x0; y += 7; continue; }
        if (ch == '~') { x += 2; continue; }
        if (ch != ' ' && !glyph35(ch)) { fprintf(stderr, "the font has no '%c'\n", ch); abort(); }
        if (const uint8_t *g = glyph35(ch))
            for (int i = 0; i < 3; i++) for (int r = 0; r < 8; r++) if (g[i] >> r & 1) gfx_pixel(x + i, y + r, c);
        x += 4;
    }
    return x - x0;
}
int text35Width(const char *s) {
    int w = 0, best = 0;
    for (; *s; s++) {
        if (*s == '\n') { if (w > best) best = w; w = 0; }
        else w += (*s == '~') ? 2 : 4;
    }
    if (w > best) best = w;
    return best ? best - 1 : 0;
}


// --- the card: sdcard/<8.3 name>, read a block at a time ----------------------------

static FILE *card = nullptr;
long sdReads = 0;
bool sd::init() { return true; }
int8_t fat::mount(uint8_t *) { return OK; }
const char *hostCardRoot = "../../sdcard";
static char hostFolder[9];
static int8_t openOn(const char *sub, const char *name, fat::File &f) {
    char path[160], base[9] = {}, ext[4] = {};
    memcpy(base, name, 8); memcpy(ext, name + 8, 3);
    for (int i = 7; i >= 0 && base[i] == ' '; i--) base[i] = 0;
    snprintf(path, sizeof path, "%s/%s%s%s.%s", hostCardRoot, sub, *sub ? "/" : "", base, ext);
    if (card) fclose(card);
    card = fopen(path, "rb");
    if (!card) return fat::E_NOTFOUND;
    fseek(card, 0, SEEK_END); f.size = ftell(card); f.cluster = 2;
    return fat::OK;
}
int8_t fat::find(const char *name, File &f, uint8_t *) { return openOn("", name, f); }
int8_t fat::folder(const char *name, File &dir, uint8_t *) {
    memcpy(hostFolder, name, 8); for (int i = 7; i >= 0 && hostFolder[i] == ' '; i--) hostFolder[i] = 0;
    char path[160]; snprintf(path, sizeof path, "%s/%s", hostCardRoot, hostFolder);
    FILE *d = fopen(path, "r"); if (!d) return E_NOTFOUND; fclose(d);
    dir.cluster = 3; dir.size = 0; return OK;
}
int8_t fat::match(const File &dir, const char *pattern, uint8_t, File &f, char *, uint8_t *) { return openOn(dir.cluster == 3 ? hostFolder : "", pattern, f); }
int8_t fat::runs(const File &f, Run *out, uint8_t, uint8_t *) { out[0] = { 0, (f.size + 511) / 512 }; return 1; }
bool fat::read(const Run *run, uint32_t, uint32_t k, uint8_t *dst) {
    if (!card || k >= run[0].blocks) return false;
    memset(dst, 0, 512);
    fseek(card, k * 512, SEEK_SET); fread(dst, 1, 512, card);
    sdReads++;
    return true;
}
