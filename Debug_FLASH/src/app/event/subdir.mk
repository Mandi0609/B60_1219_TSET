################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/app/event/event.c 

OBJS += \
./src/app/event/event.o 

C_DEPS += \
./src/app/event/event.d 


# Each subdirectory must supply rules for building sources it contributes
src/app/event/%.o: ../src/app/event/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@src/app/event/event.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


