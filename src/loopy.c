#include "loopy.h"

/* Reserve red/amber for recording/overdub; zeroed v1 preference = green. */
static const uint32_t hues[] = {0x00FF00, 0x00FFC0, 0x00BFFF, 0x3050FF,
                                0xA040FF, 0xFF30B0, 0xF0F0FF, 0xB0FF00};
#define HUES (sizeof(hues) / sizeof(hues[0]))

bool smc_loopy_enabled(const smc_config_t *c) {
    return c && (c->led_mode == SMC_LED_MODE_LOOPY || c->led_mode == SMC_LED_MODE_LOOPY_DARK);
}

static void flag(uint16_t *mask, uint16_t bit, bool on) {
    if (on) *mask |= bit; else *mask &= (uint16_t)~bit;
}

bool smc_loopy_note(smc_loopy_t *s, const smc_midi_dispatcher_t *d, uint8_t ch, uint8_t note, uint8_t vel) {
    bool matched = false;
    for (uint8_t p = 0; p < SMC_NUM_PADS; p++) {
        smc_pad_config_t k = smc_midi_pad_key(d, 0, p);
        if (ch != k.midi_channel || note != k.note_number) continue;
        flag(&s->play, (uint16_t)(1u << p), vel != 0);
        matched = true;
    }
    return matched;
}

bool smc_loopy_cc(smc_loopy_t *s, uint8_t ch, uint8_t cc, uint8_t val) {
    if (ch != 15 || (val != 0 && val != 127)) return false;
    uint16_t *field;
    uint8_t p;
    if (cc >= 20 && cc < 36) { field = &s->content; p = cc - 20; }
    else if (cc >= 36 && cc < 52) { field = &s->record; p = cc - 36; }
    else if (cc >= 70 && cc < 86) { field = &s->overdub; p = cc - 70; }
    else return false;
    uint16_t bit = (uint16_t)(1u << p);
    flag(field, bit, val != 0);
    if (field == &s->content && !val) {
        flag(&s->play, bit, false); flag(&s->record, bit, false); flag(&s->overdub, bit, false);
    }
    return true;
}

uint32_t smc_loopy_color(const smc_loopy_t *s, const smc_config_t *cfg, uint8_t p) {
    if (p >= SMC_NUM_PADS) return 0;
    uint16_t bit = (uint16_t)(1u << p);
    uint32_t hue = hues[cfg->encoders[0][p/2].loopy_hues[p%2] % HUES];
    if (s->knob_down && (s->edit_down & bit)) return hue;
    if (s->overdub & bit) return 0xFF9000;
    if (s->record & bit) return 0xFF0000;
    if (s->play & bit) return cfg->led_mode == SMC_LED_MODE_LOOPY_DARK ? 0 : hue;
    return s->content & bit ? (hue >> 3) & 0x1F1F1Fu : 0;
}

bool smc_loopy_edit_down(smc_loopy_t *s, smc_config_t *cfg, uint8_t p) {
    if (p >= SMC_NUM_PADS) return false;
    uint16_t bit = (uint16_t)(1u << p);
    if (s->edit_down & bit) return true;
    if (!s->knob_down) return false;
    s->edit_down |= bit;
    s->knob_used = true;
    uint8_t *h = &cfg->encoders[0][p/2].loopy_hues[p%2];
    *h = (uint8_t)((*h + 1u) % HUES);
    return true;
}

bool smc_loopy_edit_up(smc_loopy_t *s, uint8_t p) {
    if (p >= SMC_NUM_PADS) return false;
    uint16_t bit = (uint16_t)(1u << p);
    if (!(s->edit_down & bit)) return false;
    s->edit_down &= (uint16_t)~bit;
    return true;
}
