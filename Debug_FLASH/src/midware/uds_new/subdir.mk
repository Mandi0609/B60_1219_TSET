################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/midware/uds_new/uds_a.c \
../src/midware/uds_new/uds_e.c \
../src/midware/uds_new/uds_l.c \
../src/midware/uds_new/uds_n.c \
../src/midware/uds_new/uds_queue.c \
../src/midware/uds_new/uds_s.c \
../src/midware/uds_new/uds_timer.c 

OBJS += \
./src/midware/uds_new/uds_a.o \
./src/midware/uds_new/uds_e.o \
./src/midware/uds_new/uds_l.o \
./src/midware/uds_new/uds_n.o \
./src/midware/uds_new/uds_queue.o \
./src/midware/uds_new/uds_s.o \
./src/midware/uds_new/uds_timer.o 

C_DEPS += \
./src/midware/uds_new/uds_a.d \
./src/midware/uds_new/uds_e.d \
./src/midware/uds_new/uds_l.d \
./src/midware/uds_new/uds_n.d \
./src/midware/uds_new/uds_queue.d \
./src/midware/uds_new/uds_s.d \
./src/midware/uds_new/uds_timer.d 


# Each subdirectory must supply rules for building sources it contributes
src/midware/uds_new/%.o: ../src/midware/uds_new/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@src/midware/uds_new/uds_a.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


