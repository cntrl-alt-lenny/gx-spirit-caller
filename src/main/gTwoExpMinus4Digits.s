; Brief 117 cluster B worked example — multi-scalar contiguous run via .s.
;
; Pool: 13 of 247 cluster B candidates (--cluster B per brief 113 taxonomy).
; Range 0x02102be8-0x02102c1c (13 × 4 bytes = 0x34 total).
;
; EDGE CASE: brief 114's worklist classifies these as shape=scalar (size=4),
; but inspection of the bytes reveals they're 4-byte ASCII string buffers
; containing power-of-2 number strings ("1", "2", "4", ..., "256", plus
; "625"/"125"/"25"/"5" near the start). The shape heuristic in
; data_worklist.py v2 can't distinguish 4-byte int from 4-byte char[]
; without semantic context — this confirms the "near-miss" edge case
; brief 117 anticipated.
;
; Recipe: multi-symbol .s file (mwasmarm) with address-ordered .global +
; .ascii (or .byte) directives. Matches brief 115's DTCM pattern.
;
; Why .s and not .c: mwcc 2.0/sp1p5 reorders multi-global .c files by
; an internal heuristic (NOT declaration order, NOT address order). The
; .s approach guarantees byte ordering matches source ordering.

        .data

        .global gTwoExpMinus4Digits
gTwoExpMinus4Digits:
        .ascii "625"
        .byte 0x00

        .global gTwoExpMinus3Digits
gTwoExpMinus3Digits:
        .ascii "125"
        .byte 0x00

        .global gTwoPowMinus2Digits
gTwoPowMinus2Digits:
        .ascii "25"
        .byte 0x00, 0x00

        .global gTwoExpMinus1Digits
gTwoExpMinus1Digits:
        .ascii "5"
        .byte 0x00, 0x00, 0x00

        .global gTwoExpZeroDigits
gTwoExpZeroDigits:
        .ascii "1"
        .byte 0x00, 0x00, 0x00

        .global gTwoExp1Digits
gTwoExp1Digits:
        .ascii "2"
        .byte 0x00, 0x00, 0x00

        .global gTwoPow2Digits
gTwoPow2Digits:
        .ascii "4"
        .byte 0x00, 0x00, 0x00

        .global gTwoExp3Digits
gTwoExp3Digits:
        .ascii "8"
        .byte 0x00, 0x00, 0x00

        .global gTwoExpDigits4
gTwoExpDigits4:
        .ascii "16"
        .byte 0x00, 0x00

        .global gTwoExp5Digits
gTwoExp5Digits:
        .ascii "32"
        .byte 0x00, 0x00

        .global gTwoExpDigits6
gTwoExpDigits6:
        .ascii "64"
        .byte 0x00, 0x00

        .global gTwoExp7Digits
gTwoExp7Digits:
        .ascii "128"
        .byte 0x00

        .global gTwoPow8Digits
gTwoPow8Digits:
        .ascii "256"
        .byte 0x00
