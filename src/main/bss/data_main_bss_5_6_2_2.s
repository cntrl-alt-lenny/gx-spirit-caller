; Cluster A .bss wave 1 — main module residue (after 10-symbol pilot at 0x02102c60).
; Per brief 116. mwasmarm syntax + dsd LCF auto-routing.
;
; 19 .bss symbols, range 0x021a8390..0x021a8b00.
; split from the original single-TU cluster to carve out matched symbols (fragment 5 of 5, cm-bss-convert-1).
; split from the original cluster to carve out matched symbols (fragment 6 of 8, cm-bss-convert-2).
; split from the original cluster to carve out matched symbols (fragment 2 of 2, cm-bss-convert-5).
; split from the original cluster to carve out matched symbols (fragment 2 of 2, cm-bss-convert-9).

        .bss

        .global gTpInitialized
gTpInitialized:
        .space 0x4
        .global gTpWork
gTpWork:
        .space 0x18
        .global gTpCalibration
gTpCalibration:
        .space 0x20
        .global gPmInitialised
gPmInitialised:
        .space 0x4
        .global gPMi_SleepStartReceived
gPMi_SleepStartReceived:
        .space 0x4
        .global data_021a83d4
data_021a83d4:
        .space 0x4
        .global gPmSleepCallbackList
gPmSleepCallbackList:
        .space 0x4
        .global gPmLcdOffFrame
gPmLcdOffFrame:
        .space 0x4
        .global gPmWakeCallbackList
gPmWakeCallbackList:
        .space 0x4
        .global gPmiWork
gPmiWork:
        .space 0x10
        .global gPmiMutex
gPmiMutex:
        .space 0x18
        .global gPMi_RegisterReadRequests
gPMi_RegisterReadRequests:
        .space 0x4
        .global data_021a8410
data_021a8410:
        .space 0x24
        .global gRtcInitDone
gRtcInitDone:
        .space 0x4
        .global gRtcState
gRtcState:
        .space 0x24
        .global gCardEnabled
gCardEnabled:
        .space 0x4
        .global gCardRequest
gCardRequest:
        .space 0x60
        .global gCartridgeState
gCartridgeState:
        .space 0x620
        .global gCartridgeRomOffset
gCartridgeRomOffset:
        .space 0x20
