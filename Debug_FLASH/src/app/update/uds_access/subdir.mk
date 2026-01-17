################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/app/update/uds_access/aes.c \
../src/app/update/uds_access/aes_crypto.c \
../src/app/update/uds_access/sha2.c 

OBJS += \
./src/app/update/uds_access/aes.o \
./src/app/update/uds_access/aes_crypto.o \
./src/app/update/uds_access/sha2.o 

C_DEPS += \
./src/app/update/uds_access/aes.d \
./src/app/update/uds_access/aes_crypto.d \
./src/app/update/uds_access/sha2.d 


# Each subdirectory must supply rules for building sources it contributes
src/app/update/uds_access/%.o: ../src/app/update/uds_access/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@src/app/update/uds_access/aes.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


