; CPSi_SslListen — whole-function ship-as-.s (GLOBAL_ASM endgame, brief 302):
; the original disassembly emitted verbatim as a byte-exact mwasm TU.
; For reg-alloc-walled functions with no C match (brief 294 endgame).

        .text
        .extern CPSi_TcpShutdownRaw
        .extern CPSi_TcpListenRaw
        .extern ssl_listen_try
        .extern CPSi_md5_init
        .extern CPSi_sha1_init
        .global CPSi_SslListen
        .arm
CPSi_SslListen:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, lr}
    sub sp, sp, #0x4
    mov r9, r0
    ldr r8, [r9, #0xc]
    add r5, r8, #0x2ec
    add r4, r8, #0x3a4
    mov r7, #0x0
    mov r6, #0x1
.L_110:
    mov r0, r9
    bl CPSi_TcpListenRaw
    strb r7, [r8, #0x455]
    str r7, [r8, #0x1d4]
    mov r0, r5
    strb r6, [r8, #0x454]
    bl CPSi_sha1_init
    mov r0, r4
    bl CPSi_md5_init
    mov r0, r9
    bl ssl_listen_try
    cmp r0, #0x0
    moveq r0, #0x8
    addeq sp, sp, #0x4
    streqb r0, [r8, #0x455]
    ldmeqia sp!, {r4, r5, r6, r7, r8, r9, lr}
    bxeq lr
    mov r0, r9
    bl CPSi_TcpShutdownRaw
    ldrh r0, [r9, #0x1a]
    strh r0, [r9, #0x18]
    ldr r0, [r9, #0x20]
    str r0, [r9, #0x1c]
    b .L_110
