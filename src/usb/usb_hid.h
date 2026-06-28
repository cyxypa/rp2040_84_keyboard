#ifndef USB_HID_H
#define USB_HID_H

#include <stdbool.h>
#include <stdint.h>

// USB HID keyboard report generation and host LED-output state.

void usb_hid_init(void);
void usb_hid_mark_report_dirty(void);
void usb_hid_task(void);

void usb_hid_set_host_keyboard_leds(uint8_t leds);
uint8_t usb_hid_host_keyboard_leds(void);
bool usb_hid_host_caps_lock(void);

#endif
