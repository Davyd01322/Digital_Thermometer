#include <stdint.h>

#if !defined(__SOFT_FP__) && defined(__ARM_FP)
  #warning "FPU is not initialized, but the project is compiling for an FPU. Please initialize the FPU before use."
#endif

#include "stm32f1xx.h"

int main(void){
	// Vamos ativar os clocks
	// Ativando o clock da porta b (para o I2C)
	RCC->APB2ENR |= (1 << 3);
	// Ativando o clock da porta a (para o Uart)
	RCC->APB2ENR |= (1 << 4);
	// Ativando o clock da interface i2c1 e uart2
	RCC->APB1ENR |= ((1 << 21) | (1 << 17));

	// Configurar a função dos pinos de GPIOB (para o i2c)
	GPIOB->CRH &= 0xFFFFFF00; 	// Máscara
	// Setando os bits MODE e CFN
	// MODE = 11 >> ou seja, saida com frequência de 50Mhz
	// CFN = 11 >> Alternate Function Open-Drain
	GPIOB->CRH |= 0x000000FF;

	// Configurar a função dos pinos de GPIOA (para o UART)
	GPIOA->CRL &= 0xFFFF00FF;	// Máscara
	GPIOA->CRL |= 0x0000FF00;

	// Agora vamos resetar o periférico do i2c
	// Para fazer isso basta setar o bit software reset SWRST
	I2C1->CR1 |= (1 << 15);
	I2C1->CR1 &= ~(1 << 15); // Aqui estamos deixando só o bit 15 setado

	// Vamos configurar a frequência no pino PB
	I2C1->CR2 = 36;
	// Agora o clock do i2c
	// Vamos definir o clock para 100kHz
	I2C1->CCR = 180;
	I2C1->TRISE = 37;

	// Por fim vamos habilitar o periférico
	// Basta setar o bit Peripheral enable (PE)
	I2C1->CR1 |= (1 << 0);

	// Iniciando o envio de um dado
	I2C


}
