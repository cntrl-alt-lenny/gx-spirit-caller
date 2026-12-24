; Overlay 004 .bss symbols from 0x0221159c to 0x0229164c. The state before them
; (gOv004_Scene) is defined in Ov004_DrawUpperScreen.c.

        .bss

        .global gOv004_FontMemory
gOv004_FontMemory:
        .space 0x3ac
        .global data_ov004_02211948
data_ov004_02211948:
        .space 0xd6dc
        .global data_ov004_0221f024
data_ov004_0221f024:
        .space 0x2929
        .global data_ov004_0222194d
data_ov004_0222194d:
        .space 0xe7b8
        .global data_ov004_02230105
data_ov004_02230105:
        .space 0x1849
        .global data_ov004_0223194e
data_ov004_0223194e:
        .space 0x10001
        .global data_ov004_0224194f
data_ov004_0224194f:
        .space 0x10001
        .global data_ov004_02251950
data_ov004_02251950:
        .space 0x10001
        .global data_ov004_02261951
data_ov004_02261951:
        .space 0xe7b8
        .global data_ov004_02270109
data_ov004_02270109:
        .space 0xed2
        .global data_ov004_02270fdb
data_ov004_02270fdb:
        .space 0x977
        .global data_ov004_02271952
data_ov004_02271952:
        .space 0xd6d3
        .global data_ov004_0227f025
data_ov004_0227f025:
        .space 0x2930
        .global data_ov004_02281955
data_ov004_02281955:
        .space 0xe8a2
        .global data_ov004_022901f7
data_ov004_022901f7:
        .space 0x13a5
        .global gOv004_WifiTask
gOv004_WifiTask:
        .space 0x4
        .global gOv004_CardDataWork
gOv004_CardDataWork:
        .space 0x3c
        .global gOv004_DialogDestructor
gOv004_DialogDestructor:
        .space 0xc
        .global gOv004_Dialog
gOv004_Dialog:
        .space 0x1c
        .global gOv004_AossEncrypted
gOv004_AossEncrypted:
        .space 0x4
        .global gOv004_AossScans
gOv004_AossScans:
        .space 0x4
        .global gOv004_AossRandomSeeded
gOv004_AossRandomSeeded:
        .space 0x4
        .global gOv004_AossJoined
gOv004_AossJoined:
        .space 0x4
        .global gOv004_AossError
gOv004_AossError:
        .space 0x4
        .global gOv004_AossPacket
gOv004_AossPacket:
        .space 0x4
        .global gOv004_AossPeerId
gOv004_AossPeerId:
        .space 0x8
        .global gOv004_AossRandomContext
gOv004_AossRandomContext:
        .space 0xc
        .global gOv004_AossSession
gOv004_AossSession:
        .space 0x1c
