; Assembly keeps the Thumb stub aligned to two bytes without extra padding.

        .text

        .global GetCRC16
        .thumb
GetCRC16:
        swi     0xe
        bx      lr
