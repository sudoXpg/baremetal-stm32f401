#ifndef GPIO_H
#define GPIO_H


#include <stdint.h>
#include <stdbool.h>
#include "stm32f4xx.h"

/* GPIO modes */
typedef enum {
    GPIO_MODE_INPUT,
    GPIO_MODE_OUTPUT,
    GPIO_MODE_ALTERNATE,
    GPIO_MODE_ANALOG
} gpio_mode_t;

/* Output types */
typedef enum {
    GPIO_OUTPUT_PUSH_PULL,
    GPIO_OUTPUT_OPEN_DRAIN
} gpio_output_type_t;

/* Output speeds */
typedef enum {
    GPIO_SPEED_LOW,
    GPIO_SPEED_MEDIUM,
    GPIO_SPEED_HIGH,
    GPIO_SPEED_VERY_HIGH
} gpio_speed_t;

/* Pull-up / Pull-down */
typedef enum {
    GPIO_NO_PULL,
    GPIO_PULL_UP,
    GPIO_PULL_DOWN
} gpio_pull_t;

/* Pin states */
typedef enum {
    GPIO_PIN_RESET,
    GPIO_PIN_SET
} gpio_state_t;

/* GPIO configuration */
typedef struct {
    uint8_t pin;
    gpio_mode_t mode;
    gpio_output_type_t output_type;
    gpio_speed_t speed;
    gpio_pull_t pull;
    uint8_t alternate_function;
} gpio_config_t;


/* Initialization */
int8_t GPIO_Init(GPIO_TypeDef *GPIOx, const gpio_config_t *config);
/* De-Initialization */
int8_t GPIO_De_init(GPIO_TypeDef *GPIOx);


/* GPIO read/write */
int8_t GPIO_WritePin(GPIO_TypeDef *GPIOx, uint8_t pin, gpio_state_t state);
gpio_state_t GPIO_ReadPin(GPIO_TypeDef *GPIOx, uint8_t pin);
int8_t GPIO_TogglePin(GPIO_TypeDef *GPIOx, uint8_t pin);

/* Register-level operations */
int8_t GPIO_SetPin(GPIO_TypeDef *GPIOx, uint8_t pin);
int8_t GPIO_ResetPin(GPIO_TypeDef *GPIOx, uint8_t pin);

/* Port-level operations */
int8_t GPIO_WritePort(GPIO_TypeDef *GPIOx, uint16_t value);
int32_t GPIO_ReadPort(GPIO_TypeDef *GPIOx);

/* Clock control */
int8_t GPIO_EnableClock(GPIO_TypeDef *GPIOx);
int8_t GPIO_DisableClock(GPIO_TypeDef *GPIOx);


#endif
