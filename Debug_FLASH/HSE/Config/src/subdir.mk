################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../HSE/Config/src/HseCfg_KeyList_Template.c \
../HSE/Config/src/HseCfg_KeyVal_Template.c \
../HSE/Config/src/HseCfg_Porting_Template.c 

OBJS += \
./HSE/Config/src/HseCfg_KeyList_Template.o \
./HSE/Config/src/HseCfg_KeyVal_Template.o \
./HSE/Config/src/HseCfg_Porting_Template.o 

C_DEPS += \
./HSE/Config/src/HseCfg_KeyList_Template.d \
./HSE/Config/src/HseCfg_KeyVal_Template.d \
./HSE/Config/src/HseCfg_Porting_Template.d 


# Each subdirectory must supply rules for building sources it contributes
HSE/Config/src/%.o: ../HSE/Config/src/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@HSE/Config/src/HseCfg_KeyList_Template.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


