        .bss

        .global gOsVAlarmAvailable
gOsVAlarmAvailable:
        .space 0x4
        .global data_021a66e0
data_021a66e0:
        .space 0x4
        .global data_021a66e4
data_021a66e4:
        .space 0x4
        .global data_021a66e8
data_021a66e8:
        .space 0x8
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
