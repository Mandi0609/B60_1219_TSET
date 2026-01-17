################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../HSE/Framework/src/Key/HseFrm_Key_DH.c \
../HSE/Framework/src/Key/HseFrm_Key_Derive.c \
../HSE/Framework/src/Key/HseFrm_Key_Export.c \
../HSE/Framework/src/Key/HseFrm_Key_Format.c \
../HSE/Framework/src/Key/HseFrm_Key_Generate.c \
../HSE/Framework/src/Key/HseFrm_Key_Import.c \
../HSE/Framework/src/Key/HseFrm_Key_Utils.c 

OBJS += \
./HSE/Framework/src/Key/HseFrm_Key_DH.o \
./HSE/Framework/src/Key/HseFrm_Key_Derive.o \
./HSE/Framework/src/Key/HseFrm_Key_Export.o \
./HSE/Framework/src/Key/HseFrm_Key_Format.o \
./HSE/Framework/src/Key/HseFrm_Key_Generate.o \
./HSE/Framework/src/Key/HseFrm_Key_Import.o \
./HSE/Framework/src/Key/HseFrm_Key_Utils.o 

C_DEPS += \
./HSE/Framework/src/Key/HseFrm_Key_DH.d \
./HSE/Framework/src/Key/HseFrm_Key_Derive.d \
./HSE/Framework/src/Key/HseFrm_Key_Export.d \
./HSE/Framework/src/Key/HseFrm_Key_Format.d \
./HSE/Framework/src/Key/HseFrm_Key_Generate.d \
./HSE/Framework/src/Key/HseFrm_Key_Import.d \
./HSE/Framework/src/Key/HseFrm_Key_Utils.d 


# Each subdirectory must supply rules for building sources it contributes
HSE/Framework/src/Key/%.o: ../HSE/Framework/src/Key/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@HSE/Framework/src/Key/HseFrm_Key_DH.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


