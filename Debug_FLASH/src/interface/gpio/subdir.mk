################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/interface/gpio/gpio_interface.c 

OBJS += \
./src/interface/gpio/gpio_interface.o 

C_DEPS += \
./src/interface/gpio/gpio_interface.d 


# Each subdirectory must supply rules for building sources it contributes
src/interface/gpio/%.o: ../src/interface/gpio/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@src/interface/gpio/gpio_interface.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


