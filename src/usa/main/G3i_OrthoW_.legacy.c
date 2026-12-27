typedef long long s64;
typedef unsigned long long u64;
extern void FX_InvAsync(unsigned int x);
extern s64 FX_GetDivResultFx64c(void);
extern s64 _ll_sdiv(s64 numerator, s64 denominator);

void G3i_OrthoW_(int top, int bottom, int nearz, int farz, int left, int right, int scale, int load,
    int *out) {
    s64 z, y, x;
    int a, b, c;
    int *port;

    FX_InvAsync(farz - nearz);
    if (load) {
        *(int *)0x04000440 = 0;
        port = (int *)0x04000458;
    }
    if (out) {
        out[1] = 0;
        out[2] = 0;
        out[3] = 0;
        out[4] = 0;
        out[6] = 0;
        out[7] = 0;
        out[8] = 0;
        out[9] = 0;
        out[11] = 0;
        out[15] = scale;
    }
    z = FX_GetDivResultFx64c();
    *(u64 *)0x04000290 = 0x100000000000ULL;
    *(u64 *)0x04000298 = (unsigned int)(top - bottom);
    if (scale != 0x1000) {
        z = _ll_sdiv(z * scale, 0x1000);
    }
    a = ((z << 13) + 0x80000000LL) >> 32;
    if (load) {
        *port = a;
        *port = 0;
        *port = 0;
        *port = 0;
        *port = 0;
    }
    if (out) {
        out[0] = a;
    }
    y = FX_GetDivResultFx64c();
    *(u64 *)0x04000290 = 0x100000000000ULL;
    *(u64 *)0x04000298 = (unsigned int)(left - right);
    if (scale != 0x1000) {
        y = _ll_sdiv(y * scale, 0x1000);
    }
    b = ((y << 13) + 0x80000000LL) >> 32;
    if (load) {
        *port = b;
        *port = 0;
        *port = 0;
        *port = 0;
        *port = 0;
    }
    if (out) {
        out[5] = b;
    }
    x = FX_GetDivResultFx64c();
    if (scale != 0x1000) {
        x = _ll_sdiv(x * scale, 0x1000);
    }
    c = ((x << 13) + 0x80000000LL) >> 32;
    if (load) {
        *port = c;
        *port = 0;
    }
    if (out) {
        out[10] = c;
    }
    a = (z * -(farz + nearz) + 0x80000000LL) >> 32;
    b = (y * -(top + bottom) + 0x80000000LL) >> 32;
    c = (x * (right + left) + 0x80000000LL) >> 32;
    if (load) {
        *port = a;
        *port = b;
        *port = c;
        *port = scale;
    }
    if (out) {
        out[12] = a;
        out[13] = b;
        out[14] = c;
    }
}
