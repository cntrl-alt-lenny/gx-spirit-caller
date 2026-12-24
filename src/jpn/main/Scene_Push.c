extern char data_02105824[];
extern char gSharedState[];
extern void *Scene_GetMode(void);

void Scene_Push(void)
{
    unsigned int base = (unsigned int)data_02105824;
    unsigned int count = *(unsigned int *)(base + 0x80);
    char *rec;
    *(unsigned int *)(base + 0x80) = count + 1;
    rec = (char *)(count * 0x10 + base);
    *(void **)(count * 0x10 + base) = Scene_GetMode();
    *(int *)(rec + 4) = *(int *)(gSharedState + 0x3c);
    *(int *)(rec + 8) = *(int *)(gSharedState + 0x40);
    *(int *)(rec + 0xc) = *(int *)(gSharedState + 0x44);
}
