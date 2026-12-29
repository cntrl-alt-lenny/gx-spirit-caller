        .bss

        .global gOsThreadInfo
gOsThreadInfo:
        .space 0x4
        .global gOsThreadInfo_CurrentThread
gOsThreadInfo_CurrentThread:
        .space 0xc
