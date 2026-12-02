/* Screen mock-ups on the computer: the real controls.c + ui.c + firmware.c render states into a PNG sheet.
 * Run by ./test.sh (writes build/screens.png). Needs zlib.
 *   ui_mock out.png [n ...]   only screens n (0-based, in the order below); the README's docs/screens.png is
 *                             build/ui_mock docs/screens.png 5 12 13 15 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <zlib.h>
#include "gp5_firmware.h"
#include "../controls.h"

#define W 160
#define H 80
#define K 3
#define PAD 12
#define COLS 2
#define MAXSHOTS 22

static uint16_t fb[W * H];
static uint8_t shots[MAXSHOTS][W * H * 3];
static int nshots;

void gp5_blit(unsigned x, unsigned y, unsigned w, unsigned h, const uint16_t *px)
{
    for (unsigned j = 0; j < h; j++) for (unsigned i = 0; i < w; i++) fb[(y + j) * W + x + i] = px[j * w + i];
}
void gp5_text(unsigned line, const char *s) { (void)line; (void)s; }
/* the platform's 1.0 calls (OpenGP5 gp5_firmware.h, gp5_params.h), in memory */
static unsigned mock_knob, mock_level, mock_led;
unsigned gp5_knob(void) { return mock_knob; }
void gp5_level_own(int own) { (void)own; }
void gp5_level_set(unsigned level) { mock_level = level; }
void gp5_led(uint32_t c) { mock_led = c; }
int gp5_tuner_show(void) { return 1; }
static int32_t mock_param[64];
int gp5_param_set(unsigned id, int32_t v) { int ch = mock_param[id] != v; mock_param[id] = v; return ch; }
int32_t gp5_param(unsigned id) { return mock_param[id]; }
/* the sound engine (engine.c) runs on the pedal only; here the settings it would get are just counted */
static unsigned engine_sets;
void dc_engine_start(void) {}
void dc_engine_set(uint32_t id, uint32_t v) { (void)id; (void)v; engine_sets++; }

static void shot(unsigned knob)
{
    mock_knob = knob;
    for (int f = 1; fw_draw(f); f = 0) {}
    for (unsigned i = 0; i < W * H; i++) {
        unsigned v = fb[i], r = (v >> 11) << 3, g = ((v >> 5) & 63) << 2, b = (v & 31) << 3;
        shots[nshots][3 * i] = (uint8_t)(r | r >> 5); shots[nshots][3 * i + 1] = (uint8_t)(g | g >> 6);
        shots[nshots][3 * i + 2] = (uint8_t)(b | b >> 5);
    }
    nshots++;
}

static void put32(FILE *f, uint32_t v) { uint8_t b[4] = { v >> 24, v >> 16, v >> 8, v }; fwrite(b, 1, 4, f); }
static void chunk(FILE *f, const char *t, const uint8_t *d, uint32_t n)
{
    put32(f, n); fwrite(t, 1, 4, f); if (n) fwrite(d, 1, n, f);
    uint32_t c = crc32(0, (const uint8_t *)t, 4); c = crc32(c, d, n); put32(f, c);
}

static void fw_knob(unsigned v) { mock_knob = v; fw_tick(); }      /* (0.6's name: the knob, then the 10 ms tick) */
static void knob_to(unsigned v) { fw_knob(v); fw_knob(v); }
static void turn_to(unsigned item) { while (dc_ui_sel() != item) fw_para_turn(1); }
static void ticks(unsigned n, unsigned knob) { while (n--) fw_knob(knob); }

/* the platform's store, in memory */
static uint8_t store[GP5_STORE_MAX]; static unsigned store_len;
unsigned gp5_store_load(uint32_t id, void *dst, unsigned max)
{ (void)id; memcpy(dst, store, store_len < max ? store_len : max); return store_len; }
int gp5_store_save(uint32_t id, const void *src, unsigned len) { (void)id; memcpy(store, src, len); store_len = len; return 0; }

