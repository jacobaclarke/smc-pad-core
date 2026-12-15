/* Exercise the actual device event loop, substituting only BSP calls. Other
 * translation units use the ordinary native in-memory store/LED test drivers. */
#undef SMC_HOST_TEST
#include "../src/app_main.c"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static uint32_t rgb[16], ms;
static uint8_t panel[10], received[4], sent[4];
static smcpad_hw_event_t input;
static bool have_input, have_midi;
static unsigned tx;
void smcpad_boot_ok(void) {}
int smcpad_event_get(void *e) { if (!have_input) return 0; memcpy(e,&input,sizeof(input)); have_input=false; return 1; }
void smcpad_led_set(int p,int on) { assert(p>=0 && p<10); panel[p]=(uint8_t)on; }
void smcpad_rgb_set(int p,uint32_t c) { assert(p>=0 && p<16); rgb[p]=c; }
void smcpad_rgb_show(void) {}
int smcpad_usbmidi_write(const uint8_t p[4]) { tx++; memcpy(sent,p,4); return 1; }
int smcpad_usbmidi_read(uint8_t p[4]) { if (!have_midi) return 0; memcpy(p,received,4); have_midi=false; return 1; }
uint32_t smcpad_millis(void) { return ms++; }
void smcpad_delay(uint32_t t) { ms+=t; }
void smcpad_yield(void) {}
int smcpad_serial_write(const void *p,int n) { (void)p; return n; }
int smcpad_battery_mv(void) { return 4100; }
int smcpad_usb_power(void) { return 1; }
void smcpad_ble_begin(const smcpad_ble_callbacks_t *cb) { (void)cb; }
int smcpad_ble_ready(void) { return 1; }
void smcpad_ble_set_name(const char *n) { (void)n; }
void smcpad_ble_set_profile(const uint8_t *p,uint16_t n) { (void)p; (void)n; }
void smcpad_ble_set_adv(const uint8_t *p,uint8_t l,const uint8_t *r,uint8_t rl,uint16_t t,int c) {
    (void)p; (void)l; (void)r; (void)rl; (void)t; (void)c;
}
void smcpad_ble_advertise(int on) { (void)on; }
uint16_t smcpad_ble_connection(void) { return 0; }
uint16_t smcpad_ble_mtu(void) { return 23; }
int smcpad_ble_notify(uint16_t h,const uint8_t *p,uint16_t n) { (void)h; (void)p; (void)n; return 1; }
uint16_t smcpad_ble_queued(void) { return 0; }
void smcpad_ble_set_conn_interval(uint16_t a,uint16_t b) { (void)a; (void)b; }
int smcpad_ble_subscribed(uint16_t h) { (void)h; return 0; }
void smcpad_ble_disconnect(void) {}

