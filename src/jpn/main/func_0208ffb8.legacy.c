extern unsigned char *data_021a6260;
extern int data_021023bc;
extern void Copy32(const void *, void *, unsigned int);
extern void func_02093d44(int, const void *, void *, unsigned int, int, int);
void func_0208ffb8(const void *source, unsigned int offset, unsigned int size) {
    unsigned char *destination = data_021a6260 + offset;
    int channel = data_021023bc;
    if (channel != -1) {
        func_02093d44(channel, source, destination, size, 0, 0);
    } else {
        Copy32(source, destination, size);
    }
}
