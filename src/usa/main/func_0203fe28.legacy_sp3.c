typedef unsigned long long u64;
extern char *data_0219d8f4;
extern void func_0203f728(int a);
extern int func_0203fc20(void);
extern int func_020400fc(int arg);
extern void func_0204185c(void *self);
extern void func_02091680(unsigned int delay);
extern void func_02091a0c(char *self);
extern void func_02092660(void *self);
extern void func_020926d0(char *self);
extern u64 func_02092fc8(void);
extern u64 _ll_udiv(u64 a, u64 b);

void func_0203fe28(void) {
    int retries = 0;
    int mode;
    int status;
    u64 start;
    for (;;) {
        if (*(int *)(*(char **)(data_0219d8f4 + 0x1314) + 0x1ba0) != 0)
            func_02091a0c(*(char **)(data_0219d8f4 + 0x1314) + 0x1b34);
        status = *(int *)(*(char **)(data_0219d8f4 + 0x1314) + 0x1020);
        if (status != 8) {
            *(int *)(data_0219d8f4 + 0x1008) = 0x4e84;
            status = *(int *)(*(char **)(data_0219d8f4 + 0x1314) + 0x1020);
            if (status == 7) { func_0203f728(20); return; }
            if (retries > 2) {
                if (status == 2) { func_0203f728(9); return; }
                if (status == 3) { func_0203f728(11); return; }
                func_0203f728(13); return;
            }
            ++retries;
            mode = 1;
        } else {
            status = func_0203fc20();
            switch (status) {
            case 21: func_0203f728(21); return;
            case 16:
                if (retries > 2) { func_0203f728(16); return; }
                ++retries;
                mode = 0;
                break;
            case 17: func_0203f728(status); return;
            default:
                if (retries >= 2) { func_0203f728(status); return; }
                ++retries;
                mode = 1;
                break;
            }
        }
        start = func_02092fc8();
        while (_ll_udiv((func_02092fc8() - start) << 6, 0x82ea) < 5000) {
            func_020926d0(data_0219d8f4 + 0x13d8);
            if (*(int *)(data_0219d8f4 + 0x13f0) == 1) {
                *(int *)(data_0219d8f4 + 0x1008) = 0x4e84;
                func_02092660(data_0219d8f4 + 0x13d8);
                func_0203f728(20); return;
            }
            func_02092660(data_0219d8f4 + 0x13d8);
            func_02091680(5000);
        }
        func_0204185c(*(void **)(data_0219d8f4 + 0x1314));
        func_020926d0(data_0219d8f4 + 0x13d8);
        *(int *)(data_0219d8f4 + 0x1004) = func_020400fc(mode);
        if (*(int *)(data_0219d8f4 + 0x1004) != 0) {
            *(int *)(data_0219d8f4 + 0x1008) = 0x4e84;
            func_02092660(data_0219d8f4 + 0x13d8);
            return;
        }
        func_02092660(data_0219d8f4 + 0x13d8);
    }
}
