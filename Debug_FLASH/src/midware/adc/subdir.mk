################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/midware/adc/adc.c 

OBJS += \
./src/midware/adc/adc.o 

C_DEPS += \
./src/midware/adc/adc.d 


# Each subdirectory must supply rules for building sources it contributes
src/midware/adc/%.o: ../src/midware/adc/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@src/midware/adc/adc.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


