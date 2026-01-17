################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/interface/rtc/rtc_interface.c 

OBJS += \
./src/interface/rtc/rtc_interface.o 

C_DEPS += \
./src/interface/rtc/rtc_interface.d 


# Each subdirectory must supply rules for building sources it contributes
src/interface/rtc/%.o: ../src/interface/rtc/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@src/interface/rtc/rtc_interface.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


