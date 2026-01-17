################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/app/GPS/gnsstask.c 

OBJS += \
./src/app/GPS/gnsstask.o 

C_DEPS += \
./src/app/GPS/gnsstask.d 


# Each subdirectory must supply rules for building sources it contributes
src/app/GPS/%.o: ../src/app/GPS/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@src/app/GPS/gnsstask.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


