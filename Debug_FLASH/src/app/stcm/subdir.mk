################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/app/stcm/ecall.c \
../src/app/stcm/ecalltask.c \
../src/app/stcm/mux.c \
../src/app/stcm/mux_public.c \
../src/app/stcm/scmtask.c \
../src/app/stcm/scmup.c \
../src/app/stcm/sreg.c 

OBJS += \
./src/app/stcm/ecall.o \
./src/app/stcm/ecalltask.o \
./src/app/stcm/mux.o \
./src/app/stcm/mux_public.o \
./src/app/stcm/scmtask.o \
./src/app/stcm/scmup.o \
./src/app/stcm/sreg.o 

C_DEPS += \
./src/app/stcm/ecall.d \
./src/app/stcm/ecalltask.d \
./src/app/stcm/mux.d \
./src/app/stcm/mux_public.d \
./src/app/stcm/scmtask.d \
./src/app/stcm/scmup.d \
./src/app/stcm/sreg.d 


# Each subdirectory must supply rules for building sources it contributes
src/app/stcm/%.o: ../src/app/stcm/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@src/app/stcm/ecall.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


