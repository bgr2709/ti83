/*
 * Pont CEmu -> JavaScript pour la webapp TI-83 Premium CE (v2.0)
 *
 * Ce fichier REMPLACE os/os-emscripten.c (qui définit son propre main() et
 * entrerait en conflit). Il fournit donc aussi les callbacks "gui_*" et
 * fopen_utf8() exigés par le coeur de CEmu.
 *
 * La boucle d'émulation est pilotée par le JavaScript (emsc_run), pas par
 * emscripten_set_main_loop : cela permet de rattraper correctement le temps
 * réel (écrans 60/120/144 Hz, onglet en arrière-plan...).
 */
#include <emscripten.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

#include "os/os.h"
#include "asic.h"
#include "emu.h"
#include "lcd.h"
#include "panel.h"
#include "keypad.h"
#include "cpu.h"
#include "control.h"
#include "backlight.h"

/* ---------------------------------------------------------------- journal */
#define LOG_SIZE 4096
static char log_buf[LOG_SIZE];
static unsigned log_len = 0;

static void log_append(const char *s, size_t n) {
    if (n >= LOG_SIZE) { s += n - (LOG_SIZE - 1); n = LOG_SIZE - 1; }
    if (log_len + n >= LOG_SIZE) {
        size_t drop = log_len + n - (LOG_SIZE - 1);
        memmove(log_buf, log_buf + drop, log_len - drop);
        log_len -= (unsigned)drop;
    }
    memcpy(log_buf + log_len, s, n);
    log_len += (unsigned)n;
    log_buf[log_len] = '\0';
}

static void log_vprintf(const char *fmt, va_list ap) {
    char tmp[512];
    int n = vsnprintf(tmp, sizeof tmp, fmt, ap);
    if (n < 0) return;
    if ((size_t)n >= sizeof tmp) n = (int)sizeof tmp - 1;
    log_append(tmp, (size_t)n);
}

/* ------------------------------------------- callbacks exigés par le coeur */
void gui_console_clear(void) { log_len = 0; log_buf[0] = '\0'; }

void gui_console_printf(const char *fmt, ...) {
    va_list ap; va_start(ap, fmt); log_vprintf(fmt, ap); va_end(ap);
}

void gui_console_err_printf(const char *fmt, ...) {
    va_list ap; va_start(ap, fmt); log_vprintf(fmt, ap); va_end(ap);
}

asic_rev_t gui_handle_reset(const boot_ver_t *boot_ver, asic_rev_t loaded_rev,
                            asic_rev_t default_rev, emu_device_t device, bool *python) {
    (void)boot_ver; (void)loaded_rev; (void)device; (void)python;
    return default_rev;
}

FILE *fopen_utf8(const char *filename, const char *mode) {
    return fopen(filename, mode);
}

#ifdef DEBUG_SUPPORT
void gui_debug_open(int reason, uint32_t data) { (void)reason; (void)data; }
void gui_debug_close(void) {}
#endif

/* ------------------------------------------------------------- API JS */
static bool emu_running = false;
static uint32_t rgba_buf[LCD_WIDTH * LCD_HEIGHT];

/* Charge /CE.rom (écrit dans MEMFS par le JS). Retourne emu_state_t (0 = OK). */
EMSCRIPTEN_KEEPALIVE
int emsc_load_rom(void) {
    emu_running = false;
    log_len = 0; log_buf[0] = '\0';
    int res = emu_load(EMU_DATA_ROM, "/CE.rom");
    if (res == EMU_STATE_VALID) {
        /* Comme gui/sdl : à faire APRÈS emu_load */
        emu_set_lcd_dma(1);
        emu_set_lcd_gamma(1);
        emu_running = true;
    }
    return res;
}

/* Sauvegarde/restauration d'une image complète CEmu (RAM, registres, ASIC, flash...). */
EMSCRIPTEN_KEEPALIVE
int emsc_save_state(void) {
    if (!emu_running) return 0;
    return emu_save(EMU_DATA_IMAGE, "/state.img") ? 1 : 0;
}

EMSCRIPTEN_KEEPALIVE
int emsc_load_state(void) {
    emu_running = false;
    int res = emu_load(EMU_DATA_IMAGE, "/state.img");
    if (res == EMU_STATE_VALID) {
        emu_set_lcd_dma(1);
        emu_set_lcd_gamma(1);
        emu_running = true;
    }
    return res;
}

/* Exécute n "frames" de 1/60 s d'émulation (CLOCK_RUN = 60 Hz par défaut). */
EMSCRIPTEN_KEEPALIVE
void emsc_run(int frames) {
    if (!emu_running) return;
    while (frames-- > 0) emu_run(1u);
}

EMSCRIPTEN_KEEPALIVE
void emsc_key(int row, int col, int press) {
    if (!emu_running) return;
    emu_keypad_event((unsigned)row, (unsigned)col, press != 0);
}

/*
 * panel.display est en 0xFFRRGGBB (PANEL_DISP_RED=16, GREEN=8, BLUE=0), donc
 * en mémoire little-endian : octets B,G,R,A. Un canvas/ImageData veut R,G,B,A,
 * il faut donc permuter R et B. (L'ancienne version recopiait tel quel.)
 * La disposition [240][320] de panel.display est déjà celle d'une image
 * 320x240 : pas de rotation à faire.
 */
EMSCRIPTEN_KEEPALIVE
uint32_t *emsc_get_frame(void) {
    if (!emu_running) return NULL;
    const uint32_t *src = &panel.display[0][0];
    for (int i = 0; i < LCD_WIDTH * LCD_HEIGHT; i++) {
        uint32_t p = src[i];
        rgba_buf[i] = 0xFF000000u | ((p & 0xFFu) << 16) | (p & 0xFF00u) | ((p >> 16) & 0xFFu);
    }
    return rgba_buf;
}

EMSCRIPTEN_KEEPALIVE uint32_t emsc_debug_state(void) { return (uint32_t)cpu.registers.PC; }

/* Diagnostic : valeurs d'état internes lisibles depuis le JS. */
EMSCRIPTEN_KEEPALIVE
int32_t emsc_info(int idx) {
    switch (idx) {
        case 0: return emu_running;
        case 1: return (int32_t)cpu.registers.PC;
        case 2: return control.off;
        case 3: return (int32_t)lcd.control;
        case 4: return panel.mode;
        case 5: return control.ports[5];
        case 6: return (int32_t)(backlight.factor * 1000.0f);
        default: return -1;
    }
}

EMSCRIPTEN_KEEPALIVE const char *emsc_log_ptr(void) { return log_buf; }
EMSCRIPTEN_KEEPALIVE int emsc_log_len(void) { return (int)log_len; }

int main(void) { return 0; }
