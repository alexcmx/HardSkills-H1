cmake_minimum_required(VERSION 3.20)
set(CMAKE_TOOLCHAIN_FILE "${CMAKE_CURRENT_SOURCE_DIR}/cmake/arm-none-eabi.cmake" CACHE FILEPATH "ARM toolchain")
project(nucleo_f303re_freertos C ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(K ${CMAKE_CURRENT_SOURCE_DIR}/vendor/FreeRTOS-Kernel)
set(D ${CMAKE_CURRENT_SOURCE_DIR}/vendor/cmsis-device-f3)
add_executable(firmware src/main.c
 ${D}/Source/Templates/system_stm32f3xx.c
 ${D}/Source/Templates/gcc/startup_stm32f303xe.s
 ${K}/tasks.c ${K}/queue.c ${K}/list.c ${K}/timers.c ${K}/event_groups.c ${K}/stream_buffer.c
 ${K}/portable/GCC/ARM_CM4F/port.c ${K}/portable/MemMang/heap_4.c)

# Cusom folders
target_sources(firmware PRIVATE src/generator/generator.c)
target_sources(firmware PRIVATE src/consumer/consumer.c)
target_sources(firmware PRIVATE src/statistic/statistic.c)
target_include_directories(firmware PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src/generator)
target_include_directories(firmware PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src/consumer)
target_include_directories(firmware PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src/common)
target_include_directories(firmware PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src/statistic)
target_include_directories(firmware PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)


set_target_properties(firmware PROPERTIES SUFFIX .elf)
target_include_directories(firmware PRIVATE include ${D}/Include vendor/CMSIS_5/CMSIS/Core/Include ${K}/include ${K}/portable/GCC/ARM_CM4F)
target_compile_definitions(firmware PRIVATE STM32F303xE)
target_compile_options(firmware PRIVATE -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard -Og -g3 -ffunction-sections -fdata-sections -Wall -Wextra)
target_link_options(firmware PRIVATE -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard --specs=nano.specs --specs=nosys.specs -T${CMAKE_CURRENT_SOURCE_DIR}/STM32F303RE.ld -Wl,--gc-sections -Wl,-Map=${CMAKE_CURRENT_BINARY_DIR}/firmware.map -Wl,--print-memory-usage)
set_property(TARGET firmware APPEND PROPERTY LINK_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/STM32F303RE.ld)
add_custom_command(TARGET firmware POST_BUILD COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:firmware> ${CMAKE_CURRENT_BINARY_DIR}/firmware.bin COMMAND ${CMAKE_OBJCOPY} -O ihex $<TARGET_FILE:firmware> ${CMAKE_CURRENT_BINARY_DIR}/firmware.hex COMMAND ${CMAKE_SIZE} $<TARGET_FILE:firmware>)
find_program(OPENOCD openocd)
if(OPENOCD)
 add_custom_target(flash COMMAND ${OPENOCD} -f ${CMAKE_CURRENT_SOURCE_DIR}/openocd.cfg -c "program $<TARGET_FILE:firmware> verify reset exit" DEPENDS firmware USES_TERMINAL)
 add_custom_target(debug-server COMMAND ${OPENOCD} -f ${CMAKE_CURRENT_SOURCE_DIR}/openocd.cfg USES_TERMINAL)
endif()
