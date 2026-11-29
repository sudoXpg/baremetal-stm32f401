################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../bare-metal-drivers/gpio.c 

OBJS += \
./bare-metal-drivers/gpio.o 

C_DEPS += \
./bare-metal-drivers/gpio.d 


# Each subdirectory must supply rules for building sources it contributes
bare-metal-drivers/%.o bare-metal-drivers/%.su bare-metal-drivers/%.cyclo: ../bare-metal-drivers/%.c bare-metal-drivers/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DNUCLEO_F401RE -DSTM32 -DSTM32F401RETx -DSTM32F4 -c -I../Inc -I"/home/sudoxpg/code/embedded/stm32/001-baremetal/bare-metal-drivers" -O0 -ffunction-sections -fdata-sections -Wall -Wextra -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-bare-2d-metal-2d-drivers

clean-bare-2d-metal-2d-drivers:
	-$(RM) ./bare-metal-drivers/gpio.cyclo ./bare-metal-drivers/gpio.d ./bare-metal-drivers/gpio.o ./bare-metal-drivers/gpio.su

.PHONY: clean-bare-2d-metal-2d-drivers

