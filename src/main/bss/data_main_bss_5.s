; Cluster A .bss wave 1 — main module residue (after 10-symbol pilot at 0x02102c60).
; Per brief 116. mwasmarm syntax + dsd LCF auto-routing.
;
; 36 .bss symbols, range 0x0219d9a8..0x0219daf4.
; split from the original single-TU cluster to carve out matched symbols (fragment 5 of 5, cm-bss-convert-1).
; split from the original cluster to carve out matched symbols (fragment 1 of 8, cm-bss-convert-2).
; split from the original cluster to carve out matched symbols (fragment 1 of 6, cm-bss-convert-3).

        .bss

        .global gSoundStreamChannelsUsed
gSoundStreamChannelsUsed:
        .space 0x10
        .global gDwcApSearch
gDwcApSearch:
        .space 0x4
        .global gDwcAp_WorkBlock2
gDwcAp_WorkBlock2:
        .space 0x4
        .global data_0219d9c0
data_0219d9c0:
        .space 0x4
        .global gDwcApCallbacks
gDwcApCallbacks:
        .space 0x4
        .global gDwcApContext
gDwcApContext:
        .space 0x4
        .global gDwcAuthSendIsWfc
gDwcAuthSendIsWfc:
        .space 0x4
        .global gDwcAuthResult
gDwcAuthResult:
        .space 0x4
        .global gDwcAuthWork
gDwcAuthWork:
        .space 0x4
        .global gDwcAuthWifiInfo
gDwcAuthWifiInfo:
        .space 0x14
        .global gDwcHttpUsesOtherServer
gDwcHttpUsesOtherServer:
        .space 0x4
        .global gDwcNetCheckWork
gDwcNetCheckWork:
        .space 0x4
        .global gDwcNetCheck_AcceptsFailures
gDwcNetCheck_AcceptsFailures:
        .space 0x4
        .global gDwcNetCheck_IsRedirected
gDwcNetCheck_IsRedirected:
        .space 0x4
        .global gDwcNetCheckHttp
gDwcNetCheckHttp:
        .space 0x4
        .global gDwcNetCheckHttpParam
gDwcNetCheckHttpParam:
        .space 0x1c
        .global gDwcNetCheckAuthConfig
gDwcNetCheckAuthConfig:
        .space 0x48
        .global gDwcAuthHasServerTimeOffset
gDwcAuthHasServerTimeOffset:
        .space 0x4
        .global gDwcAuthServerTimeOffset
gDwcAuthServerTimeOffset:
        .space 0x8
        .global gDwcBackupFifoResult
gDwcBackupFifoResult:
        .space 0x4
        .global gDwcBackupNvramDone
gDwcBackupNvramDone:
        .space 0x4
        .global gDwcBackupWifiAddress
gDwcBackupWifiAddress:
        .space 0x4
        .global gDwcBackupWifiInfo
gDwcBackupWifiInfo:
        .space 0x5
        .global gDwcBackupWifiInfo_PackedTempUserId
gDwcBackupWifiInfo_PackedTempUserId:
        .space 0x1
        .global data_0219da82
data_0219da82:
        .space 0x4
        .global gDwcBackupWifiInfo_PackedPassword
gDwcBackupWifiInfo_PackedPassword:
        .space 0x2
        .global data_0219da88
data_0219da88:
        .space 0x18
        .global gDwcBackupStatusBuffer
gDwcBackupStatusBuffer:
        .space 0x20
        .global gDwcErrorKind
gDwcErrorKind:
        .space 0x4
        .global gDwcErrorCode
gDwcErrorCode:
        .space 0x4
        .global gDwcFreeFunc
gDwcFreeFunc:
        .space 0x4
        .global gDwcAllocFunc
gDwcAllocFunc:
        .space 0x4
        .global gDwcLink
gDwcLink:
        .space 0x4
        .global gDwcRandomState
gDwcRandomState:
        .space 0x18
        .global gDwcControl
gDwcControl:
        .space 0x4
        .global gDwcLastSocketError
gDwcLastSocketError:
        .space 0x4
