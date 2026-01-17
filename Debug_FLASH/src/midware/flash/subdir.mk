################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/midware/flash/flash.c 

OBJS += \
./src/midware/flash/flash.o 

C_DEPS += \
./src/midware/flash/flash.d 


# Each subdirectory must supply rules for building sources it contributes
src/midware/flash/%.o: ../src/midware/flash/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@src/midware/flash/flash.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


