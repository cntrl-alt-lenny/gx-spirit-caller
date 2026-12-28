; .bss from 0x021a82b0 to 0x021a8a20: objects that no C file defines yet.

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
        .global data_021a82f4
data_021a82f4:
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
        .global data_021a8330
data_021a8330:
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
