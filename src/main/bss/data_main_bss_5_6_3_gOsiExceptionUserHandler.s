        .bss

        .global gOsiExceptionUserHandler
gOsiExceptionUserHandler:
        .space 0x4
        .global gOsiExceptionUserHandlerArg
gOsiExceptionUserHandlerArg:
        .space 0x4
        .global gOsPreviousExceptionHandler
gOsPreviousExceptionHandler:
        .space 0x4
        .global gOsiExceptionContext
gOsiExceptionContext:
        .space 0x80
        .global gOsReservedTimers
gOsReservedTimers:
        .space 0x4
        .global gOSi_IsTickInitialised
gOSi_IsTickInitialised:
        .space 0x4
