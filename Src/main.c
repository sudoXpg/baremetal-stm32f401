#include "stm32f4xx.h"
#include "gpio.h"

volatile int n =0;
int main(){

	gpio_config_t gpio_config = {0};
	gpio_config.pin =0;
	gpio_config.mode = GPIO_MODE_OUTPUT;
	gpio_config.speed = GPIO_SPEED_MEDIUM;
	gpio_config.pull = GPIO_NO_PULL;
	gpio_config.output_type = GPIO_OUTPUT_PUSH_PULL;

	GPIO_EnableClock(GPIOA);
	GPIO_Init(GPIOA, &gpio_config);
	GPIO_WritePin(GPIOA, 0, GPIO_PIN_SET);

	for(;;){
		GPIO_TogglePin(GPIOA, 0);
		for(int i=0;i<10000;i++){
			n++;
		}
	}
	return 0;
}
