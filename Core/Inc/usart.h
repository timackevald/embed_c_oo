/*
 * usart.h
 *
 *  Created on: 15 May 2026
 *      Author: tim
 */

#ifndef USART_H_
#define USART_H_

#include "main.h"

#include <stdio.h>

void USART2_init(void);
int USART2_write(int ch);
void test_setup(void);

int __io_putchar(int ch);
int __io_getchar(void);

#endif /* USART_H_ */
