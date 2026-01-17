################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../HSE/Midware/src/Crypto/HseMid_Crypto_Auth.c \
../HSE/Midware/src/Crypto/HseMid_Crypto_Cipher.c \
../HSE/Midware/src/Crypto/HseMid_Crypto_Utils.c 

OBJS += \
./HSE/Midware/src/Crypto/HseMid_Crypto_Auth.o \
./HSE/Midware/src/Crypto/HseMid_Crypto_Cipher.o \
./HSE/Midware/src/Crypto/HseMid_Crypto_Utils.o 

C_DEPS += \
./HSE/Midware/src/Crypto/HseMid_Crypto_Auth.d \
./HSE/Midware/src/Crypto/HseMid_Crypto_Cipher.d \
./HSE/Midware/src/Crypto/HseMid_Crypto_Utils.d 


# Each subdirectory must supply rules for building sources it contributes
HSE/Midware/src/Crypto/%.o: ../HSE/Midware/src/Crypto/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@HSE/Midware/src/Crypto/HseMid_Crypto_Auth.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


