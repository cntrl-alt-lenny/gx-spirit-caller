        .bss

; Eight unknown bytes after gIpFragments.
        .global data_0219f6f8
data_0219f6f8:
        .space 0x8

; CPS_Startup uses the address after it as the top of this stack.
        .global gCpsMaintenanceStack
gCpsMaintenanceStack:
        .space 0x800
