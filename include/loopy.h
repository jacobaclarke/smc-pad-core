#ifndef SMC_LOOPY_H
#define SMC_LOOPY_H
#include "midi_dispatcher.h"

/* The state belongs to Loopy, not to the local switches. Never serialize it. */
typedef struct {
    uint16_t play, content, record, overdub;
    uint16_t edit_down; /* releases still owed after the modifier is released */
    bool knob_down, knob_used;
} smc_loopy_t;

bool smc_loopy_enabled(const smc_config_t *cfg);
bool smc_loopy_note(smc_loopy_t *s, const smc_midi_dispatcher_t *d, uint8_t ch, uint8_t note, uint8_t vel);
bool smc_loopy_cc(smc_loopy_t *s, uint8_t ch, uint8_t cc, uint8_t val);
uint32_t smc_loopy_color(const smc_loopy_t *s, const smc_config_t *cfg, uint8_t pad);
bool smc_loopy_edit_down(smc_loopy_t *s, smc_config_t *cfg, uint8_t pad);
bool smc_loopy_edit_up(smc_loopy_t *s, uint8_t pad);
#endif
