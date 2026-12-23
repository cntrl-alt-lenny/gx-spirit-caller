        .text
        .global MI_Zero36B
        .thumb
MI_Zero36B:
    mov r1, #0x0
    mov r2, #0x0
    mov r3, #0x0
    stmia r0!, {r1, r2, r3}
    stmia r0!, {r1, r2, r3}
    stmia r0!, {r1, r2, r3}
    bx lr
