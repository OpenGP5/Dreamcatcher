#ifndef DREAMCATCHER_CONTROLS_H
#define DREAMCATCHER_CONTROLS_H
#include <stdint.h>

/* Dreamcatcher's controls. No hardware in here: the platform feeds knob and switch events in and sends what
 * dc_take() hands out to the DSP. Also built on the computer (test/presets_test.c, test/ui_mock.c).
 *
 *   turn PARA     choose a setting (grouped: MAIN, WET, GRAIN, MOD, COLOR, LOOP)
 *   volume knob   changes the chosen setting once it is turned a little; until then the setting keeps its value
 *   foot switch   tap: catch a micro-loop / let it go. Hold while a loop plays: overdub; hold while
 *                 listening: freeze the wet channel (both until release)
 *   click PARA    save the sound into the active preset; on PRESET (MAIN) with another slot highlighted by the
 *                 volume knob: load that slot (an empty one: save the sound there); on TUNER (MAIN): the tuner
 *   hold PARA 3 s effect on / off (the looper is left as it is)
 * Presets (8 slots, each all settings + VOLUME) and the last-loaded slot are kept with dc_persist_load / _save,
 * which the firmware provides (the platform's flash store on the pedal, memory in tests).
 */
#define DC_SLOTS 8

enum { SEC_MAIN, SEC_WET, SEC_GRAIN, SEC_MOD, SEC_COLOR, SEC_LOOP, SEC_VERB, SEC_N };

void dc_ui_init(void);
void dc_ui_turn(int detents);
void dc_ui_foot_down(void);
void dc_ui_foot_up(void);
void dc_ui_para_down(void);
void dc_ui_para_up(void);
void dc_ui_tick(void);                          /* every 10 ms: debouncing, taps and holds of both switches */
void dc_ui_reload(void);                        /* the computer rewrote the presets: load them, keep the sound if it's the same */
void dc_ui_restore(void);                       /* after dc_ui_init: load the presets, start on the last slot */
extern unsigned dc_persist_load(void *dst, unsigned max);
extern int dc_persist_save(const void *src, unsigned len);
void dc_ui_knob(unsigned knob);                 /* 0..255, every 10 ms */
void dc_ui_resend_all(void);
int dc_ui_take(uint32_t *id, uint32_t *value);
int dc_ui_param_get(uint32_t id, uint32_t *value);   /* live access from the computer (params.h, DC_P_*): 1 = known */
int dc_ui_param_set(uint32_t id, uint32_t value);    /* 1 = taken */  /* next setting for the DSP; 0 = none */
unsigned dc_ui_level(void);                     /* output level 0..255 */

unsigned dc_ui_on(void);
unsigned dc_ui_caught(void);                    /* 0 listening, 1 loop, 2 overdub, 3 freeze */
unsigned dc_ui_live(void);
unsigned dc_ui_nobar(void);                     /* 1 = no bar under the value (TUNER) */                      /* the chosen setting follows the knob */
unsigned dc_ui_sel(void);
unsigned dc_ui_count(void);
unsigned dc_ui_section(unsigned item);          /* SEC_* of a setting */
const char *dc_ui_section_name(unsigned sec);
const char *dc_ui_name(void);                   /* chosen setting's name, up to 8 characters */
void dc_ui_value(char *v);                      /* its value as text, up to 7 characters + 0 */
unsigned dc_ui_frac(void);                      /* its position in its range, 0..255 */
unsigned dc_ui_rate_x100(void);                 /* LFO rate in 1/100 Hz (for the pulse on the screen) */
unsigned dc_ui_preset(void);                    /* 0..DC_SLOTS-1 */
int dc_ui_load_preset(unsigned p);              /* MIDI Program Change: load slot p if it holds a sound; 1 = loaded */
unsigned dc_ui_overlay(void);                   /* 1 while the screen shows saving (name/value/frac say what) */
/* implemented by the firmware (firmware.c; the tests have their own): a setting changed here (the pedal's controls,
 * a preset, the computer); the engine and the platform's parameters follow */
void dc_on_set(unsigned id, uint32_t value);
int dc_open_tuner(void);                        /* TUNER clicked: the platform's tuner (1 = shown) */
#endif