int main(int argc, char **argv)
{
    fw_init();
    knob_to(200); shot(200);                            /* start: PRESET, slot 1 empty */
    fw_para_down(); ticks(5, 200); fw_para_up(); ticks(5, 200); shot(200);   /* click: SAVED P1 */
    turn_to(1); knob_to(200); fw_knob(150); shot(150);  /* MIX follows the knob (gold) */
    turn_to(0); ticks(200, 150); shot(150);             /* PRESET again: P1* (changed since saved) */
    knob_to(150); fw_knob(60); ticks(5, 60); fw_para_down(); ticks(5, 60); fw_para_up(); ticks(160, 60);  /* slot 2 */
    fw_knob(10); ticks(5, 10); shot(10);                /* knob highlights slot 1: LOAD P1 (a click loads it) */
    turn_to(4); knob_to(150); fw_knob(210); shot(210);  /* TIME */
    turn_to(15); ticks(300, 210); shot(210);            /* RATE, pulse fading */
    turn_to(19); knob_to(90); fw_knob(230); shot(230);  /* DISSOLVE reverse */
    fw_foot_down(); ticks(5, 230); fw_foot_up(); ticks(5, 230); turn_to(23); shot(230);   /* loop caught, SPEED */
    turn_to(21); knob_to(60); fw_knob(240); turn_to(23); knob_to(240); fw_knob(100); shot(100);  /* STRETCH, DRIFT */
    fw_para_down(); ticks(160, 100); shot(100);         /* holding PARA: OFF IN, countdown */
    ticks(150, 100); fw_para_up(); ticks(5, 100); turn_to(2); shot(100);   /* off (loop still caught); CLOCK */
    fw_para_down(); ticks(320, 100); fw_para_up(); ticks(5, 100);           /* on again */
    turn_to(12); knob_to(100); fw_knob(200); shot(200); /* SCALE: 5TH+OCT */
    fw_foot_down(); ticks(60, 200); turn_to(25); shot(200);  /* holding the foot while the loop plays: DUB; FADE */
    fw_foot_up(); ticks(5, 200); fw_foot_down(); ticks(5, 200); fw_foot_up(); ticks(5, 200);   /* let go */
    fw_foot_down(); ticks(60, 200); turn_to(11); shot(200);  /* holding the foot while listening: FREEZE; PITCH */
    fw_foot_up(); ticks(5, 200);
    turn_to(27); knob_to(120); fw_knob(255); shot(255); /* REVERB DECAY at the top: HOLD */
    turn_to(32); knob_to(255); fw_knob(160); shot(160); /* REVERB SHIMMER */
    turn_to(6); shot(160);                              /* TUNER: click to open */
    {   /* preset names (version 4): a short one, and a 12-character one in the smaller font */
        extern void dc_ui_reload(void);
        unsigned nm = 4u + 8u * (34u + 1u);                 /* params.h DC_NPARAM + VOLUME, 8 slots */
        for (unsigned k = 0; k < 8; k++) { memset(store + nm + 12u * k, 0, 12); memcpy(store + nm + 12u * k, "Glass Pad", 9); }
        turn_to(0); knob_to(10); fw_knob(10); dc_ui_reload(); shot(10);
        for (unsigned k = 0; k < 8; k++) memcpy(store + nm + 12u * k, "Velvet Dusk2", 12);
        dc_ui_reload(); shot(10);               /* a long name: still at its start for 1.5 s */
        ticks(150 + 60, 10); shot(10);          /* sliding */
        ticks(400, 10); shot(10);               /* at its end */
    }

    int pickn = 0, pick[MAXSHOTS];
    for (int a = 2; a < argc && pickn < MAXSHOTS; a++) { int v = atoi(argv[a]); if (v >= 0 && v < nshots) pick[pickn++] = v; }
    if (!pickn) for (int n = 0; n < nshots; n++) pick[pickn++] = n;
    nshots = pickn;
    int rows = (nshots + COLS - 1) / COLS, sw = COLS * (W * K + PAD) + PAD, sh = rows * (H * K + PAD) + PAD;
    static uint8_t img[(COLS * (W * K + PAD) + PAD) * 3 * ((MAXSHOTS / COLS) * (H * K + PAD) + PAD)];
    static uint8_t raw[sizeof img + 4096];
    for (int i = 0; i < sw * sh; i++) { img[3 * i] = 34; img[3 * i + 1] = 30; img[3 * i + 2] = 42; }
    for (int n = 0; n < nshots; n++) {
        int ox = PAD + (n % COLS) * (W * K + PAD), oy = PAD + (n / COLS) * (H * K + PAD);
        for (int y = 0; y < H * K; y++) for (int x = 0; x < W * K; x++)
            memcpy(img + 3 * ((oy + y) * sw + ox + x), shots[pick[n]] + 3 * ((y / K) * W + x / K), 3);
    }
    uLong rn = 0;
    for (int y = 0; y < sh; y++) { raw[rn++] = 0; memcpy(raw + rn, img + 3 * y * sw, 3 * sw); rn += 3 * sw; }
    static uint8_t z[sizeof raw + 65536]; uLongf zn = sizeof z;
    compress2(z, &zn, raw, rn, 9);
    FILE *f = fopen(argc > 1 ? argv[1] : "dc_mock.png", "wb");
    fwrite("\x89PNG\r\n\x1a\n", 1, 8, f);
    uint8_t ih[13] = { 0 };
    ih[0] = sw >> 24; ih[1] = sw >> 16; ih[2] = sw >> 8; ih[3] = sw; ih[4] = sh >> 24; ih[5] = sh >> 16; ih[6] = sh >> 8; ih[7] = sh;
    ih[8] = 8; ih[9] = 2;
    chunk(f, "IHDR", ih, 13); chunk(f, "IDAT", z, zn); chunk(f, "IEND", NULL, 0);
    fclose(f);
    printf("%d screens\n", nshots);
    return 0;
}
