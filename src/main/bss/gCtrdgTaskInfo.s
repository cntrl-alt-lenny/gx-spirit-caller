        .bss

; A 0x24-byte task, then the 0x400-byte stack of its thread. CTRDGi_InitTaskThread uses the
; following address as the top of the stack.
        .global gCtrdgTaskInfo
gCtrdgTaskInfo:
        .space 0x424