static void hw(uint8_t type,uint8_t ix) { input=(smcpad_hw_event_t){type,ix,100}; have_input=true; loop(); }
static void message(uint8_t status,uint8_t n,uint8_t v) {
    received[0]=status>>4; received[1]=status; received[2]=n; received[3]=v;
    have_midi=true; unsigned before=tx; loop(); assert(before==tx); /* no feedback echo */
}
static void mode(uint8_t m) {
    const uint8_t data[]={0xf0,0x7d,1,0x31,0,0,0,0,0,0,0,0,m,0xf7};
    smc_midi_rx_feed_bytes(&g_midi_engine,data,sizeof(data)); loop(); assert(g_config.led_mode==m);
}
int main(void) {
    setup(); assert(g_config.led_mode==SMC_LED_MODE_LOCAL);
    mode(SMC_LED_MODE_LOOPY); assert(rgb[0]==0);
    g_config.pads[0][0].channel=14; /* one-based 15; remaining pads still on ch 1 */
    message(0x90,36,127); assert(!rgb[0]);
    hw(1,0); assert(sent[1]==0x9e && sent[2]==36 && !rgb[0]);
    message(0x9e,36,100); assert(rgb[0]==0xff00);
    hw(2,0); assert(sent[1]==0x8e && sent[2]==36 && rgb[0]==0xff00);
    message(0x8e,36,99); assert(!rgb[0]); /* presence unknown */
    message(0xbe,20,127); message(0xbf,20,64); assert(!rgb[0]);
    message(0xbf,36,127); assert(rgb[0]==0xff0000);
    message(0x9e,36,1); message(0xbf,20,127); assert(rgb[0]==0xff0000);
    message(0xbf,70,127); assert(rgb[0]==0xff9000);
    message(0xbf,36,0); assert(rgb[0]==0xff9000);
    message(0xbf,70,0); assert(rgb[0]==0xff00);
    message(0x9e,36,0); assert(rgb[0]==0x001f00);
    message(0x9e,36,1); mode(SMC_LED_MODE_LOOPY_DARK); assert(!rgb[0]);
    message(0x8e,36,0); assert(rgb[0]==0x001f00);
    mode(SMC_LED_MODE_LOOPY);
    unsigned before=tx;
    hw(3,2); hw(1,0); uint32_t preview=rgb[0]; assert(preview==0x00ffc0);
    hw(1,0); assert(rgb[0]==preview); /* duplicate strike */
    message(0xbf,36,127); assert(rgb[0]==preview);
    hw(4,2); assert(rgb[0]==0xff0000); hw(2,0); assert(tx==before && g_encoder_bank==0);
    hw(3,2); hw(1,0); hw(2,0); hw(4,2); assert(tx==before && g_encoder_bank==0);
    hw(3,2); hw(4,2); assert(g_encoder_bank==1 && tx==before);
    /* Release a real note under the modifier. Neither suppress nor change its key. */
    hw(1,0); hw(3,2); hw(2,0); assert(sent[1]==0x8e && sent[2]==36); hw(4,2);
    /* Process invisible bank A feedback; don't paint B. */
    hw(3,1); uint32_t bank_b=rgb[0]; message(0xbf,20,0); assert(rgb[0]==bank_b);
    message(0x9e,36,127); assert(rgb[0]==bank_b);
    hw(3,1); hw(3,1); hw(3,1); assert(rgb[0]==0x00bfff);
    message(0xbf,36,127); message(0xbf,70,127); message(0xbf,20,0); assert(!rgb[0]);
    /* Holding an instrument note across the bank boundary sends its original key-up once. */
    hw(3,1); hw(1,2); assert(sent[1]==0x90 && sent[2]==54);
    hw(3,1); hw(3,1); hw(3,1); assert(sent[1]==0x80 && sent[2]==54);
    before=tx; hw(2,2); assert(tx==before);
    /* Last pad works; first/last CC ranges do not overlap. */
    message(0xbf,35,127); assert(rgb[15]==0x1f00 && !rgb[0]);
    message(0xbf,51,127); assert(rgb[15]==0xff0000); message(0xbf,85,127); assert(rgb[15]==0xff9000);
    message(0xbf,35,0); assert(!rgb[15]);
    smc_midi_set_octave_offset(&g_midi_engine,12); smc_midi_set_channel_override(&g_midi_engine,4);
    hw(1,0); assert(sent[1]==0x94 && sent[2]==48); message(0x9e,36,1); assert(!rgb[0]);
    message(0x94,48,1); assert(rgb[0]==0x00bfff); hw(2,0);
    /* BLE running status and incomplete USB message must never cross streams. */
    smc_midi_rx_feed_byte(&g_midi_engine,0xbf); smc_midi_rx_feed_byte(&g_midi_engine,20);
    const uint8_t ble[]={0x80,0x80,0x84,48,0}; ble_cb_write(SMC_BLE_MIDI_HANDLE_VAL,0,ble,sizeof(ble)); loop();
    assert(!rgb[0]); smc_midi_rx_feed_byte(&g_midi_engine,127); loop(); assert(rgb[0]==0x00171f);
    smc_config_t snapshot; assert(smc_config_load(&snapshot)); assert(snapshot.led_mode==SMC_LED_MODE_LOCAL);
    assert(smc_config_save(&g_config)); assert(smc_config_load(&snapshot));
    assert(snapshot.led_mode==SMC_LED_MODE_LOOPY && snapshot.encoders[0][0].loopy_hues[0]==2);
    puts("Loopy hardware-loop simulation passed."); return 0;
}
