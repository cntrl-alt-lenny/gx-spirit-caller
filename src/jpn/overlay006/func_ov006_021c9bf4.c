typedef struct { int pad[19]; int row, alt; int pad54[4]; unsigned int flags[4]; int mode, columns; } State;
typedef struct { int unused; unsigned int mode:3; unsigned int rest:29; } Global;
extern Global data_02104e6c;
extern char data_ov006_0224f328[];
extern signed char data_ov006_021ce9f0[], data_ov006_021cea0c[], data_ov006_021ce9e4[], data_ov006_021ce9e0[];
extern unsigned char data_ov006_021cea2c[], data_ov006_021cea2d[];
extern short func_ov006_021b6e18(char *base, int r, int c, int alt);
extern int func_ov006_021b9b98(int unused, int key);
extern int func_ov006_021c7f5c(int unused0, int kind, int key);
extern int func_ov006_021c9b48(int *base, int x, int y);

int func_ov006_021c9bf4(State *base, int x, int y) {
    int value;
    int index;
    int context;

    value = base->columns;
    index = value * y + x;
    switch (base->mode) {
    case 21:
        context = (int)data_ov006_0224f328;
        value = data_02104e6c.mode
            ? data_ov006_021ce9f0[index]
            : (unsigned short)(data_ov006_021cea2d[index * 2] |
                               (data_ov006_021cea2c[index * 2] << 8));
        value = func_ov006_021b9b98(context, value);
        goto validate;
    case 22:
        value = func_ov006_021c7f5c((int)base, 3, func_ov006_021c9b48((int *)base, x, y));
        goto validate;
    case 23:
        value = data_ov006_021cea0c[index];
        goto validate;
    case 24:
        value = data_ov006_021ce9e4[index];
        goto validate;
    case 25:
        value = func_ov006_021c7f5c((int)base, 5, func_ov006_021c9b48((int *)base, x, y));
        goto validate;
    case 26:
        value = func_ov006_021c7f5c((int)base, 6, func_ov006_021c9b48((int *)base, x, y));
        goto validate;
    case 27:
        value = func_ov006_021c7f5c((int)base, 7, func_ov006_021c9b48((int *)base, x, y));
        goto validate;
    case 28:
        value = func_ov006_021c7f5c((int)base, 9, func_ov006_021c9b48((int *)base, x, y));
        goto validate;
    case 29:
        value = data_ov006_021ce9e0[index];
    validate:
        if (value >= 0) {
            if (func_ov006_021b6e18(data_ov006_0224f328, base->row, value, base->alt) < 0)
                value = -1;
        } else {
            value = -1;
        }
        break;
    default:
        value = func_ov006_021c9b48((int *)base, x, y);
        break;
    }
    if (base->flags[index / 32] & (1U << (index % 32))) value = -1;
    return value;
}
