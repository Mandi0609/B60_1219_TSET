################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../HSE/Framework/src/Random/HseFrm_Random.c 

OBJS += \
./HSE/Framework/src/Random/HseFrm_Random.o 

C_DEPS += \
./HSE/Framework/src/Random/HseFrm_Random.d 


# Each subdirectory must supply rules for building sources it contributes
HSE/Framework/src/Random/%.o: ../HSE/Framework/src/Random/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@HSE/Framework/src/Random/HseFrm_Random.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


