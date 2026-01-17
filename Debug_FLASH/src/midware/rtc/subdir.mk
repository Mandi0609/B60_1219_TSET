################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/midware/rtc/exrtc.c \
../src/midware/rtc/rtc.c 

OBJS += \
./src/midware/rtc/exrtc.o \
./src/midware/rtc/rtc.o 

C_DEPS += \
./src/midware/rtc/exrtc.d \
./src/midware/rtc/rtc.d 


# Each subdirectory must supply rules for building sources it contributes
src/midware/rtc/%.o: ../src/midware/rtc/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@src/midware/rtc/exrtc.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


