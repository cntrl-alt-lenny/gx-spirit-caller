typedef struct {
    unsigned int a, b;
    unsigned char pad8[0x14];
    struct { unsigned int low8:8; unsigned int :24; };
    unsigned char pad20[4];
    struct { unsigned int :17; unsigned int mid4:4; unsigned int :11; };
} state_t;
extern state_t data_02102bb0;
extern void func_02001cec(state_t *p, int a, int b);
extern void func_02004f3c(int a, char *b, int c, int d, int e, int f);
extern int func_02005488(char *text, int size);
extern void func_02094410(int value, void *dst, unsigned int count);
extern void func_0209445c(int *src, int *dst, unsigned int count);

void func_ov016_021b286c(int tile, char *buffer, char *text, int size) {
    int width = size / 8;
    char *dst;
    char *second;
    int i;
    int row;
    func_02094410(0, buffer, size);
    func_02001cec(&data_02102bb0, width / 8, 2);
    func_02004f3c((int)&data_02102bb0, text, (int)buffer,
        (width - func_02005488(text, 12)) / 2, 2, 12);
    dst = (char *)(0x6600000 + (tile << 7));
    func_02094410(0, dst, 0x400);
    i = 0;
    if ((width / 32) * 2 <= 0) return;
    second = buffer + (width * 8) / 2;
    row = 0;
    do {
        func_0209445c((int *)(buffer + ((i / 2) * 256) / 2),
            (int *)(dst + (i * 256) / 2), 0x80);
        func_0209445c((int *)(second + ((i / 2) * 256) / 2),
            (int *)(dst + ((i + 1) * 256) / 2), 0x80);
        i += 2;
        row++;
    } while (i < (width / 32) * 2);
}
