################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/midware/can/can.c 

OBJS += \
./src/midware/can/can.o 

C_DEPS += \
./src/midware/can/can.d 


# Each subdirectory must supply rules for building sources it contributes
src/midware/can/%.o: ../src/midware/can/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@src/midware/can/can.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


