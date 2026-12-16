struct Fade {
    unsigned : 23;
    signed int start : 8;
    unsigned : 1;
    signed int end : 8;
    signed int from : 8;
    signed int to : 8;
    unsigned step : 8;
    unsigned remaining : 8;
    unsigned mode : 1;
    unsigned screens : 2;
};

extern struct State {
    char pad[0x1f74];
    struct Fade fade;
} data_ov000_021c7c8c;
extern struct Page {
    char pad[0xf74];
    struct Fade fade;
} data_ov000_021c8c8c;
extern const short data_020bef80[][2];
extern void func_ov000_021ab5ac(int idx, int val);
extern void func_ov000_021ab688(int idx, int a, int b);

int func_ov000_021b2db4(void) {
    struct State *p = &data_ov000_021c7c8c;
    int left, value;

    if (data_ov000_021c8c8c.fade.remaining) {
        left = p->fade.remaining - p->fade.step;
        if (left < 0)
            left = 0;
        switch (p->fade.mode) {
        case 0:
            value = (((p->fade.end - p->fade.start) * data_020bef80[(((255 - left) << 14) / 255) >> 4][0]) >> 12) + p->fade.start;
            if (p->fade.screens & 2)
                func_ov000_021ab5ac(1, value);
            if (p->fade.screens & 1)
                func_ov000_021ab5ac(0, value);
            break;
        case 1:
            value = (((p->fade.to - p->fade.from) * data_020bef80[(((255 - left) << 14) / 255) >> 4][0]) >> 12) + p->fade.from;
            if (p->fade.screens & 2)
                func_ov000_021ab688(1, value, 16 - value);
            if (p->fade.screens & 1)
                func_ov000_021ab688(0, value, 16 - value);
            break;
        }
        p->fade.remaining = left;
    }
    return 1;
}
