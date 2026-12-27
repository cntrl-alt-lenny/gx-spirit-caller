#include <nitro/os_sync.h>

typedef struct {
    unsigned long long a;
    unsigned long long b;
    unsigned short info;
    char tail[2];
} Record;
typedef struct {
    char *name;
    int fields[4];
    int flag;
    int tail;
} Settings;
extern Settings data_020fe47c;
extern char data_020fe56c[];
extern char *data_0219d8f4;
extern Record data_0219d8f8;
extern void *gOsThreadInfo[];
extern int strcmp(const char *left, const char *right);
extern int DwcHttp_InitRequest(void *self, Settings *params);
extern void DWCi_BM_GetWiFiInfo(Record *rec);
extern int func_0203f770(void *self, void *, void *wide);
extern int func_02041f80(void *arg0);
extern void DwcHttp_StartRequestThread(void *self, int a1);

int func_020400fc(int arg) {
    if (strcmp(data_020fe47c.name, data_020fe56c) != 0) {
        data_020fe47c.flag = 1;
    }
    data_020fe47c.fields[2] = *(int *)(data_0219d8f4 + 0x120c);
    data_020fe47c.fields[3] = *(int *)(data_0219d8f4 + 0x1210);
    if (DwcHttp_InitRequest(*(void **)(data_0219d8f4 + 0x1314), &data_020fe47c) != 0) return 4;
    if (arg == 1) DWCi_BM_GetWiFiInfo(&data_0219d8f8);
    *(int *)(data_0219d8f4 + 0x1004) = func_0203f770(*(void **)(data_0219d8f4 + 0x1314), data_0219d8f4 + 0x1200, (void *)((unsigned int)data_0219d8f4 + 0x11cc));
    if (*(int *)(data_0219d8f4 + 0x1004) != 0) return 4;
    if (func_02041f80(*(void **)(data_0219d8f4 + 0x1314)) != 0) return 4;
    DwcHttp_StartRequestThread(*(void **)(data_0219d8f4 + 0x1314), OS_GetThreadPriority(gOsThreadInfo[1]) - 1);
    return 0;
}

