################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/app/log/log.c \
../src/app/log/shelltask.c 

OBJS += \
./src/app/log/log.o \
./src/app/log/shelltask.o 

C_DEPS += \
./src/app/log/log.d \
./src/app/log/shelltask.d 


# Each subdirectory must supply rules for building sources it contributes
src/app/log/%.o: ../src/app/log/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@src/app/log/log.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


