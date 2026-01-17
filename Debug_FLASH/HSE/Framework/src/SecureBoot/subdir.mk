################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../HSE/Framework/src/SecureBoot/HseFrm_SecureBoot_Cr.c \
../HSE/Framework/src/SecureBoot/HseFrm_SecureBoot_Smr.c 

OBJS += \
./HSE/Framework/src/SecureBoot/HseFrm_SecureBoot_Cr.o \
./HSE/Framework/src/SecureBoot/HseFrm_SecureBoot_Smr.o 

C_DEPS += \
./HSE/Framework/src/SecureBoot/HseFrm_SecureBoot_Cr.d \
./HSE/Framework/src/SecureBoot/HseFrm_SecureBoot_Smr.d 


# Each subdirectory must supply rules for building sources it contributes
HSE/Framework/src/SecureBoot/%.o: ../HSE/Framework/src/SecureBoot/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@HSE/Framework/src/SecureBoot/HseFrm_SecureBoot_Cr.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


