################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/app/battery/battery.c 

OBJS += \
./src/app/battery/battery.o 

C_DEPS += \
./src/app/battery/battery.d 


# Each subdirectory must supply rules for building sources it contributes
src/app/battery/%.o: ../src/app/battery/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@src/app/battery/battery.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


