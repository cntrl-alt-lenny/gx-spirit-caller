/* func_0200aa08: increment a 3-bit field (mod 6) packed in low bits of the
   dword at data_02104f4c+0x4; return 1. */

typedef struct {
    unsigned int pad0;
    unsigned int field : 3;   /* low 3 bits -> lsl#0x1d;lsr#0x1d read, bic#7;orr write */
    unsigned int rest  : 29;
} S_aa08;

extern S_aa08 data_02104f4c;

int func_0200aa08(void)
{
    unsigned short r = (unsigned short)((data_02104f4c.field + 1) % 6);
    data_02104f4c.field = r;
    return 1;
}
