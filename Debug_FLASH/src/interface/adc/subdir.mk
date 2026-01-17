################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/interface/adc/adc_interface.c 

OBJS += \
./src/interface/adc/adc_interface.o 

C_DEPS += \
./src/interface/adc/adc_interface.d 


# Each subdirectory must supply rules for building sources it contributes
src/interface/adc/%.o: ../src/interface/adc/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@src/interface/adc/adc_interface.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


