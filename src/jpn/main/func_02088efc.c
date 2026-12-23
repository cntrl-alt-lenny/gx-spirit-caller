/* func_02088efc: clear int at offset 0x88 of 3rd arg. */

void func_02088efc(int unused_a, int unused_b, void *p) {
    *(int *)((char *)p + 0x88) = 0;
}
