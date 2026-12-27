/* USA: the buffer and count are at 0xe74 and 0xea4, eight bytes earlier than in EUR. */
struct F02032748 {
    char pad[0xe74];
    void *fe7c;
    char pad2[0x2c];
    int feac;
};

extern void MI_CpuFill8(void *p, int z, int n);

int func_020326f4(struct F02032748 *self) {
    MI_CpuFill8(self->fe7c, 0, self->feac * 0xc);
    return 0;
}
