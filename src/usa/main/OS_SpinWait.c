asm void OS_SpinWait(unsigned int cycles) {
    nofralloc
loop_top:
    subs    r0, r0, #0x4
    bhs     loop_top
    bx      lr
}
