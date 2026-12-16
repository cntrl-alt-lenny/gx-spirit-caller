typedef struct { unsigned int attr; unsigned short tile, pad; } Sprite;
typedef struct { int value; } Player;
typedef struct { char pad[0x4c]; Player players[2]; int phase, mode; } State;
extern int data_ov002_022cd73c[];
extern unsigned char data_ov002_022d0f7c[];
extern short data_020bef80[];
extern int func_020a991c(void);
extern void func_0208e318(int *out, int a, int b, int c, int d);
extern void func_0208b0f0(int unused0, int unused1, int unused2);
extern int func_0207ef90(void *, const void *);
extern int func_0207f05c(void *, const void *, int);
void func_ov002_022b3fbc(State *self, int side) {
    int digits[7];
    int matrix[4];
    Sprite sprite;
    int x, y, offset, scale, wave, n, i;
    if (self->phase == 0 || self->mode == 5 || self->players[side].value == 0) return;
    x = side == (data_ov002_022cd73c[1] ^ 1) ? 0xc0 : 0x40;
    y = self->mode == 4 ? 0x50 : 0x30;
    scale = 0;
    wave = 0;
    if (self->phase > 0x80) {
        offset = (self->phase - 0x80) / 8;
        switch (self->mode) {
        case 0: y += offset / 2; break;
        case 1: scale = 1; break;
        case 2: case 4:
            x += func_020a991c() % 3 - 1;
            offset = 0;
            wave = 1;
            break;
        case 3: y -= offset / 2; break;
        }
        func_0208e318((int *)0x04000050, 0, 0x3f, 16-offset, offset);
    } else if (self->phase == 0x80) {
        func_0208e318((int *)0x04000050, 0, 0x3f, 16, 0);
    } else {
        offset = (0x80-self->phase) / 8;
        switch(self->mode) {
        case 0: y -= offset / 2; break;
        case 1: case 2: case 3: case 4: y += offset / 2; break;
        }
        func_0208e318((int *)0x04000050, 0, 0x3f, 16-offset, offset);
    }
    n = 0;
    offset = self->players[side].value >= 0 ? self->players[side].value : -self->players[side].value;
    do {
        digits[n++] = offset % 10;
        offset /= 10;
    } while(offset != 0);
    digits[n++] = 10 + (self->players[side].value > 0);
    digits[n] = -1;
    sprite.tile = 0;
    sprite.attr = 0x8000a400;
    x += n * 16 / 2;
    for (i = 0; i < n; i++) {
        int t = self->phase - 0xc0 + i * 12;
        x -= 16;
        if(t <= 0) t = 0;
        sprite.tile = (sprite.tile & ~0x3ff) | ((0x4780 + (digits[i] << 9)) / 32);
        sprite.attr &= 0xc1fffcff;
        if(scale) {
            int s;
            if(t > 64) continue;
            s = 0x1000 - (t * 0x1000 / 128);
            func_0208b0f0((int)matrix,s,s);
            sprite.attr = (sprite.attr & 0xfe00ff00) | ((y-16)&255) | (((x-8)&0x1ff)<<16);
            sprite.attr = (sprite.attr & 0xc1fffcff) | 0x300 | (func_0207ef90(data_ov002_022d0f7c,matrix)<<25);
        } else if(wave) {
            if(t > 64) continue;
            sprite.attr = (sprite.attr & 0xfe00ff00) | ((y - ((data_020bef80[((t*0x8000/64)>>4)*2] << 4) >> 12))&255) | ((x&0x1ff)<<16);
        } else {
            sprite.attr = (sprite.attr & 0xfe00ff00) | (y&255) | ((x&0x1ff)<<16);
        }
        func_0207f05c(data_ov002_022d0f7c,&sprite,1);
    }
}
