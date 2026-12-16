typedef struct { int pad[19]; int row, alt; int pad54[4]; unsigned int flags[4]; int mode, columns; } State;
typedef struct { int unused; unsigned int mode:3; unsigned int rest:29; } Global;
extern Global data_02104f4c;
extern char data_ov006_0224f448[];
extern signed char data_ov006_021ceb10[], data_ov006_021ceb2c[], data_ov006_021ceb04[], data_ov006_021ceb00[];
extern unsigned char data_ov006_021ceb4c[], data_ov006_021ceb4d[];
extern short func_ov006_021b6f18(char *base, int r, int c, int alt);
extern int func_ov006_021b9c98(int unused, int key);
extern int func_ov006_021c8068(int unused0, int kind, int key);
extern int func_ov006_021c9c54(int *base, int x, int y);

int func_ov006_021c9d00(State *base, int x, int y) {
    int value;
    int index;
    int context;

    value = base->columns;
    index = value * y + x;
    switch (base->mode) {
    case 21:
        context = (int)data_ov006_0224f448;
        value = data_02104f4c.mode
            ? data_ov006_021ceb10[index]
            : (unsigned short)(data_ov006_021ceb4d[index * 2] |
                               (data_ov006_021ceb4c[index * 2] << 8));
        value = func_ov006_021b9c98(context, value);
        goto validate;
    case 22:
        value = func_ov006_021c8068((int)base, 3, func_ov006_021c9c54((int *)base, x, y));
        goto validate;
    case 23:
        value = data_ov006_021ceb2c[index];
        goto validate;
    case 24:
        value = data_ov006_021ceb04[index];
        goto validate;
    case 25:
        value = func_ov006_021c8068((int)base, 5, func_ov006_021c9c54((int *)base, x, y));
        goto validate;
    case 26:
        value = func_ov006_021c8068((int)base, 6, func_ov006_021c9c54((int *)base, x, y));
        goto validate;
    case 27:
        value = func_ov006_021c8068((int)base, 7, func_ov006_021c9c54((int *)base, x, y));
        goto validate;
    case 28:
        value = func_ov006_021c8068((int)base, 9, func_ov006_021c9c54((int *)base, x, y));
        goto validate;
    case 29:
        value = data_ov006_021ceb00[index];
    validate:
        if (value >= 0) {
            if (func_ov006_021b6f18(data_ov006_0224f448, base->row, value, base->alt) < 0)
                value = -1;
        } else {
            value = -1;
        }
        break;
    default:
        value = func_ov006_021c9c54((int *)base, x, y);
        break;
    }
    if (base->flags[index / 32] & (1U << (index % 32))) value = -1;
    return value;
}
