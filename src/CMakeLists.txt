# idf_component_register is the specific ESP-IDF command to build a piece of code.
idf_component_register(
    # SRCS (Sources): You must list every single .c file here. 
    # If you add a "motor_control.c" later, you MUST type it in this list, 
    # otherwise the compiler will completely ignore it.
    SRCS "main.c"

    # INCLUDE_DIRS: This tells the compiler where to look when you type 
    # #include "ntc_driver.h". We tell it to go up one folder and look in "include".
    INCLUDE_DIRS "../include"
)