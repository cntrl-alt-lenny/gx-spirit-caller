; PM_GoSleepMode — whole-function ship-as-.s (GLOBAL_ASM endgame, brief 302):
; the original disassembly emitted verbatim as a byte-exact mwasm TU.
; For reg-alloc-walled functions with no C match (brief 294 endgame).

        .text
        .extern OS_DisableIrq
        .extern OS_RestoreIrq
        .extern gPmSleepCallbackList
        .extern gPmWakeCallbackList
        .extern OS_DisableIrqMask
        .extern OS_SetIrqMask
        .extern OS_SpinWait
        .extern OS_Halt
        .extern PMi_ExecuteList
        .extern PM_GetLCDPower
        .extern PMi_SetLCDPower
        .extern PM_GetBackLight
        .extern PM_ForceToPowerOff
        .extern Pm_SetBacklight
        .extern Pm_SetLed
        .extern PMi_SendSleepStart
        .extern Cartridge_CheckIdentity
        .global PM_GoSleepMode
        .arm
PM_GoSleepMode:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, fp, lr}
    sub sp, sp, #0x1c
    ldr r3, _LIT0
    mov sl, r0
    ldr r0, [r3]
    mov r9, r1
    mov fp, r2
    mov r8, #0x0
    bl PMi_ExecuteList
    ldr r1, _LIT1
    mov r0, r8
    ldrh r4, [r1]
    strh r0, [r1]
    bl OS_DisableIrq
    str r0, [sp]
    ldr r0, _LIT2
    bl OS_DisableIrqMask
    str r0, [sp, #0x4]
    mov r0, #0x40000
    bl OS_SetIrqMask
    ldr r0, [sp]
    bl OS_RestoreIrq
    ldr r2, _LIT1
    mov r1, #0x1
    ldrh r0, [r2]
    ands r0, sl, #0x8
    strh r1, [r2]
    beq .L_170
    ldr r0, _LIT3
    ldrh r0, [r0]
    cmp r0, #0x2
    biceq sl, sl, #0x8
.L_170:
    ands r0, sl, #0x10
    beq .L_184
    bl Cartridge_CheckIdentity
    cmp r0, #0x0
    biceq sl, sl, #0x10
.L_184:
    ldr r0, _LIT4
    mov r1, #0x4000000
    ldr r7, [r1]
    ldr r6, [r0]
    bl PM_GetLCDPower
    str r0, [sp, #0x8]
    add r0, sp, #0xc
    add r1, sp, #0x10
    bl PM_GetBackLight
    mov r0, #0x2
    mov r1, #0x0
    bl Pm_SetBacklight
    ldr r2, _LIT5
    ldr r0, [r2]
    str r0, [sp, #0x14]
.L_1c0:
    ldr r1, [r2]
    ldr r0, [sp, #0x14]
    cmp r0, r1
    beq .L_1c0
    ldr r0, [r2]
    mov r2, #0x4000000
    str r0, [sp, #0x14]
    ldr r0, [r2]
    ldr r1, _LIT4
    bic r0, r0, #0x30000
    str r0, [r2]
    ldr r0, [r1]
    bic r0, r0, #0x10000
    str r0, [r1]
    ldr r2, _LIT5
.L_1fc:
    ldr r1, [r2]
    ldr r0, [sp, #0x14]
    cmp r0, r1
    beq .L_1fc
    ldr r0, [r2]
    str r0, [sp, #0x14]
    ldr r2, _LIT5
.L_218:
    ldr r1, [r2]
    ldr r0, [sp, #0x14]
    cmp r0, r1
    beq .L_218
    ldr r0, [sp, #0xc]
    ldr r1, [sp, #0x10]
    orr r0, sl, r0, lsl #0x5
    orr r0, r0, r1, lsl #0x6
    mov r0, r0, lsl #0x10
    mov r5, r0, lsr #0x10
    orr r0, r9, fp
    mov r0, r0, lsl #0x10
    mov r9, r0, lsr #0x10
.L_24c:
    mov r0, r5
    mov r1, r9
    bl PMi_SendSleepStart
    cmp r0, #0x0
    bne .L_24c
    bl OS_Halt
    ldr r0, _LIT6
    bl OS_SpinWait
    ands r0, sl, #0x8
    beq .L_284
    ldr r0, _LIT7
    ldr r0, [r0]
    ands r0, r0, #0x100000
    movne r8, #0x1
.L_284:
    cmp r8, #0x0
    bne .L_2c8
    ldr r0, [sp, #0x8]
    cmp r0, #0x1
    bne .L_2b0
    mov r0, #0x1
    mov r1, r0
    mov r2, r0
    mov r3, #0x0
    bl PMi_SetLCDPower
    b .L_2b8
.L_2b0:
    mov r0, #0x1
    bl Pm_SetLed
.L_2b8:
    mov r1, #0x4000000
    ldr r0, _LIT4
    str r7, [r1]
    str r6, [r0]
.L_2c8:
    bl OS_DisableIrq
    ldr r0, [sp, #0x4]
    bl OS_SetIrqMask
    ldr r0, [sp]
    bl OS_RestoreIrq
    ldr r1, _LIT1
    cmp r8, #0x0
    ldrh r0, [r1]
    strh r4, [r1]
    beq .L_2f4
    bl PM_ForceToPowerOff
.L_2f4:
    ldr r0, _LIT8
    ldr r0, [r0]
    bl PMi_ExecuteList
    add sp, sp, #0x1c
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, lr}
    bx lr
_LIT0: .word gPmSleepCallbackList
_LIT1: .word 0x04000208
_LIT2: .word 0x003fffff
_LIT3: .word 0x027ffc40
_LIT4: .word 0x04001000
_LIT5: .word 0x027ffc3c
_LIT6: .word 0x00996a00
_LIT7: .word 0x04000214
_LIT8: .word gPmWakeCallbackList
