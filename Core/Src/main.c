#include "main.h"
#include <stdio.h>

#define USART_BAUDRATE 115200
#define APB1_CLK 8000000UL // USART2 работает от APB1 (36 МГц стандарт)

static void uart_set_baudrate(USART_TypeDef *USARTx, uint32_t PeriphClk, uint32_t BaudRate)
{
	USARTx->BRR = (PeriphClk + (BaudRate / 2U)) / BaudRate;
}

static void uart2_init(void)
{
	RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;	  // GPIOA
	RCC->APB2ENR |= RCC_APB2ENR_AFIOEN;	  // AFIO
	RCC->APB1ENR |= RCC_APB1ENR_USART2EN; // USART2

	// PA2 = TX (AF Push-Pull, 50 MHz)
	GPIOA->CRL &= ~(GPIO_CRL_MODE2 | GPIO_CRL_CNF2);
	GPIOA->CRL |= (GPIO_CRL_MODE2 | GPIO_CRL_CNF2_1);

	// PA3 = RX (Floating input)
	GPIOA->CRL &= ~(GPIO_CRL_MODE3 | GPIO_CRL_CNF3);
	GPIOA->CRL |= GPIO_CRL_CNF3_0;

	uart_set_baudrate(USART2, APB1_CLK, USART_BAUDRATE);

	USART2->CR1 = 0;
	USART2->CR1 |= USART_CR1_TE | USART_CR1_RE | USART_CR1_UE;
}

void uart2_write(int ch)
{
	while (!(USART2->SR & USART_SR_TXE))
	{
	}
	USART2->DR = (ch & 0xFF);
}

char uart2_read(void)
{
	while (!(USART2->SR & USART_SR_RXNE))
	{
	}
	return USART2->DR;
}

/* --- Вариант 1 --- */
int __io_putchar(int ch)
{
	uart2_write(ch);
	return ch;
}

/* --- Вариант 2 (обязательный для newlib) --- */
int _write(int file, char *ptr, int len)
{
	for (int i = 0; i < len; i++)
	{
		uart2_write(ptr[i]);
	}
	return len;
}

int main(void)
{
	uart2_init();

	// сразу без буферизации
	setvbuf(stdout, NULL, _IONBF, 0);

	printf("Hello from STM32F103!\r\n");

	while (1)
	{
		char c = uart2_read();
		uart2_write(c);
		uart2_write('\r');
		uart2_write('\n');
		printf("You sent: %c\r\n", c);
	}
}
