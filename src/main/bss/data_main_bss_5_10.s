        .bss

; Single bytes and halfwords, 4 bytes apart. Small variables in C lie closer together here.
        .global gCpsSendFailed
gCpsSendFailed:
        .space 0x4
        .global gCpsIpConflict
gCpsIpConflict:
        .space 0x4
        .global gCpsMss
gCpsMss:
        .space 0x4
        .global gCpsPingSequence
gCpsPingSequence:
        .space 0x4
        .global gCpsIpPacketId
gCpsIpPacketId:
        .space 0x4
        .global gCpsLastLocalPort
gCpsLastLocalPort:
        .space 0x4
