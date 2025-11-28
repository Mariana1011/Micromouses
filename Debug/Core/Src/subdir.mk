################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/adc_custom.c \
../Core/Src/ir.c \
../Core/Src/main.c \
../Core/Src/motordc.c \
../Core/Src/movimiento.c \
../Core/Src/odometria.c \
../Core/Src/speedcontrol.c \
../Core/Src/stm32f4xx_hal_msp.c \
../Core/Src/stm32f4xx_it.c \
../Core/Src/syscalls.c \
../Core/Src/sysmem.c \
../Core/Src/system_stm32f4xx.c \
../Core/Src/trapezoidal.c \
../Core/Src/usb.c 

OBJS += \
./Core/Src/adc_custom.o \
./Core/Src/ir.o \
./Core/Src/main.o \
./Core/Src/motordc.o \
./Core/Src/movimiento.o \
./Core/Src/odometria.o \
./Core/Src/speedcontrol.o \
./Core/Src/stm32f4xx_hal_msp.o \
./Core/Src/stm32f4xx_it.o \
./Core/Src/syscalls.o \
./Core/Src/sysmem.o \
./Core/Src/system_stm32f4xx.o \
./Core/Src/trapezoidal.o \
./Core/Src/usb.o 

C_DEPS += \
./Core/Src/adc_custom.d \
./Core/Src/ir.d \
./Core/Src/main.d \
./Core/Src/motordc.d \
./Core/Src/movimiento.d \
./Core/Src/odometria.d \
./Core/Src/speedcontrol.d \
./Core/Src/stm32f4xx_hal_msp.d \
./Core/Src/stm32f4xx_it.d \
./Core/Src/syscalls.d \
./Core/Src/sysmem.d \
./Core/Src/system_stm32f4xx.d \
./Core/Src/trapezoidal.d \
./Core/Src/usb.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/%.o Core/Src/%.su Core/Src/%.cyclo: ../Core/Src/%.c Core/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F411xE -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../USB_DEVICE/App -I../USB_DEVICE/Target -I../Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I../Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src

clean-Core-2f-Src:
	-$(RM) ./Core/Src/adc_custom.cyclo ./Core/Src/adc_custom.d ./Core/Src/adc_custom.o ./Core/Src/adc_custom.su ./Core/Src/ir.cyclo ./Core/Src/ir.d ./Core/Src/ir.o ./Core/Src/ir.su ./Core/Src/main.cyclo ./Core/Src/main.d ./Core/Src/main.o ./Core/Src/main.su ./Core/Src/motordc.cyclo ./Core/Src/motordc.d ./Core/Src/motordc.o ./Core/Src/motordc.su ./Core/Src/movimiento.cyclo ./Core/Src/movimiento.d ./Core/Src/movimiento.o ./Core/Src/movimiento.su ./Core/Src/odometria.cyclo ./Core/Src/odometria.d ./Core/Src/odometria.o ./Core/Src/odometria.su ./Core/Src/speedcontrol.cyclo ./Core/Src/speedcontrol.d ./Core/Src/speedcontrol.o ./Core/Src/speedcontrol.su ./Core/Src/stm32f4xx_hal_msp.cyclo ./Core/Src/stm32f4xx_hal_msp.d ./Core/Src/stm32f4xx_hal_msp.o ./Core/Src/stm32f4xx_hal_msp.su ./Core/Src/stm32f4xx_it.cyclo ./Core/Src/stm32f4xx_it.d ./Core/Src/stm32f4xx_it.o ./Core/Src/stm32f4xx_it.su ./Core/Src/syscalls.cyclo ./Core/Src/syscalls.d ./Core/Src/syscalls.o ./Core/Src/syscalls.su ./Core/Src/sysmem.cyclo ./Core/Src/sysmem.d ./Core/Src/sysmem.o ./Core/Src/sysmem.su ./Core/Src/system_stm32f4xx.cyclo ./Core/Src/system_stm32f4xx.d ./Core/Src/system_stm32f4xx.o ./Core/Src/system_stm32f4xx.su ./Core/Src/trapezoidal.cyclo ./Core/Src/trapezoidal.d ./Core/Src/trapezoidal.o ./Core/Src/trapezoidal.su ./Core/Src/usb.cyclo ./Core/Src/usb.d ./Core/Src/usb.o ./Core/Src/usb.su

.PHONY: clean-Core-2f-Src

