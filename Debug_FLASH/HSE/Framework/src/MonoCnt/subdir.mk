################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../HSE/Framework/src/MonoCnt/HseFrm_MonoCnt.c 

OBJS += \
./HSE/Framework/src/MonoCnt/HseFrm_MonoCnt.o 

C_DEPS += \
./HSE/Framework/src/MonoCnt/HseFrm_MonoCnt.d 


# Each subdirectory must supply rules for building sources it contributes
HSE/Framework/src/MonoCnt/%.o: ../HSE/Framework/src/MonoCnt/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@HSE/Framework/src/MonoCnt/HseFrm_MonoCnt.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


