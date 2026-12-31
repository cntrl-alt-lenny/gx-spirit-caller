        .bss

; The 0x400-byte stack of the thread that runs CTRDGi_TaskThread.
; CTRDGi_InitTaskThread uses the following address as the top of the stack.
        .global gCtrdgTaskStack
gCtrdgTaskStack:
        .space 0x400
