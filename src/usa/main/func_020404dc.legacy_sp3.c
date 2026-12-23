typedef struct Config {
    int words[16];
    void *(*alloc)(void *, unsigned int);
    int tail;
} Config;
extern char data_020fe59c[];
extern char *data_0219d8f4;
extern int data_0219d8f0;
extern int data_0219d8ec;
extern int func_020400fc(int arg);
extern void func_02040428(void);
extern void func_02094500(void *, int, unsigned int);

int func_020404dc(Config *config, void *arg) {
    void *(*alloc)(void *, unsigned int) = config->alloc;
    if (data_0219d8f4 != 0) return 2;
    data_0219d8f4 = alloc(data_020fe59c, 0x13f4);
    if (data_0219d8f4 == 0) return 2;
    func_02094500(data_0219d8f4, 0, 0x13f4);
    *(void **)(data_0219d8f4 + 0x1314) = arg;
    data_0219d8f0 = 0;
    func_02094500(data_0219d8f4 + 0x1008, 0, 0x1c4);
    *(int *)(data_0219d8f4 + 0x1008) = 0x4e84;
    *(Config *)(data_0219d8f4 + 0x11cc) = *config;
    *(unsigned short *)(data_0219d8f4 + 0x11fe) = 0;
    *(unsigned char *)(data_0219d8f4 + 0x120b) = 0;
    *(int *)(data_0219d8f4 + 0x1004) = func_020400fc(1);
    if (*(int *)(data_0219d8f4 + 0x1004) != 0)
        return *(int *)(data_0219d8f4 + 0x1004);
    data_0219d8ec = 0;
    func_02040428();
    return 0;
}

