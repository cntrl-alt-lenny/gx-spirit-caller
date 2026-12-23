/* InfoDisposeCallback: clear int at offset 0x8c of 3rd arg. */

void InfoDisposeCallback(int unused_a, int unused_b, void *p) {
    *(int *)((char *)p + 0x8c) = 0;
}
