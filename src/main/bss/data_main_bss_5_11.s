; Cluster A .bss wave 1 — main module residue (after 10-symbol pilot at 0x02102c60).
; Per brief 116. mwasmarm syntax + dsd LCF auto-routing.
;
; 8 .bss symbols, range 0x0219ef10..0x0219ef34.
; split from the original single-TU cluster to carve out matched symbols (fragment 5 of 5, cm-bss-convert-1).
; split from the original cluster to carve out matched symbols (fragment 1 of 8, cm-bss-convert-2).
; split from the original cluster to carve out matched symbols (fragment 4 of 6, cm-bss-convert-3).

        .bss

        .global gCPS_StopMaintenance
gCPS_StopMaintenance:
        .space 0x4
        .global gCpsLinkIsOnFunc
gCpsLinkIsOnFunc:
        .space 0x4
        .global gDhcpLeaseTime
gDhcpLeaseTime:
        .space 0x4
        .global gOwnIpAddress
gOwnIpAddress:
        .space 0x4
        .global gCpsReceiveWaitThread
gCpsReceiveWaitThread:
        .space 0x4
        .global gCPS_ReceiveBuffer
gCPS_ReceiveBuffer:
        .space 0x4
        .global gCpsReceiveBufferSize
gCpsReceiveBufferSize:
        .space 0x4
        .global gOwnMacAddress
gOwnMacAddress:
        .space 0x8
