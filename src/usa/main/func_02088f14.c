/* func_02088f14: clear int at offset 0x8c of 3rd arg. */

void func_02088f14(int unused_a, int unused_b, void *p) {
    *(int *)((char *)p + 0x8c) = 0;
}
