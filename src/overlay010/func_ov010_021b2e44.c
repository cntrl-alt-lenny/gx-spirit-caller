extern int func_0201d620(int arg, int sig);
extern int func_0201d760(int arg);

void func_ov010_021b2e44(int dst, int task) {
    unsigned int *data;
    unsigned short *desc;
    unsigned short *palette;
    unsigned short *rows[4];
    int i, x, y, col, row;
    unsigned int bits;
    unsigned short *colors;
    int mode, blend, code;
    int r, g, b;
    int r0, g0, b0, r1, g1, b1;
    data = (unsigned int *)(func_0201d620(task, 0x494d4745) + 0x14);
    palette = (unsigned short *)func_0201d760(task);
    desc = (unsigned short *)((char *)data + 0x1000);
    for (i = 0; i < 4; i++) rows[i] = (unsigned short *)dst + i * 0x80;
    for (y = 0; y < 32; y++) {
        for (x = 0; x < 32; x++) {
            bits = *data;
            colors = palette + ((*desc & 0x3fff) * 2);
            mode = (*desc & 0x8000) ? 1 : 0;
            blend = (*desc & 0x4000) ? 1 : 0;
            for (row = 0; row < 4; row++) {
                for (col = 0; col < 4; col++) {
                    code = bits & 3;
                    bits >>= 2;
                    if (mode == 1) {
                        if (code >= 2 && blend == 1) {
                            r0 = colors[0] & 31;
                            g0 = (colors[0] >> 5) & 31;
                            b0 = (colors[0] >> 10) & 31;
                            r1 = colors[1] & 31;
                            g1 = (colors[1] >> 5) & 31;
                            b1 = (colors[1] >> 10) & 31;
                            switch (code) {
                            case 2:
                                r = ((r0 * 5 + r1 * 3) >> 3) & 31;
                                g = ((g0 * 5 + g1 * 3) >> 3) & 31;
                                b = ((b0 * 5 + b1 * 3) >> 3) & 31;
                                break;
                            case 3:
                                r = ((r0 * 3 + r1 * 4) >> 3) & 31;
                                g = ((g0 * 3 + g1 * 4) >> 3) & 31;
                                b = ((b0 * 3 + b1 * 4) >> 3) & 31;
                                break;
                            }
                            *rows[row] = r | (g << 5) | (b << 10) | 0x8000;
                        } else {
                            *rows[row] = colors[code] | 0x8000;
                        }
                    } else {
                        switch (code) {
                        case 3:
                            *rows[row] = 0;
                            break;
                        case 2:
                            if (blend == 1) {
                                *rows[row] = (((colors[0] & 31) + (colors[1] & 31)) >> 1) |
                                    (((((colors[0] >> 5) & 31) + ((colors[1] >> 5) & 31)) >> 1) << 5) |
                                    (((((colors[0] >> 10) & 31) + ((colors[1] >> 10) & 31)) >> 1) << 10) | 0x8000;
                            } else {
                                *rows[row] = colors[code] | 0x8000;
                            }
                            break;
                        default:
                            *rows[row] = colors[code] | 0x8000;
                            break;
                        }
                    }
                    rows[row]++;
                }
            }
            data++;
            desc++;
        }
        for (i = 0; i < 4; i++) rows[i] += 0x180;
    }
}
