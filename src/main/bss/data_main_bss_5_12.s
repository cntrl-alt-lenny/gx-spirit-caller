; Cluster A .bss wave 1 — main module residue (after 10-symbol pilot at 0x02102c60).
; Per brief 116. mwasmarm syntax + dsd LCF auto-routing.
;
; 17 .bss symbols, range 0x0219ef3c..0x021a071c.
; split from the original single-TU cluster to carve out matched symbols (fragment 5 of 5, cm-bss-convert-1).
; split from the original cluster to carve out matched symbols (fragment 1 of 8, cm-bss-convert-2).
; split from the original cluster to carve out matched symbols (fragment 5 of 6, cm-bss-convert-3).

        .bss

        .global gCpsRandom
gCpsRandom:
        .space 0x3a
        .global gCpsTcpipThreadTcpHeader
gCpsTcpipThreadTcpHeader:
        .space 0x1a
        .global gArpCache
gArpCache:
        .space 0xa
        .global gArpCache_Tick
gArpCache_Tick:
        .space 0x56
        .global gCpsMaintenanceSocket
gCpsMaintenanceSocket:
        .space 0x64
        .global gCpsResetSocket
gCpsResetSocket:
        .space 0x64
        .global gCpsMaintenanceThread
gCpsMaintenanceThread:
        .space 0xc0
        .global gCpsTcpipThread
gCpsTcpipThread:
        .space 0xc0
        .global gCpsMaintenanceSendBuffer
gCpsMaintenanceSendBuffer:
        .space 0x2a
        .global gDhcpSendBuffer
gDhcpSendBuffer:
        .space 0x156
        .global gCpsMaintenanceReceiveBuffer
gCpsMaintenanceReceiveBuffer:
        .space 0x180
        .global gIpFragments
gIpFragments:
        .space 0x9c8
        .global gCpsTcpipThreadStack
gCpsTcpipThreadStack:
        .space 0x800
        .global gCpsSslRandomSeeded
gCpsSslRandomSeeded:
        .space 0x4
        .global gCpsSslSessionIdCounter
gCpsSslSessionIdCounter:
        .space 0x4
        .global gCpsSslRandomSeed
gCpsSslRandomSeed:
        .space 0x13
        .global gCpsSslRandomSeed_LastByte
gCpsSslRandomSeed_LastByte:
        .space 0x1
