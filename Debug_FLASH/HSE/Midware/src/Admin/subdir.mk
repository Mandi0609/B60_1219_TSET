################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../HSE/Midware/src/Admin/HseMid_Admin_Attr.c 

OBJS += \
./HSE/Midware/src/Admin/HseMid_Admin_Attr.o 

C_DEPS += \
./HSE/Midware/src/Admin/HseMid_Admin_Attr.d 


# Each subdirectory must supply rules for building sources it contributes
HSE/Midware/src/Admin/%.o: ../HSE/Midware/src/Admin/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@HSE/Midware/src/Admin/HseMid_Admin_Attr.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


