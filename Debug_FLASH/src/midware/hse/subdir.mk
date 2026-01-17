################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/midware/hse/HseTest.c 

OBJS += \
./src/midware/hse/HseTest.o 

C_DEPS += \
./src/midware/hse/HseTest.d 


# Each subdirectory must supply rules for building sources it contributes
src/midware/hse/%.o: ../src/midware/hse/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@src/midware/hse/HseTest.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


