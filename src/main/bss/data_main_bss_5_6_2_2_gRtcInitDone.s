        .bss

        .global gRtcInitDone
gRtcInitDone:
        .space 0x4
        .global gRtcState
gRtcState:
        .space 0x24
