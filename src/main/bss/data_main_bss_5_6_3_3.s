        .bss

        .global gOsiResetInitDone
gOsiResetInitDone:
        .space 0x4
        .global gOsiResetReady
gOsiResetReady:
        .space 0x4
        .global gOsVramLockedBanks
gOsVramLockedBanks:
        .space 0x4
        .global gOsiVramBankOwners
gOsiVramBankOwners:
        .space 0x14
