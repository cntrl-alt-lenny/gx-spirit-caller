; Cluster A .bss wave 1 — main module residue (after 10-symbol pilot at 0x02102c60).
; Per brief 116. mwasmarm syntax + dsd LCF auto-routing.
;
; 24 .bss symbols, range 0x0219ed5c..0x0219ef0c.
; split from the original single-TU cluster to carve out matched symbols (fragment 5 of 5, cm-bss-convert-1).
; split from the original cluster to carve out matched symbols (fragment 1 of 8, cm-bss-convert-2).
; split from the original cluster to carve out matched symbols (fragment 3 of 6, cm-bss-convert-3).

        .bss

        .global gSocHostAddressList
gSocHostAddressList:
        .space 0x8
        .global gSocHostEntry
gSocHostEntry:
        .space 0x10
        .global gSocInetNtoaBuffer
gSocInetNtoaBuffer:
        .space 0x10
        .global gSocStartupConfig
gSocStartupConfig:
        .space 0x38
        .global gSocHostEntryName
gSocHostEntryName:
        .space 0x104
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
        .global gCpsNetworkState
gCpsNetworkState:
        .space 0x4
        .global gCpsStartMode
gCpsStartMode:
        .space 0x4
        .global gCpsAlloc
gCpsAlloc:
        .space 0x4
        .global gCpsNotify
gCpsNotify:
        .space 0x4
        .global gSubnetMask
gSubnetMask:
        .space 0x4
        .global gDhcpServerAddress
gDhcpServerAddress:
        .space 0x4
        .global gCpsPollSleepTime
gCpsPollSleepTime:
        .space 0x4
        .global gCpsReceiveWriteOffset
gCpsReceiveWriteOffset:
        .space 0x4
        .global gGatewayIpAddress
gGatewayIpAddress:
        .space 0x4
        .global gCpsReceiveReadOffset
gCpsReceiveReadOffset:
        .space 0x4
        .global gDhcpRequestedIpAddress
gDhcpRequestedIpAddress:
        .space 0x4
        .global gDhcpRetryDelay
gDhcpRetryDelay:
        .space 0x4
        .global gCpsScavengerCallback
gCpsScavengerCallback:
        .space 0x4
