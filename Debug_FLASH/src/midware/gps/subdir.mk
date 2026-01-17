################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/midware/gps/gps.c 

OBJS += \
./src/midware/gps/gps.o 

C_DEPS += \
./src/midware/gps/gps.d 


# Each subdirectory must supply rules for building sources it contributes
src/midware/gps/%.o: ../src/midware/gps/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@src/midware/gps/gps.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


