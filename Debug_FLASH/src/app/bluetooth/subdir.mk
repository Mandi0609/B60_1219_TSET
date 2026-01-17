################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/app/bluetooth/ble_protocol.c \
../src/app/bluetooth/bttask.c 

OBJS += \
./src/app/bluetooth/ble_protocol.o \
./src/app/bluetooth/bttask.o 

C_DEPS += \
./src/app/bluetooth/ble_protocol.d \
./src/app/bluetooth/bttask.d 


# Each subdirectory must supply rules for building sources it contributes
src/app/bluetooth/%.o: ../src/app/bluetooth/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@src/app/bluetooth/ble_protocol.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


