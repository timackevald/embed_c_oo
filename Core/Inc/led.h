/*
 * led.h
 *
 *  Created on: 16 May 2026
 *      Author: tim
 */

#ifndef LED_H_
#define LED_H_

#include "main.h"

#define 	MAX_MEMBANK 	4

/* All LED's are on GPIO port A on the AHB1 bus.
 * The GPIOA clock is already enabled in the USART-driver
 * via RCC_AHB1ENR and does not need to be set again.
 */
#define LED_PORT        GPIOA
#define LED_PORT_CLK    (1U << 0)   /* RCC_AHB1ENR bit 0 — GPIOAEN */

/* ODR bit masks — one bit per pin */
#define LED_RED_PIN     (1U << 4)   /* PA4 — example only, not wired */
#define LED_GRN_PIN     (1U << 5)   /* PA5 — LD2, physical green LED */
#define LED_YLW_PIN     (1U << 6)   /* PA6 — example only, not wired */
#define LED_BLU_PIN     (1U << 7)   /* PA7 — example only, not wired */

/* MODER register — 2 bits per pin, pin N occupies bits (2N+1):(2N)
 * PA5 → bits 11:10
 * Clear mask : ~(11b << 10) — zeroes bits 11:10 before setting
 * Set mask   :   (01b << 10) — sets output mode (01) for PA5 */
#define CLR_GPIOA_MODER5    (~(0x3U << 10))  /* clear bits 11:10 */
#define SET_GPIOA_MODER5      (0x1U << 10)   /* set output mode for PA5 */

typedef enum
{
	RED 	= 0,
	GREEN 	= 1,
	YELLOW 	= 2,
	BLUE	= 3
} led_color_e;

typedef enum
{
	OFF		= 0,
	ON		= 1,
	UNKNOWN	= 2
} led_state_e;

// LED attributes
typedef struct led_obj
{
	led_color_e 	color;			// Color of LED
	led_state_e 	state;			// State of LED
	// uint32_t		last_update;
} led_obj_t;

typedef struct led_membank
{
	led_obj_t 	membank[MAX_MEMBANK];
	uint8_t		slots_used;
} led_membank_t;

// Public API
void led_hw_init(void);
void led_set_state(led_obj_t *const self, led_state_e state);
led_state_e led_get_state(led_obj_t *const self);
void led_membank_ctor(led_membank_t *const self);
int  led_membank_add (led_membank_t *const self, led_color_e color, led_state_e state);
led_obj_t *led_membank_get_idxmember(led_membank_t *const self, uint8_t idx);
void led_membank_set_all(led_membank_t *const self, led_state_e state);

#endif /* LED_H_ */
