        .bss

; The 0x400-byte stack of the thread that runs gCtrdgTaskInfo. It has no label:
; CTRDGi_InitTaskThread uses the following address as the top of the stack.
        .space 0x400
