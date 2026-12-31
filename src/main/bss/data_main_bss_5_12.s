        .bss

; Unknown bytes between gCpsRandom and the header.
        .space 0x22
        .global gCpsTcpipThreadTcpHeader
gCpsTcpipThreadTcpHeader:
        .space 0x1a
