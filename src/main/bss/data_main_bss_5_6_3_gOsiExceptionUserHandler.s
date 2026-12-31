        .bss

; The registers at an exception. Only assembly code uses them.
        .global gOsiExceptionContext
gOsiExceptionContext:
        .space 0x80
