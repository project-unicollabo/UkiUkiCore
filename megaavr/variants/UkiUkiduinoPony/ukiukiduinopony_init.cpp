/* ukiukiduinopony_init.cpp - board-specific init for the UkiUkiduino Pony
 * ---------------------------------------------------------------------------
 * Part of UkiUkiCore (a product-specific fork of WazamonoCore / SpenceKonde's
 * DxCore). (C) Workshop Asahi 2026. DxCore is (C) Spence Konde, LGPL 2.1
 * (see LICENSE.md).
 *
 * Purpose
 *   1. Prepare PF4 as the data pin for the on-board XL-5050RGBC-WS2812B
 *      full-color LED and make sure the LED starts dark (a WS2812's power-on
 *      pixel state is undefined, and the bootloader may have left its
 *      breathing color lit).
 *      The LED follows digitalWrite()/digitalWriteFast() calls made to
 *      LED_BUILTIN = D13 (PF5, an otherwise unused pin used as the LED's
 *      state pin): the core's mirror hook reads the resulting PF5 OUT bit and
 *      sends the matching WS2812 frame on PF4 (see LED_BUILTIN_MIRROR in
 *      pins_arduino.h and ukiukiduinopony_led.cpp). This keeps the classic
 *      "LED_BUILTIN = LED" experience - the stock Blink sketch blinks the LED
 *      (yellow by default) unmodified - while digitalRead(LED_BUILTIN) still
 *      returns the LED state (the data line itself must idle LOW for the
 *      WS2812 latch, so it cannot carry the state).
 *   2. Reproduce the Arduino Pro Micro / Leonardo (ATmega32U4) RX/TX activity
 *      LEDs, both active-LOW (+5V -> LED -> 2.2 kOhm -> pin), on PA0/PA1 (the
 *      XTALHF pins - the board is crystal-less, so they are plain GPIO). Same
 *      numbers, polarity and timing as on the Wazamono Tachi, from which the
 *      mechanism is taken over (only the port differs: PORTA instead of
 *      PORTF):
 *        - RX LED on PA0 (= D17 = LED_BUILTIN_RX): lit when CDC data is
 *          RECEIVED (host -> device).
 *        - TX LED on PA1 (= D30 = LED_BUILTIN_TX): lit when CDC data is SENT
 *          (device -> host).
 *        - Each data event lights its LED and (re)arms a 100-tick one-shot;
 *          the USB Start-of-Frame (~1 ms) decrements the one-shot and turns
 *          the LED off when it expires. Continuous traffic keeps re-arming it
 *          (LED stays lit); an idle link turns the LED off ~100 ms after the
 *          last byte.
 *        - When the bus is suspended (cable pulled or host asleep) the SOFs
 *          stop, so a running one-shot is cut short and its LED put out.
 *      A sketch that drives D17/D30 as GPIO simply fights the short activity
 *      pulses; digitalWrite works normally between them (LOW = lit).
 *      This mirrors the 32U4 core's behaviour (USBCore.cpp: RXLED1/TXLED1 +
 *      RxLEDPulse/TxLEDPulse = TX_RX_LED_PULSE_MS(100), decremented in the
 *      SOF ISR), reimplemented on the clean-room USB stack's board-agnostic
 *      weak hooks (usb_cdc_on_rx_activity / usb_cdc_on_tx_activity /
 *      usb_cdc_on_led_tick / usb_cdc_on_bus_suspend); all LED/pin knowledge
 *      lives here.
 *
 * Resource use
 *   None. No EVSYS channel and no CCL LUT is consumed.
 *
 * Note: BTN_BUILTIN (D32 = PF0) needs no init here - it has an external
 *   5.1 kOhm pull-down on the board (pressed = HIGH) and is read as a plain
 *   input.
 */

#include <Arduino.h>

#if defined(UKIUKIDUINO_PONY_PINOUT)

/* ---- Force-link marker ----------------------------------------------------
 * Arduino archives variant-folder objects into core.a, and the core's main.cpp
 * supplies a *weak* initVariant(). An archived strong symbol does NOT override
 * a weak one already provided by a linked object, so without help this entire
 * translation unit is silently dropped at link time. boards.txt passes
 *     -Wl,-u,ukiukiduinopony_variant_keep
 * which forces the linker to pull this member. */
