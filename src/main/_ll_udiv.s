; _ll_udiv: entry-point variant of the shared 64-bit-divide body
; at _ull_mod — sets r4=0 (vs r4=1 in _ull_mod's own preamble)
; then falls into _ull_mod's loop_top via a 4-byte forward branch.
;
; Disassembly:
;
;     stmdb sp!, {r4, r5, r6, r7, r11, ip, lr}
;     mov   r4, #0x0
;     b     .L_020b381c          ; _ull_mod + 8 (its loop_top)
;
; 12 bytes total. The branch lands inside _ull_mod's body — the
; same inter-function jump trick used in _ull_mod.s itself
; (where bne / bl into _dsd_gap@main_8.o's internal labels are
; hand-encoded as raw `.word`s). Encoding:
;
;     0x020b3810:  b .L_020b381c
;       offset = (0x020b381c - (0x020b3810 + 8)) / 4 = +1
;       encoding = 0xEA000000 | 0x000001 = 0xEA000001
;
; The pair (_ll_udiv, _ull_mod) implement the `r4=0` /
; `r4=1` entry points to the same 64-bit-divide body in main's
; CodeWarrior runtime tail.

        .text
        .global _ll_udiv
        .arm
_ll_udiv:
        stmdb   sp!, {r4, r5, r6, r7, r11, ip, lr}
        mov     r4, #0x0
        .word   0xea000001                      ; b .L_020b381c (_ull_mod + 8)
