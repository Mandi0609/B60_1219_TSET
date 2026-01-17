################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/interface/spi/spi_interface.c 

OBJS += \
./src/interface/spi/spi_interface.o 

C_DEPS += \
./src/interface/spi/spi_interface.d 


# Each subdirectory must supply rules for building sources it contributes
src/interface/spi/%.o: ../src/interface/spi/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@src/interface/spi/spi_interface.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


