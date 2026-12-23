; OSi_CpuClear32 — brief 219: ITCM word-fill loop. Same shape as
; main:INITi_CpuClear32 (paired stub).

        .text
        .global OSi_CpuClear32
        .arm

OSi_CpuClear32:
        add     ip, r1, r2
.L_01ff8404:
        cmp     r1, ip
        stmltia r1!, {r0}
        blt     .L_01ff8404
        bx      lr
