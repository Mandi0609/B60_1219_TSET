################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/midware/ecall/at.c \
../src/midware/ecall/at_main.c \
../src/midware/ecall/at_queue.c \
../src/midware/ecall/at_task.c \
../src/midware/ecall/pdu_decode.c 

OBJS += \
./src/midware/ecall/at.o \
./src/midware/ecall/at_main.o \
./src/midware/ecall/at_queue.o \
./src/midware/ecall/at_task.o \
./src/midware/ecall/pdu_decode.o 

C_DEPS += \
./src/midware/ecall/at.d \
./src/midware/ecall/at_main.d \
./src/midware/ecall/at_queue.d \
./src/midware/ecall/at_task.d \
./src/midware/ecall/pdu_decode.d 


# Each subdirectory must supply rules for building sources it contributes
src/midware/ecall/%.o: ../src/midware/ecall/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@src/midware/ecall/at.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


