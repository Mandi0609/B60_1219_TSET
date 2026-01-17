################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/app/ethernet/eth_protocol.c \
../src/app/ethernet/lwiptask.c 

OBJS += \
./src/app/ethernet/eth_protocol.o \
./src/app/ethernet/lwiptask.o 

C_DEPS += \
./src/app/ethernet/eth_protocol.d \
./src/app/ethernet/lwiptask.d 


# Each subdirectory must supply rules for building sources it contributes
src/app/ethernet/%.o: ../src/app/ethernet/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@src/app/ethernet/eth_protocol.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


