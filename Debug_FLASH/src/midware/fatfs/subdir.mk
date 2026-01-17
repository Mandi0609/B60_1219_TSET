################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/midware/fatfs/diskio.c \
../src/midware/fatfs/ff.c \
../src/midware/fatfs/ffsystem.c \
../src/midware/fatfs/ffunicode.c 

OBJS += \
./src/midware/fatfs/diskio.o \
./src/midware/fatfs/ff.o \
./src/midware/fatfs/ffsystem.o \
./src/midware/fatfs/ffunicode.o 

C_DEPS += \
./src/midware/fatfs/diskio.d \
./src/midware/fatfs/ff.d \
./src/midware/fatfs/ffsystem.d \
./src/midware/fatfs/ffunicode.d 


# Each subdirectory must supply rules for building sources it contributes
src/midware/fatfs/%.o: ../src/midware/fatfs/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@src/midware/fatfs/diskio.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


