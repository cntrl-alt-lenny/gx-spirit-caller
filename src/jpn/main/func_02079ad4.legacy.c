extern int func_02079d38(short *arr, int n);
extern void *func_02094500(void *dst, int value, int n);
void func_02079ad4(unsigned short *out, unsigned short *a, unsigned short *b, int capacity)
{
    int i;
    int carry;
    int count = func_02079d38((short *)a, capacity);
    int other = func_02079d38((short *)b, capacity);
    if (count < other) count = other;
    if (count != capacity) count++;
    carry = 0;
    i = 0;
    while (i < count || (i < capacity && carry != 0)) {
        int value = carry + (a[i] - b[i]);
        out[i++] = value;
        carry = value >> 16;
    }
    if (out == a || out == b) return;
    func_02094500(out+i, 0, (capacity-i)*2);
}
