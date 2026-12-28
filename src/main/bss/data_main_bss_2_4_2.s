; Cluster A .bss wave 1 — main module residue (after 10-symbol pilot at 0x02102c60).
; Per brief 116. mwasmarm syntax + dsd LCF auto-routing.
;
; 9 .bss symbols, range 0x02186b60..0x0218fd10.
; split from the original single-TU cluster to carve out matched symbols (fragment 2 of 5, cm-bss-convert-1).
; split from the original cluster to carve out matched symbols (fragment 1 of 2, cm-bss-convert-2).
; split from the original cluster to carve out matched symbols (fragment 1 of 2, cm-bss-convert-3).
; split from the original cluster to carve out matched symbols (fragment 2 of 2, cm-bss-convert-5).
; split from the original cluster to carve out matched symbols (fragment 2 of 2, cm-bss-convert-6).

        .bss

        .global gObject3dSampledTransform
gObject3dSampledTransform:
        .space 0x68
        .global gObject3dNodeVectorMatrices
gObject3dNodeVectorMatrices:
        .space 0x1800
        .global gObject3dNodeMatrices
gObject3dNodeMatrices:
        .space 0x1800
        .global gObject3d_IncomingNodeMatrices
gObject3d_IncomingNodeMatrices:
        .space 0x1800
        .global gObject3dSavedPositionMatrices
gObject3dSavedPositionMatrices:
        .space 0x1800
        .global gTextureVram
gTextureVram:
        .space 0x1000
        .global data_0218dbc8
data_0218dbc8:
        .space 0x940
        .global gTextureVram_Uploads
gTextureVram_Uploads:
        .space 0x17c0
        .global data_0218fcc8
data_0218fcc8:
        .space 0x48
