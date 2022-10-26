cmake_minimum_required(VERSION 3.15.3)

# Optional: print out extra messages to see what is going on. Comment it to have less verbose messages
set(CMAKE_VERBOSE_MAKEFILE ON)

# Path to toolchain file. This one has to be before 'project()' below
set(CMAKE_TOOLCHAIN_FILE ${CMAKE_SOURCE_DIR}/arm-none-eabi-gcc.cmake)

# Setup project, output and linker file
project(Project LANGUAGES C CXX)

set(CMAKE_BUILD_TYPE "Debug")
set(EXECUTABLE ${PROJECT_NAME}.elf)
set(LINKER_FILE ${CMAKE_SOURCE_DIR}/sam0/utils/linker_scripts/samd10/gcc/samd10d14am_flash.ld)

#set(COMPILER_CLASSB_FLASH_END_ADDRES 0xFBF0) #64k
#set(COMPILER_CLASSB_FLASH_END_ADDRES 0x7BF0) #32k
set(COMPILER_CLASSB_FLASH_END_ADDRES 0x3BF0)  #16k

# Optional: issue a message to be sure it uses the correct toolchain file.
message(STATUS "CMAKE_TOOLCHAIN_FILE is: ${CMAKE_TOOLCHAIN_FILE}")

# List of source files
set(SRC_FILES        
        "src/main.c"
        "src/quasi_controller.c"
        "common/utils/interrupt/interrupt_sam_nvic.c"
        "common/boards/user_board/init.c"
        #"common/services/serial/usart_serial.c"
        "sam0/drivers/sercom/usart/usart.c"
        "sam0/drivers/sercom/usart/usart_interrupt.c"
        "sam0/drivers/sercom/sercom.c"
        "sam0/drivers/sercom/sercom_interrupt.c" 
        "sam0/drivers/port/port.c"
        "sam0/drivers/adc/adc_sam_d_r_h/adc.c"
        "sam0/drivers/adc/adc_sam_d_r_h/adc_callback.c"
        "sam0/drivers/extint/extint_sam_d_r_h/extint.c"
        "sam0/drivers/extint/extint_callback.c"    
        "sam0/drivers/tc/tc_sam_d_r_h/tc.c"    
        "sam0/drivers/tc/tc_interrupt.c"    
        "sam0/drivers/tcc/tcc.c"    
        "sam0/drivers/tcc/tcc_callback.c"    
        #"sam0/drivers/system/system_sam_b.c"
        "sam0/drivers/wdt/wdt.c"
        #"sam0/drivers/uart/uart.c"
        "sam0/drivers/system/clock/clock_samd09_d10_d11/clock.c"
        "sam0/drivers/system/clock/clock_samd09_d10_d11/gclk.c"
        "sam0/drivers/system/interrupt/system_interrupt.c"
        "sam0/drivers/system/pinmux/pinmux.c"
        "sam0/drivers/system/system.c"
        "sam0/drivers/events/events_sam_d_r_h/events.c"
        "sam0/utils/cmsis/samd10/source/gcc/startup_samd10.c"
        "sam0/utils/cmsis/samd10/source/system_samd10.c"
        "sam0/utils/syscalls/gcc/syscalls.c"        
        "thirdparty/modbus/lib_modbus.c"
        "thirdparty/modbus/hw_modbus.c"
        "thirdparty/modbus/modbus/rtu/mbcrc.c"
        "thirdparty/modbus/modbus/rtu/mbrtu.c"
        "thirdparty/modbus/port/portevent.c"
        "thirdparty/modbus/port/portserial.c"
        "thirdparty/modbus/port/porttimer.c"
        "thirdparty/modbus/port/portother.c"
        "thirdparty/modbus/modbus/mb.c"
        "thirdparty/modbus/modbus/functions/mbutils.c"        
        "thirdparty/modbus/modbus/functions/mbfuncholding.c"
        "thirdparty/modbus/modbus/functions/mbfuncinput.c"        
        "thirdparty/modbus/modbus/functions/mbfunccoils.c"        
        "thirdparty/modbus/modbus/functions/mbfuncother.c"              
        )

# Build the executable based on the source files
add_executable(${EXECUTABLE} ${SRC_FILES})

# List of compiler defines, prefix with -D compiler option
target_compile_definitions(${EXECUTABLE} PRIVATE
                -D ARM_MATH_CM0PLUS=true
                -D BOARD=USER_BOARD
                -D __SAMD10D14AS__
                -D WDT_CALLBACK_MODE=false
                -D ADC_CALLBACK_MODE=true
                -D USART_CALLBACK_MODE=true
                -D EXTINT_CALLBACK_MODE=true
                -D TCC_ASYNC=true
                -D TC_ASYNC=true
                -D EVENTS_INTERRUPT_HOOKS_MODE=true
		-DCOMPILER_CLASSB_FLASH_END_ADDRES=${COMPILER_CLASSB_FLASH_END_ADDRES}   		
        )

