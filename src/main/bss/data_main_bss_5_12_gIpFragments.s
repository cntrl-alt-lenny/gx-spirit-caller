        .bss

; Eight unknown bytes after gIpFragments, then the maintenance stack.
; CPS_Startup uses the following address as the top of this 0x800-byte stack.
        .space 0x808
