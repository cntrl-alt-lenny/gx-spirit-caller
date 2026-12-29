        .bss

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
        .global gDwcBackupWifiInfo_PackedTempUserIdBits5To36
gDwcBackupWifiInfo_PackedTempUserIdBits5To36:
        .space 0x4
        .global gDwcBackupWifiInfo_PackedPassword
gDwcBackupWifiInfo_PackedPassword:
        .space 0x2
        .global gDwcBackupWifiInfo_TempUserIdSeed
gDwcBackupWifiInfo_TempUserIdSeed:
        .space 0x18
