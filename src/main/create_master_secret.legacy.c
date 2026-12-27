extern void create_ms_sub(void *output, void *src, void *context);
extern void func_02094688(void *dst, void *src, int n);

extern char data_02101f28[];
extern char data_02101f2c[];
extern char data_02101f30[];

void create_master_secret(void *ctx) {
    char buf[0x30];

    create_ms_sub(buf + 0x0, data_02101f28, ctx);
    create_ms_sub(buf + 0x10, data_02101f2c, ctx);
    create_ms_sub(buf + 0x20, data_02101f30, ctx);

    func_02094688(buf, ctx, 0x30);
}
