################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/midware/wdg/wdg.c 

OBJS += \
./src/midware/wdg/wdg.o 

C_DEPS += \
./src/midware/wdg/wdg.d 


# Each subdirectory must supply rules for building sources it contributes
src/midware/wdg/%.o: ../src/midware/wdg/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@src/midware/wdg/wdg.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


