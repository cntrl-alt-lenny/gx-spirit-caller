/* FatDisposeCallback: clear int at offset 0x84 of 3rd arg. */

void FatDisposeCallback(int unused_a, int unused_b, void *p) {
    *(int *)((char *)p + 0x84) = 0;
}
