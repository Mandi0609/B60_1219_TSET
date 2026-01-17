################################################################################
# Automatically-generated file. Do not edit!
################################################################################

-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include stacks/tcpip/lwip/src/netif/ppp/polarssl/subdir.mk
-include stacks/tcpip/lwip/src/netif/ppp/subdir.mk
-include stacks/tcpip/lwip/src/netif/subdir.mk
-include stacks/tcpip/lwip/src/core/ipv6/subdir.mk
-include stacks/tcpip/lwip/src/core/ipv4/subdir.mk
-include stacks/tcpip/lwip/src/core/subdir.mk
-include stacks/tcpip/lwip/src/apps/tftp/subdir.mk
-include stacks/tcpip/lwip/src/apps/sntp/subdir.mk
-include stacks/tcpip/lwip/src/apps/snmp/subdir.mk
-include stacks/tcpip/lwip/src/apps/netbiosns/subdir.mk
-include stacks/tcpip/lwip/src/apps/mqtt/subdir.mk
-include stacks/tcpip/lwip/src/apps/mdns/subdir.mk
-include stacks/tcpip/lwip/src/apps/lwiperf/subdir.mk
-include stacks/tcpip/lwip/src/apps/http/subdir.mk
-include stacks/tcpip/lwip/src/api/subdir.mk
-include stacks/tcpip/code/ports/osif/rtd/subdir.mk
-include stacks/tcpip/code/ports/netif/gmacif/rtd/subdir.mk
-include stacks/tcpip/code/ports/OS/FreeRTOS/subdir.mk
-include stacks/tcpip/code/apps/udpecho_raw/subdir.mk
-include stacks/tcpip/code/apps/udpecho/subdir.mk
-include stacks/tcpip/code/apps/tcpecho_raw/subdir.mk
-include stacks/tcpip/code/apps/tcpecho/subdir.mk
-include stacks/tcpip/code/apps/socket_examples/subdir.mk
-include stacks/tcpip/code/apps/snmp_private_mib/subdir.mk
-include stacks/tcpip/code/apps/shell/subdir.mk
-include stacks/tcpip/code/apps/rtp/subdir.mk
-include stacks/tcpip/code/apps/netio/subdir.mk
-include stacks/tcpip/code/apps/netif_shutdown/subdir.mk
-include stacks/tcpip/code/apps/httpserver/subdir.mk
-include stacks/tcpip/code/apps/chargen/subdir.mk
-include stacks/tcpip/code/apps/ccov/subdir.mk
-include src/midware/wdg/subdir.mk
-include src/midware/uds_new/subdir.mk
-include src/midware/tt/subdir.mk
-include src/midware/rtc/subdir.mk
-include src/midware/pm/subdir.mk
-include src/midware/hse/subdir.mk
-include src/midware/gps/subdir.mk
-include src/midware/funcfg/subdir.mk
-include src/midware/flash/subdir.mk
-include src/midware/fatfs/subdir.mk
-include src/midware/exflash/subdir.mk
-include src/midware/eth/subdir.mk
-include src/midware/ecall/subdir.mk
-include src/midware/dbg/subdir.mk
-include src/midware/cfg/subdir.mk
-include src/midware/can/subdir.mk
-include src/midware/ble/subdir.mk
-include src/midware/adc/subdir.mk
-include src/interface/uart/subdir.mk
-include src/interface/spi/subdir.mk
-include src/interface/rtc/subdir.mk
-include src/interface/gpio/subdir.mk
-include src/interface/canfd/subdir.mk
-include src/interface/adc/subdir.mk
-include src/app/update/uds_access/subdir.mk
-include src/app/update/subdir.mk
-include src/app/tboxcan/subdir.mk
-include src/app/stcm/subdir.mk
-include src/app/powermanage/subdir.mk
-include src/app/log/subdir.mk
-include src/app/event/subdir.mk
-include src/app/ethernet/subdir.mk
-include src/app/bluetooth/subdir.mk
-include src/app/battery/subdir.mk
-include src/app/GPS/subdir.mk
-include src/app/subdir.mk
-include src/subdir.mk
-include generate/src/subdir.mk
-include board/subdir.mk
-include RTD/src/subdir.mk
-include Project_Settings/Startup_Code/subdir.mk
-include HSE/ToolChain/src/subdir.mk
-include HSE/Printf/src/subdir.mk
-include HSE/Porting/src/subdir.mk
-include HSE/Midware/src/KeyMgmt/subdir.mk
-include HSE/Midware/src/Crypto/subdir.mk
-include HSE/Midware/src/Admin/subdir.mk
-include HSE/HseErrLog/src/subdir.mk
-include HSE/Framework/src/Utils/subdir.mk
-include HSE/Framework/src/SecureBoot/subdir.mk
-include HSE/Framework/src/Random/subdir.mk
-include HSE/Framework/src/MonoCnt/subdir.mk
-include HSE/Framework/src/Key/subdir.mk
-include HSE/Framework/src/Crypto/subdir.mk
-include HSE/Framework/src/Admin/subdir.mk
-include HSE/Config/src/subdir.mk
-include FreeRTOS/Source/portable/MemMang/subdir.mk
-include FreeRTOS/Source/portable/GCC/ARM_CM7/r0p1/subdir.mk
-include FreeRTOS/Source/subdir.mk
-include subdir.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
endif

-include ../makefile.defs

# Add inputs and outputs from these tool invocations to the build variables 
SECONDARY_FLASH += \
B60_1219_TSET.bin \

SECONDARY_SIZE += \
B60_1219_TSET.siz \


# All Target
all: B60_1219_TSET.elf secondary-outputs

# Tool invocations
B60_1219_TSET.elf: $(OBJS) D:/Users/Administrator/workspaceS32DS.3.5/B60_1219_TSET/Project_Settings/Linker_Files/linker_flash_s32k314.ld $(USER_OBJS)
	@echo 'Building target: $@'
	@echo 'Invoking: Standard S32DS C Linker'
	arm-none-eabi-gcc -o "B60_1219_TSET.elf" "@B60_1219_TSET.args"  $(USER_OBJS)
	@echo 'Finished building target: $@'
	@echo ' '

B60_1219_TSET.bin: B60_1219_TSET.elf
	@echo 'Invoking: Standard S32DS Create Flash Image'
	arm-none-eabi-objcopy -O binary B60_1219_TSET.elf  "B60_1219_TSET.bin"
	@echo 'Finished building: $@'
	@echo ' '

B60_1219_TSET.siz: B60_1219_TSET.elf
	@echo 'Invoking: Standard S32DS Print Size'
	arm-none-eabi-size --format=berkeley B60_1219_TSET.elf
	@echo 'Finished building: $@'
	@echo ' '

# Other Targets
clean:
	-$(RM) ./*
	-@echo ' '

secondary-outputs: $(SECONDARY_FLASH) $(SECONDARY_SIZE)

.PHONY: all clean dependents

-include ../makefile.targets
