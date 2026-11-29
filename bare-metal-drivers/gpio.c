#include "gpio.h"
#include <stdlib.h>



/* Initialization */
int8_t GPIO_Init(GPIO_TypeDef *GPIOx, const gpio_config_t *config)
{
	// need to set mode speed pull/push op-type AF

	if(GPIOx == NULL || config == NULL || config->pin>15 || config->alternate_function >15)
	{
		return -1;
	}

	if(config->mode > GPIO_MODE_ANALOG || config->speed > GPIO_SPEED_VERY_HIGH || config->output_type > GPIO_OUTPUT_OPEN_DRAIN || config->pull > GPIO_PULL_DOWN)
	{
	    return -1;
	}

	uint8_t pin = config->pin;
	uint8_t pin_shift_2bit = pin *2;
	uint8_t pin_shift_4bit = (pin % 8) *4;

	GPIOx->MODER &= ~(0b11 << pin_shift_2bit);
	GPIOx->MODER |= config->mode << pin_shift_2bit;

	GPIOx->OSPEEDR &= ~(0b11 << pin_shift_2bit);
	GPIOx->OSPEEDR |= (config->speed << pin_shift_2bit);

	GPIOx->OTYPER &= ~(0b1 << pin);
	GPIOx->OTYPER |= config->output_type << pin;

	GPIOx->PUPDR &= ~(0b11 << pin_shift_2bit);
	GPIOx->PUPDR |= config->pull << pin_shift_2bit;

	if(config->mode == GPIO_MODE_ALTERNATE)
	{
		if(config->pin>7)
		{
			GPIOx->AFR[1] &= ~(0b1111 << pin_shift_4bit);
			GPIOx->AFR[1] |= config->alternate_function << pin_shift_4bit;
		}
		else
		{
			GPIOx->AFR[0] &= ~(0b1111 << pin_shift_4bit);
			GPIOx->AFR[0] |= config->alternate_function << pin_shift_4bit;
		}
	}


	return 0;
}


/* De-Initialization */
int8_t GPIO_De_init(GPIO_TypeDef *GPIOx)
{

	if(GPIOx == NULL)
	{
		return -1;
	}

	if(GPIOx == GPIOA)
	{
		GPIOx->MODER = 0xA8000000;
		GPIOx->OSPEEDR = 0x0C000000;
		GPIOx->PUPDR = 0x64000000;

	}
	else if(GPIOx == GPIOB)
	{
		GPIOx->MODER = 0x00000280;
		GPIOx->OSPEEDR = 0x000000C0;
		GPIOx->PUPDR = 0x00000100;
	}
	else
	{
		GPIOx->MODER = 0x00;
		GPIOx->OSPEEDR = 0x00;
		GPIOx->PUPDR = 0x00;
		GPIOx->AFR[0] = 0x00;
		GPIOx->AFR[1] = 0x00;
	}

	return 0;
}



/* GPIO read/write */
int8_t GPIO_WritePin(GPIO_TypeDef *GPIOx, uint8_t pin, gpio_state_t state)
{
	if(GPIOx == NULL || pin >15 || state > GPIO_PIN_SET)
	{
		return -1;
	}

	if(state == GPIO_PIN_SET)
	{
		GPIO_SetPin(GPIOx, pin);
	}
	else
	{
		GPIO_ResetPin(GPIOx, pin);
	}
	return 0;
}

gpio_state_t GPIO_ReadPin(GPIO_TypeDef *GPIOx, uint8_t pin)
{
	if(GPIOx == NULL || pin >15)
	{
		return -1;
	}

	uint8_t pin_value = 0;
	pin_value = (GPIOx->IDR >> pin) & 0b01;

	return pin_value;
}


int8_t GPIO_TogglePin(GPIO_TypeDef *GPIOx, uint8_t pin)
{
	if(GPIOx == NULL || pin >15)
	{
		return -1;
	}

	uint8_t pin_value = (GPIOx->ODR >> pin) & 0b01;
	if(pin_value)
	{
		GPIO_ResetPin(GPIOx, pin);
	}
	else
	{
		GPIO_SetPin(GPIOx, pin);
	}

	return 0;
}


// we use BSRR for atomicity instead of using ODR
/* Register-level operations */
int8_t GPIO_SetPin(GPIO_TypeDef *GPIOx, uint8_t pin)
{
	if(pin > 15 || GPIOx == NULL)
	{
		return -1;
	}
	GPIOx->BSRR = (0b1 << pin);

	return 0;

}
int8_t GPIO_ResetPin(GPIO_TypeDef *GPIOx, uint8_t pin)
{
	if(pin>15 || GPIOx == NULL)
	{
		return -1;
	}
	uint8_t pin_rst = pin + 16;
	GPIOx->BSRR = (0b1 << pin_rst);

	return 0;
}

/* Port-level operations */
int8_t GPIO_WritePort(GPIO_TypeDef *GPIOx, uint16_t value)
{
	if(GPIOx == NULL)
	{
		return -1;
	}

	GPIOx->ODR = value;

	return 0;
}


int32_t GPIO_ReadPort(GPIO_TypeDef *GPIOx)
{
	if(GPIOx == NULL)
	{
		return -1;
	}

	return (GPIOx->IDR & 0xFFFF);

}


/* Clock control */
int8_t GPIO_EnableClock(GPIO_TypeDef *GPIOx)
{
    RCC_TypeDef *rcc = (RCC_TypeDef *)RCC_BASE;

    if (GPIOx == GPIOA)
        rcc->AHB1ENR |= RCC_AHB1ENR_GPIOAEN_Msk;

    else if (GPIOx == GPIOB)
        rcc->AHB1ENR |= RCC_AHB1ENR_GPIOBEN_Msk;

    else if (GPIOx == GPIOC)
        rcc->AHB1ENR |= RCC_AHB1ENR_GPIOCEN_Msk;

    else if (GPIOx == GPIOD)
        rcc->AHB1ENR |= RCC_AHB1ENR_GPIODEN_Msk;

    else
        return -1;

    return 0;
}




int8_t GPIO_DisableClock(GPIO_TypeDef *GPIOx)
{
    RCC_TypeDef *rcc = (RCC_TypeDef *)RCC_BASE;

    if (GPIOx == GPIOA)
        rcc->AHB1ENR &= ~RCC_AHB1ENR_GPIOAEN_Msk;

    else if (GPIOx == GPIOB)
        rcc->AHB1ENR &= ~RCC_AHB1ENR_GPIOBEN_Msk;

    else if (GPIOx == GPIOC)
        rcc->AHB1ENR &= ~RCC_AHB1ENR_GPIOCEN_Msk;

    else if (GPIOx == GPIOD)
        rcc->AHB1ENR &= ~RCC_AHB1ENR_GPIODEN_Msk;

    else
        return -1;

    return 0;
}
