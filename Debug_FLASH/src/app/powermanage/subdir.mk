################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/app/powermanage/pmtask.c \
../src/app/powermanage/powermanage.c 

OBJS += \
./src/app/powermanage/pmtask.o \
./src/app/powermanage/powermanage.o 

C_DEPS += \
./src/app/powermanage/pmtask.d \
./src/app/powermanage/powermanage.d 


# Each subdirectory must supply rules for building sources it contributes
src/app/powermanage/%.o: ../src/app/powermanage/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@src/app/powermanage/pmtask.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


