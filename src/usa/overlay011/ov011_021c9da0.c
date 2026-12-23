/* Tail call through the address of the overlay 0 function. */

extern char data_ov000_021b179c[];

void func_ov011_021c9da0(void) {
    ((void (*)(void))data_ov000_021b179c)();
}
