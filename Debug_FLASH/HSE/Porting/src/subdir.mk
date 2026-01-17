################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../HSE/Porting/src/HsePort.c \
../HSE/Porting/src/HsePort_Flash.c \
../HSE/Porting/src/HsePort_Mem.c \
../HSE/Porting/src/HsePort_Mu.c \
../HSE/Porting/src/HsePort_Mutex.c \
../HSE/Porting/src/HsePort_Utest.c 

OBJS += \
./HSE/Porting/src/HsePort.o \
./HSE/Porting/src/HsePort_Flash.o \
./HSE/Porting/src/HsePort_Mem.o \
./HSE/Porting/src/HsePort_Mu.o \
./HSE/Porting/src/HsePort_Mutex.o \
./HSE/Porting/src/HsePort_Utest.o 

C_DEPS += \
./HSE/Porting/src/HsePort.d \
./HSE/Porting/src/HsePort_Flash.d \
./HSE/Porting/src/HsePort_Mem.d \
./HSE/Porting/src/HsePort_Mu.d \
./HSE/Porting/src/HsePort_Mutex.d \
./HSE/Porting/src/HsePort_Utest.d 


# Each subdirectory must supply rules for building sources it contributes
HSE/Porting/src/%.o: ../HSE/Porting/src/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@HSE/Porting/src/HsePort.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


