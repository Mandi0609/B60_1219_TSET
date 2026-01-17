################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../HSE/Midware/src/KeyMgmt/HseMid_KeyMgmt_ConfigKey.c \
../HSE/Midware/src/KeyMgmt/HseMid_KeyMgmt_ExportKey.c \
../HSE/Midware/src/KeyMgmt/HseMid_KeyMgmt_GenerateKey.c \
../HSE/Midware/src/KeyMgmt/HseMid_KeyMgmt_ImportKey.c \
../HSE/Midware/src/KeyMgmt/HseMid_KeyMgmt_Utils.c 

OBJS += \
./HSE/Midware/src/KeyMgmt/HseMid_KeyMgmt_ConfigKey.o \
./HSE/Midware/src/KeyMgmt/HseMid_KeyMgmt_ExportKey.o \
./HSE/Midware/src/KeyMgmt/HseMid_KeyMgmt_GenerateKey.o \
./HSE/Midware/src/KeyMgmt/HseMid_KeyMgmt_ImportKey.o \
./HSE/Midware/src/KeyMgmt/HseMid_KeyMgmt_Utils.o 

C_DEPS += \
./HSE/Midware/src/KeyMgmt/HseMid_KeyMgmt_ConfigKey.d \
./HSE/Midware/src/KeyMgmt/HseMid_KeyMgmt_ExportKey.d \
./HSE/Midware/src/KeyMgmt/HseMid_KeyMgmt_GenerateKey.d \
./HSE/Midware/src/KeyMgmt/HseMid_KeyMgmt_ImportKey.d \
./HSE/Midware/src/KeyMgmt/HseMid_KeyMgmt_Utils.d 


# Each subdirectory must supply rules for building sources it contributes
HSE/Midware/src/KeyMgmt/%.o: ../HSE/Midware/src/KeyMgmt/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@HSE/Midware/src/KeyMgmt/HseMid_KeyMgmt_ConfigKey.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


