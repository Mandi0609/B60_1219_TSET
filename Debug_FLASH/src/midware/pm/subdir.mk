################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/midware/pm/power.c 

OBJS += \
./src/midware/pm/power.o 

C_DEPS += \
./src/midware/pm/power.d 


# Each subdirectory must supply rules for building sources it contributes
src/midware/pm/%.o: ../src/midware/pm/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@src/midware/pm/power.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


