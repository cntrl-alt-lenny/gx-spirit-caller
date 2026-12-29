        .bss

; Eight 0x38-byte fragment records, eight unknown bytes, then the maintenance stack.
; CPS_Startup uses the following address as the top of this 0x800-byte stack.
        .global gIpFragments
gIpFragments:
        .space 0x9c8
