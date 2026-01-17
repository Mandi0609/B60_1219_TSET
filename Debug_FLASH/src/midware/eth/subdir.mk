################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/midware/eth/eth.c \
../src/midware/eth/phy.c 

OBJS += \
./src/midware/eth/eth.o \
./src/midware/eth/phy.o 

C_DEPS += \
./src/midware/eth/eth.d \
./src/midware/eth/phy.d 


# Each subdirectory must supply rules for building sources it contributes
src/midware/eth/%.o: ../src/midware/eth/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@src/midware/eth/eth.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


