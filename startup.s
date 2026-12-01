        AREA    RESET, DATA, READONLY
        EXPORT  __Vectors

__Vectors
        DCD     0x30004000
        DCD     Reset_Handler

        AREA    |.text.Reset_Handler|, CODE, READONLY
        THUMB
        EXPORT  Reset_Handler
        IMPORT  hello_main

Reset_Handler
        LDR     sp, =0x30004000
        BL      hello_main
stop
        B       stop
        END
