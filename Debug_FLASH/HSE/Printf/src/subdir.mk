################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../HSE/Printf/src/printf.c 

OBJS += \
./HSE/Printf/src/printf.o 

C_DEPS += \
./HSE/Printf/src/printf.d 


# Each subdirectory must supply rules for building sources it contributes
HSE/Printf/src/%.o: ../HSE/Printf/src/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@HSE/Printf/src/printf.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


