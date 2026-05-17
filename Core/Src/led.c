/*
 * led.c
 *
 *  Created on: 16 May 2026
 *      Author: tim
 */

#include "main.h"


// Internal methods for LED module
void led_ctor(led_obj_t *const self, led_color_e color, led_state_e state);


// HW init
void led_hw_init()
{
	// Enable clock to the GPIO port from bus
	if (!(RCC->AHB1ENR & LED_PORT_CLK))
	{
		RCC->AHB1ENR |= LED_PORT_CLK;
	}
	// Set LED pin mode to general output
	LED_PORT->MODER &= CLR_GPIOA_MODER5; // Clear
	LED_PORT->MODER |= SET_GPIOA_MODER5; // Set
}
// Public methods for LED module
void led_membank_ctor(led_membank_t *const self)
{
	if (self == NULL)
	{
		return;
	}
	*self = (led_membank_t)
	{
		.slots_used = 0,
	};
}

int led_membank_add(led_membank_t *const self, led_color_e color, led_state_e state)
{
	if (self == NULL)
	{
		return -1;
	}
	if (self->slots_used >= MAX_MEMBANK)
	{
		return -1;
	}
	led_ctor(&self->membank[self->slots_used], color, state);
	self->slots_used++;
	return 0;
}

led_obj_t *led_membank_get_idxmember(led_membank_t *const self, uint8_t idx)
{
	if (self == NULL || idx >= self->slots_used)
	{
		return NULL;
	}
	return &self->membank[idx];
}

void led_membank_set_all(led_membank_t *const self, led_state_e state)
{
	if (self == NULL)
	{
		return;
	}
	for (uint8_t i = 0; i < self->slots_used; i++)
	{
		led_set_state(&self->membank[i], state);
	}
}


void led_ctor(led_obj_t *const self, led_color_e color, led_state_e state)
{
	if (self == NULL)
	{
		return;
	}
	*self = (led_obj_t)
	{
		.color = color,
		.state = state,
	};
	led_set_state(self, state);
}


void led_set_state(led_obj_t *const self, led_state_e state)
{
	if (self == NULL)
	{
		return;
	}
	self->state = state;

	// Set ODR (output data reg) depending on color
	switch (self->color)
	{
		case RED:
		{
			if (state == ON)
			{
				LED_PORT->ODR |= LED_RED_PIN; // Set
			}
			else if (state == OFF)
			{
				LED_PORT->ODR &= ~LED_RED_PIN; // Clear
			}
			break;
		}
		case GREEN:
		{
			if (state == ON)
			{
				LED_PORT->ODR |= LED_GRN_PIN; // Set
			}
			else if (state == OFF)
			{
				LED_PORT->ODR &= ~LED_GRN_PIN; // Clear
			}
			break;
		}
		case YELLOW:
		{
			if (state == ON)
			{
				LED_PORT->ODR |= LED_YLW_PIN; // Set
			}
			else if (state == OFF)
			{
				LED_PORT->ODR &= ~LED_YLW_PIN; // Clear
			}
			break;
		}
		case BLUE:
		{
			if (state == ON)
			{
				LED_PORT->ODR |= LED_BLU_PIN; // Set
			}
			else if (state == OFF)
			{
				LED_PORT->ODR &= ~LED_BLU_PIN; // Clear
			}
			break;
		}
		default:
		{
			break;
		}
	}
}


led_state_e led_get_state(led_obj_t *const self)
{
	if (self == NULL)
	{
		return UNKNOWN;
	}
	return self->state;
}