extern "C" { __attribute__((used)) char ukiukiduinopony_variant_keep = 0; }

/* On-board activity LEDs (Pro Micro convention), both active-LOW, both in PORTA:
 *   RX LED = PA0 (= D17 / LED_BUILTIN_RX)
 *   TX LED = PA1 (= D30 / LED_BUILTIN_TX)
 *   ON  = drive pin LOW  (OUTCLR);  OFF = drive pin HIGH (OUTSET). */
#define UUPONY_LED_PORT   PORTA
#define UUPONY_RXLED_bm   PIN0_bm    /* in PORTA */
#define UUPONY_TXLED_bm   PIN1_bm    /* in PORTA */
#define UUPONY_LED_PULSE  100        /* one-shot length in SOF ticks (~ms), = 32U4 TX_RX_LED_PULSE_MS */

static volatile uint8_t s_rx_pulse = 0;   /* ticks remaining for RX LED one-shot */
static volatile uint8_t s_tx_pulse = 0;   /* ticks remaining for TX LED one-shot */

/* initVariant() is a weak no-op in the core (cores/dxcore/main.cpp); this strong
 * definition overrides it and runs once, immediately after init(), before setup(). */
void initVariant(void) {
  /* RX/TX LEDs: park OFF (driven HIGH, active-LOW) BEFORE making them outputs
   * so they cannot flash on. */
  UUPONY_LED_PORT.OUTSET = UUPONY_TXLED_bm | UUPONY_RXLED_bm;   /* OFF first */
  UUPONY_LED_PORT.DIRSET = UUPONY_TXLED_bm | UUPONY_RXLED_bm;   /* then output */

  /* WS2812B data pin PF4: output, idle LOW. The pin stays an output
   * permanently; pinMode(LED_BUILTIN, ...) only affects PF5, so the LED simply
   * holds its last mirrored frame if D13 is made an input. */
  VPORTF.OUT &= ~(1 << 4);
  VPORTF.DIR |= (1 << 4);
  /* Blank the LED: PF5 OUT is 0 after reset, so the mirror hook sends the
   * (0,0,0) frame. This clears both the WS2812's undefined power-on state
   * and anything the bootloader's breathing animation left behind. */
  __led_builtin_mirror_hook();
}

extern "C" {

/* CDC OUT data received (host -> device): light RX LED, (re)arm its one-shot. */
void usb_cdc_on_rx_activity(void) {
  UUPONY_LED_PORT.OUTCLR = UUPONY_RXLED_bm;        /* ON (active-LOW) */
  s_rx_pulse   = UUPONY_LED_PULSE;
}

/* CDC IN data sent (device -> host): light TX LED, (re)arm its one-shot. */
void usb_cdc_on_tx_activity(void) {
  UUPONY_LED_PORT.OUTCLR = UUPONY_TXLED_bm;        /* ON (active-LOW) */
  s_tx_pulse   = UUPONY_LED_PULSE;
}

/* USB SOF (~1 ms): tick each one-shot; when it expires, turn that LED off. */
void usb_cdc_on_led_tick(void) {
  if (s_rx_pulse && !--s_rx_pulse) UUPONY_LED_PORT.OUTSET = UUPONY_RXLED_bm;  /* OFF */
  if (s_tx_pulse && !--s_tx_pulse) UUPONY_LED_PORT.OUTSET = UUPONY_TXLED_bm;  /* OFF */
}

/* Bus suspended (cable pulled or host asleep): SOFs stop, so a one-shot that
 * is still running would never expire. Put out only an LED that the activity
 * pulse itself lit; a pin a sketch drives as GPIO is left alone. Same visible
 * result as the 32U4, whose USB_Send() fails before it reaches TXLED1 once
 * the bus is gone. */
void usb_cdc_on_bus_suspend(void) {
  if (s_tx_pulse) { s_tx_pulse = 0; UUPONY_LED_PORT.OUTSET = UUPONY_TXLED_bm; }  /* OFF */
  if (s_rx_pulse) { s_rx_pulse = 0; UUPONY_LED_PORT.OUTSET = UUPONY_RXLED_bm; }  /* OFF */
}

} /* extern "C" */

#endif /* UKIUKIDUINO_PONY_PINOUT */
