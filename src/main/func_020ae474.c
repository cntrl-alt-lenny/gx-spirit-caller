typedef unsigned short u16;
typedef unsigned char u8;

typedef struct {
    u8 align, sign, precision_set, alternate, length;
    u16 conversion;
    int width, precision;
} Format;

extern u16 data_02102b00[];
extern const u16 *func_020acec0(const u16 *, int **, Format *);
extern u16 *func_020aee78(u16 *, u16);
extern int func_020aee3c(const u16 *);
extern int func_020aaddc(const char *);
extern void *func_020a73e8(u8 *, int, int);
extern u16 *FindU16InArray(u16 *, u16, int);
extern unsigned int func_020a7268(u16 *, const char *, unsigned int);
extern int func_020a71e4(u16 *, const char *, unsigned int);
extern u16 *func_020ad438(long,u16 *, Format);
extern u16 *func_020ad688(unsigned long long, u16 *, Format);
extern u16 *func_020ade28(double, u16 *, Format);
extern u16 *func_020ad96c(double, u16 *, Format);
extern u16 data_02102b04[];

int func_020ae474(int (*write)(void *, const u16 *, unsigned int), void *ctx, const u16 *fmt, int *args) {
    int total = 0;
    int len;
    u16 *text;
    u16 buf[512];
    Format f;
    u16 pad = ' ';
    u16 space;
    char ch;
    long long wide;
    long value;
    const u16 *percent;
    int prefix;
    const char *bytes;
    double real;
    while (*fmt) {
        percent = func_020aee78((u16 *)fmt, '%');
        if (percent == 0) {
            prefix = func_020aee3c(fmt); total += prefix;
            if (!prefix) break;
            if (!write(ctx, fmt, prefix)) return -1;
            break;
        }
        prefix = percent - fmt; total += prefix;
        if (prefix && !write(ctx, fmt, prefix)) return -1;
        fmt = func_020acec0(percent, &args, &f);
        switch (f.conversion) {
        case 'd': case 'i':
            if (f.length == 3) { args++; value = ((long *)args)[-1]; }
            else if (f.length == 4) { args += 2; wide = *(long long *)(args - 2); }
            else if (f.length == 6) { args += 2; wide = *(long long *)(args - 2); }
            else if (f.length == 7) { args++; value = ((unsigned long *)args)[-1]; }
            else if (f.length == 8) { args++; value = ((long *)args)[-1]; }
            else { args++; value = args[-1]; }
            if (f.length == 2) value = (short)value;
            if (f.length == 4 || f.length == 6) {
                text = func_020ad688(wide, buf + 512, f);
                if (text != 0) { len = buf + 511 - text; } else goto conversion_error;
            } else {
                text = func_020ad438(value, buf + 512, f);
                if (text != 0) { len = buf + 511 - text; } else goto conversion_error;
            }
            len = buf + 511 - text;
            break;
        case 'o': case 'u': case 'x': case 'X':
            if (f.length == 3) { args++; value = ((long *)args)[-1]; }
            else if (f.length == 4) { args += 2; wide = *(long long *)(args - 2); }
            else if (f.length == 6) { args += 2; wide = *(long long *)(args - 2); }
            else if (f.length == 7) { args++; value = ((unsigned long *)args)[-1]; }
            else if (f.length == 8) { args++; value = ((long *)args)[-1]; }
            else { args++; value = args[-1]; }
            if (f.length == 2) value = (u16)value;
            if (f.length == 4 || f.length == 6) {
                text = func_020ad688(wide, buf + 512, f);
                if (text != 0) { len = buf + 511 - text; } else goto conversion_error;
            } else {
                text = func_020ad438(value, buf + 512, f);
                if (text != 0) { len = buf + 511 - text; } else goto conversion_error;
            }
            len = buf + 511 - text;
            break;
        case 'f': case 'F': case 'e': case 'E': case 'g': case 'G':
            if (f.length == 9) { args += 2; real = *(long double *)(args - 2); }
            else { args += 2; real = *(double *)(args - 2); }
            text = func_020ade28(real, buf + 512, f);
            if (!text) goto conversion_error;
            len = buf + 511 - text;
            break;
        case 'a': case 'A':
            if (f.length == 9) { args += 2; real = *(long double *)(args - 2); }
            else { args += 2; real = *(double *)(args - 2); }
            text = func_020ad96c(real, buf + 512, f);
            if (!text) goto conversion_error;
            len = buf + 511 - text;
            break;
        case 's':
            if (f.length == 5) {
                args++; text = (u16 *)args[-1];
                if (!text) text = data_02102b00;
                if (f.alternate) {
                    len = *text++ & 0xff;
                    if (f.precision_set && len > f.precision) len = f.precision;
                } else if (f.precision_set) {
                    u16 *end;
                    len = f.precision;
                    end = FindU16InArray(text, 0, len);
                    if (end) len = end - text;
                } else len = func_020aee3c(text);
            } else {
                int count;
                args++; bytes = (char *)args[-1];
                if (!bytes) bytes = (char *)(data_02102b04);
                if (f.alternate) {
                    /* Original library bug, kept: this reads the length from
                     * `text`, but only `bytes` was set for this argument. */
                    count = *text & 0xff;
                    if (f.precision_set && count > f.precision) count = f.precision;
                } else if (f.precision_set) {
                    char *end;
                    count = f.precision;
                    end = func_020a73e8((u8 *)bytes, 0, count);
                    if (end) count = end - bytes;
                } else count = func_020aaddc(bytes);
                len = func_020a7268(buf, bytes, count);
                if (len < 0) goto conversion_error;
                text = buf;
            }
            break;
        case 'n':
            args++; text = (u16 *)args[-1];
            switch (f.length) {
            case 0: *(int *)text = total; break;
            case 2: *(short *)text = total; break;
            case 3: *(long *)text = total; break;
            case 6: *(long long *)text = total; break;
            case 7: *(unsigned int *)text = total; break;
            case 8: *(int *)text = total; break;
            case 4: *(long long *)text = total; break;
            }
            continue;
        case 'c':
            text = buf;
            if (f.length == 5) { len = 1; args++; *text = args[-1]; }
            else { args++; ch = args[-1]; len = func_020a71e4(text, &ch, 1); }
            break;
        case '%': buf[0] = '%'; text = buf; len = 1; break;
        case 0xffff: default:
        conversion_error:
            len = func_020aee3c(percent);
            if (len && !write(ctx, percent, len)) return -1;
            return total + len;
        }
        int n = len;
        if (f.align) {
            int padding = f.align == 2 ? '0' : ' ';
            pad = padding;
            if ((*text == '+' || *text == '-' || *text == ' ') && padding == '0') {
                if (!write(ctx, text, 1)) return -1;
                ++text; --len;
            }
            while (n < f.width) { if (!write(ctx, &pad, 1)) return -1; ++n; }
        }
        if (len && !write(ctx, text, len)) return -1;
        if (!f.align) {
            while (n < f.width) { space = ' '; if (!write(ctx, &space, 1)) return -1; ++n; }
        }
        total += n;
    }
    return total;
}
