/* func_02037328: P-9 early-return — negative-flag path + array lookup + 0xff sentinel. */

typedef struct {
    char                _pad[0x34];
    unsigned char      *array;       /* +0x34 */
} container_02037378_t;

extern container_02037378_t data_0219b200;
extern unsigned int func_02034a34(int);

int func_02037328(int arg0, int arg1) {
    int v = arg1;
    if (arg1 < 0) {
        unsigned int x = func_02034a34(arg0);
        if ((x & 0x01000000) == 0 && ((x >> 0x14) & 0xf) == 1) {
            unsigned short idx = (unsigned short)x;
            unsigned char *p = &data_0219b200.array[idx * 0xc];
            v = p[6];
        }
    }
    if (v == 0xff) v = -1;
    return v;
}
