################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/midware/ble/ble.c 

OBJS += \
./src/midware/ble/ble.o 

C_DEPS += \
./src/midware/ble/ble.d 


# Each subdirectory must supply rules for building sources it contributes
src/midware/ble/%.o: ../src/midware/ble/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@src/midware/ble/ble.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


