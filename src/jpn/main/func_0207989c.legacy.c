extern int func_02079d38(short *arr, int n);
extern void *func_02094500(void *dst, int value, int n);
void func_0207989c(unsigned short *out, unsigned short *in, unsigned int multiplier, int capacity)
{
    int i;
    unsigned int carry;
    int count = func_02079d38((short *)in, capacity);
    carry = 0;
    for (i = 0; i < count; i++) {
        unsigned int value = multiplier * in[i] + carry;
        out[i] = value;
        carry = value >> 16;
    }
    if (i < capacity) out[i++] = carry;
    func_02094500(out + i, 0, (capacity-i) * 2);
}
