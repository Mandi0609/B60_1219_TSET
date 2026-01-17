################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/midware/tt/scm.c 

OBJS += \
./src/midware/tt/scm.o 

C_DEPS += \
./src/midware/tt/scm.d 


# Each subdirectory must supply rules for building sources it contributes
src/midware/tt/%.o: ../src/midware/tt/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@src/midware/tt/scm.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