# List of includ directories
target_include_directories(${EXECUTABLE} PRIVATE
        "inc"
        "common/boards"
        "common/services/serial"
        #"common/services/serial/sam0_usart"
        "common/boards/user_board"
        "common/boards/user_board/board_config"
        "common/utils"
        "common/utils/stdio"
        "sam0/drivers/wdt"
        #"sam0/drivers/uart"
        "sam0/drivers/sercom"
        "sam0/drivers/sercom/usart"
        "sam0/drivers/port"
        "sam0/drivers/system"
        "sam0/drivers/system/clock"
        "sam0/drivers/system/clock/clock_samd09_d10_d11"
        "sam0/drivers/system/interrupt"
        "sam0/drivers/system/interrupt/system_interrupt_samd10_d11"
        "sam0/drivers/system/pinmux"
        "sam0/drivers/system/power"
        "sam0/drivers/system/power/power_sam_d_r_h"
        "sam0/drivers/system/reset"
        "sam0/drivers/system/reset/reset_sam_d_r_h"
        "sam0/drivers/adc/adc_sam_d_r_h"
        "sam0/drivers/adc"
        "sam0/drivers/extint"        
        "sam0/drivers/extint/module_config"        
        "sam0/drivers/tc"
        "sam0/drivers/tcc"
        "sam0/drivers/events"
        "sam0/utils"
        "sam0/utils/stdio/stdio_serial"
        "sam0/utils/cmsis/samd10/include"
        "sam0/utils/cmsis/samd10/source"
        "sam0/utils/header_files"
        "sam0/utils/preprocessor"
        #"sam0/utils/stdio/stdio_serial"
        "thirdparty/CMSIS/Include"
        "thirdparty/modbus/include"
        "thirdparty/modbus/port"
        "thirdparty/modbus/rtu"
        "thirdparty/modbus"
        )

# Compiler options
target_compile_options(${EXECUTABLE} PRIVATE
        -mcpu=cortex-m0plus
        -mthumb
        -O1
        -g3 -MD -MP -MQ  
        -Wall -Wstrict-prototypes -Wmissing-prototypes -Wpointer-arith -std=gnu99 
        -fno-strict-aliasing -ffunction-sections -fdata-sections -Wchar-subscripts -Wcomment -Wformat=2 -Wimplicit-int -Wmain 
        -Wparentheses -Wsequence-point -Wreturn-type -Wswitch -Wtrigraphs -Wunused -Wuninitialized -Wunknown-pragmas -Wfloat-equal 
        -Wundef -Wshadow -Wbad-function-cast -Wwrite-strings -Wsign-compare -Waggregate-return -Wmissing-declarations -Wformat 
        -Wmissing-format-attribute -Wno-deprecated-declarations -Wpacked -Wredundant-decls 
        -Wnested-externs -Wlong-long -Wunreachable-code -Wcast-align --param max-inline-insns-single=500 -Dprintf=iprintf     
        -Werror-implicit-function-declaration 
        )                

# Linker options
target_link_options(${EXECUTABLE} PRIVATE
        -T${LINKER_FILE}
        -mcpu=cortex-m0plus
        -mthumb
        ##-mfpu=none
        ##-mfloat-abi=none
        -specs=nano.specs
        -lc
        -lm
        -Wl,--gc-sections
        -Wl,-Map=${PROJECT_NAME}.map,--cref
        -Wl,--entry=Reset_Handler
        -Xlinker -print-memory-usage -Xlinker
        )

# Optional: Print executable size as part of the post build process
add_custom_command(TARGET ${EXECUTABLE}
        POST_BUILD
        COMMAND ${CMAKE_SIZE_UTIL} ${EXECUTABLE})

# Optional: Create hex, bin and S-Record files after the build
add_custom_command(TARGET ${EXECUTABLE}
        POST_BUILD
        COMMAND ${CMAKE_OBJCOPY} -O srec --srec-len=64 ${EXECUTABLE} ${PROJECT_NAME}.s19
        COMMAND ${CMAKE_OBJCOPY} -O ihex ${EXECUTABLE} ${PROJECT_NAME}.hex
        COMMAND ${CMAKE_OBJCOPY} -O binary ${EXECUTABLE} ${PROJECT_NAME}.bin
        COMMAND ../Output/srec_cat.exe ${PROJECT_NAME}.hex -intel -crop 0 ${COMPILER_CLASSB_FLASH_END_ADDRES} 
        -fill 0xFF 0x0 ${COMPILER_CLASSB_FLASH_END_ADDRES} -crc16-l-e ${COMPILER_CLASSB_FLASH_END_ADDRES} 
        -o ../Output/Project.hex -intel -address-length=2)
        