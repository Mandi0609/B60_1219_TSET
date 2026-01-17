################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../HSE/Framework/src/Crypto/HseFrm_Crypto_Aead.c \
../HSE/Framework/src/Crypto/HseFrm_Crypto_Hash.c \
../HSE/Framework/src/Crypto/HseFrm_Crypto_Mac.c \
../HSE/Framework/src/Crypto/HseFrm_Crypto_RsaCipher.c \
../HSE/Framework/src/Crypto/HseFrm_Crypto_Sign.c \
../HSE/Framework/src/Crypto/HseFrm_Crypto_SymCipher.c 

OBJS += \
./HSE/Framework/src/Crypto/HseFrm_Crypto_Aead.o \
./HSE/Framework/src/Crypto/HseFrm_Crypto_Hash.o \
./HSE/Framework/src/Crypto/HseFrm_Crypto_Mac.o \
./HSE/Framework/src/Crypto/HseFrm_Crypto_RsaCipher.o \
./HSE/Framework/src/Crypto/HseFrm_Crypto_Sign.o \
./HSE/Framework/src/Crypto/HseFrm_Crypto_SymCipher.o 

C_DEPS += \
./HSE/Framework/src/Crypto/HseFrm_Crypto_Aead.d \
./HSE/Framework/src/Crypto/HseFrm_Crypto_Hash.d \
./HSE/Framework/src/Crypto/HseFrm_Crypto_Mac.d \
./HSE/Framework/src/Crypto/HseFrm_Crypto_RsaCipher.d \
./HSE/Framework/src/Crypto/HseFrm_Crypto_Sign.d \
./HSE/Framework/src/Crypto/HseFrm_Crypto_SymCipher.d 


# Each subdirectory must supply rules for building sources it contributes
HSE/Framework/src/Crypto/%.o: ../HSE/Framework/src/Crypto/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@HSE/Framework/src/Crypto/HseFrm_Crypto_Aead.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


