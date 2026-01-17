################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../HSE/Framework/src/Utils/HseFrm_Utils.c 

OBJS += \
./HSE/Framework/src/Utils/HseFrm_Utils.o 

C_DEPS += \
./HSE/Framework/src/Utils/HseFrm_Utils.d 


# Each subdirectory must supply rules for building sources it contributes
HSE/Framework/src/Utils/%.o: ../HSE/Framework/src/Utils/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@HSE/Framework/src/Utils/HseFrm_Utils.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


