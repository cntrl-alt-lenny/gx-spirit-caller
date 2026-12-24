typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long long u64;

typedef struct {
    u8 negative;
    u8 unk01;
    u16 power10;
    u8 used;
    u8 digitBytes[16];
} BaseTen;

extern u64 _ll_udiv(u64 a, u64 b);
extern u64 _ull_mod(u64 a, u64 b);

void __ull2dec(BaseTen *buf, u64 value)
{
    u8 *lo;
    u8 *hi;
    u8 t;

    buf->negative = 0;
    buf->used = 0;
    while (value != 0) {
        u8 i = buf->used++;
        buf->digitBytes[i] = (u8)_ull_mod(value, 10);
        value = _ll_udiv(value, 10);
    }
    lo = buf->digitBytes;
    hi = lo + buf->used - 1;
    while (lo < hi) {
        t = *lo;
        *lo++ = *hi;
        *hi-- = t;
    }
    buf->power10 = buf->used - 1;
}
