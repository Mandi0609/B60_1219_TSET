################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/app/tboxcan/BJEV_B60VS_TCANFD_SBOX_CANFD_V3.5_20250123.c \
../src/app/tboxcan/CANFD_V1.2.1_20240831.c \
../src/app/tboxcan/can_busoff.c \
../src/app/tboxcan/can_mgr.c \
../src/app/tboxcan/can_nm_autosar.c \
../src/app/tboxcan/candbc_set.c \
../src/app/tboxcan/canfdtask.c 

OBJS += \
./src/app/tboxcan/BJEV_B60VS_TCANFD_SBOX_CANFD_V3.5_20250123.o \
./src/app/tboxcan/CANFD_V1.2.1_20240831.o \
./src/app/tboxcan/can_busoff.o \
./src/app/tboxcan/can_mgr.o \
./src/app/tboxcan/can_nm_autosar.o \
./src/app/tboxcan/candbc_set.o \
./src/app/tboxcan/canfdtask.o 

C_DEPS += \
./src/app/tboxcan/BJEV_B60VS_TCANFD_SBOX_CANFD_V3.5_20250123.d \
./src/app/tboxcan/CANFD_V1.2.1_20240831.d \
./src/app/tboxcan/can_busoff.d \
./src/app/tboxcan/can_mgr.d \
./src/app/tboxcan/can_nm_autosar.d \
./src/app/tboxcan/candbc_set.d \
./src/app/tboxcan/canfdtask.d 


# Each subdirectory must supply rules for building sources it contributes
src/app/tboxcan/%.o: ../src/app/tboxcan/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@src/app/tboxcan/BJEV_B60VS_TCANFD_SBOX_CANFD_V3.5_20250123.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


