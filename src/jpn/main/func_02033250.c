typedef struct {
    char           _pad[0xc];
    unsigned short name[0x1a];
} info_020332a4_t;

typedef struct {
    char            _pad[0xdf4];
    info_020332a4_t info;
} obj_020332a4_t;

extern void MI_CpuFill8(void *p, int v, int size);

void func_02033250(obj_020332a4_t *o, const unsigned short *src) {
    info_020332a4_t *info = &o->info;
    int i;

    MI_CpuFill8(info->name, 0, sizeof(info->name));
    for (i = 0; i < 0x1a; i++) {
        if (src[i] == 0) {
            info->name[i] = 0;
            break;
        }
        info->name[i] = src[i];
    }
    info->name[0x19] = 0;
}
