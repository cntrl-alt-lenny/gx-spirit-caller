extern char data_02105904[];
extern char gSharedState[];
extern void *Scene_GetMode(void);

void Scene_RecordCurrent(void)
{
    int count = *(int *)(data_02105904 + 0x80);
    char *rec = data_02105904 + count * 0x10;
    *(void **)(data_02105904 + count * 0x10) = Scene_GetMode();
    *(int *)(rec + 4) = *(int *)(gSharedState + 0x3c);
    *(int *)(rec + 8) = *(int *)(gSharedState + 0x40);
    *(int *)(rec + 0xc) = *(int *)(gSharedState + 0x44);
}
