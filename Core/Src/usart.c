/*
 * HOW TO FIND PERIPHERAL PINS, BUS & PORT (STM32F446RE)
 *
 *  1. Block Diagram     (Datasheet Fig.3)  — identify peripheral and bus
 *  2. Alt Function Table(Datasheet Tab.11) — find GPIO pins for peripheral
 *  3. Board Schematic   (MB1136)           — confirm physical wiring on Nucleo
 *  4. Morpho Connectors (UM1724)           — cross-reference header pin location
 */

#include "usart.h"

void USART2_init(void)
{
    /* Enable clocks */
    RCC->APB1ENR |= (1U << 17);  // USART2
    RCC->AHB1ENR |= (1U << 0);   // GPIOA
    /* PA2 TX, PA3 RX — alternate function mode */
    GPIOA->MODER &= ~(0xF << 4);
    GPIOA->MODER |=  (0xA << 4);
    /* AF7 for PA2 and PA3 */
    GPIOA->AFR[0] &= ~(0xFF << 8);
    GPIOA->AFR[0] |=  (0x77 << 8);
    /* BRR for 42MHz / 115200 */
    /* Calculate BRR dynamically from actual APB1 clock
    * Works correctly whether PLL locked or fell back to HSI */
    uint32_t pclk1    = HAL_RCC_GetPCLK1Freq();
    USART2->BRR       = (pclk1 + (115200 / 2)) / 115200;
    /* Enable TE, RE, UE in one write */
    USART2->CR1 = (1U << 13) | (1U << 3) | (1U << 2);

}

int USART2_write(int ch)
{
	// SR: signal register
	/* TXE: Transmit data register empty
		This bit is set by hardware when the content of the TDR register has been transferred into
		the shift register. An interrupt is generated if the TXEIE bit =1 in the USART_CR1 register. It
		is cleared by a write to the USART_DR register.
		0: Data is not transferred to the shift register
		1: Data is transferred to the shift register)
		Note: This bit is used during single buffer transmission.
	 */
	while (!(USART2->SR & (1U << 7)))
	{
		// We wait here until there is data to transmit
	}
	// DR: data register
	/*
	 Bits 8:0 DR[8:0]: Data value
		Contains the Received or Transmitted data character, depending on whether it is read from
		or written to.
		The Data register performs a double function (read and write) since it is composed of two
		registers, one for transmission (TDR) and one for reception (RDR)
		The TDR register provides the parallel interface between the internal bus and the output shift
		register (Figure 278).
		The RDR register provides the parallel interface between the input shift register and the
		internal bus.
		When transmitting with the parity enabled (PCE bit set to 1 in the USART_CR1 register), the
		value written in the MSB (bit 7 or bit 8 depending on the data length) has no effect because
		it is replaced by the parity.
		When receiving with the parity enabled, the value read in the MSB bit is the received parity
		bit.
	 */
	USART2->DR = (ch & 0xFF);
	// We return 'ch' as a check, could be skipped and function return void
	return ch;
}

int USART2_read(void)
{
	/*
	 Bit 5 RXNE: Read data register not empty
		This bit is set by hardware when the content of the RDR shift register has been transferred
		to the USART_DR register. An interrupt is generated if RXNEIE=1 in the USART_CR1
		register. It is cleared by a read to the USART_DR register. The RXNE flag can also be
		cleared by writing a zero to it. This clearing sequence is recommended only for multibuffer
		communication.
		0: Data is not received
		1: Received data is ready to be read.
	 */
	while (!(USART2->SR & (1U << 5)))
	{
		// We wait here until there is data
	}
	// Return content of data register
	return USART2->DR;
}


/*
 * Interface code for C standard I/O library.
 * All the I/O are directed to the console.
 */
/* Re-target printf to USART2 */
int __io_putchar(int ch)
{
    return USART2_write(ch);
}

/* Re-target scanf to USART2 */
int __io_getchar(void)
{
    return USART2_read();
}
