################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../HSE/ToolChain/src/ToolChain_Utils.c 

OBJS += \
./HSE/ToolChain/src/ToolChain_Utils.o 

C_DEPS += \
./HSE/ToolChain/src/ToolChain_Utils.d 


# Each subdirectory must supply rules for building sources it contributes
HSE/ToolChain/src/%.o: ../HSE/ToolChain/src/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@HSE/ToolChain/src/ToolChain_Utils.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


