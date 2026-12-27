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
extern Settings data_020fe55c;
extern char data_020fe64c[];
extern char *data_0219d9d4;
extern Record data_0219d9d8;
extern void *gOsThreadInfo[];
extern int strcmp(const char *left, const char *right);
extern int DwcHttp_InitRequest(void *self, Settings *params);
extern void DWCi_BM_GetWiFiInfo(Record *rec);
extern int func_0203f7c0(void *self, void *, void *wide);
extern int func_02041fd0(void *arg0);
extern void DwcHttp_StartRequestThread(void *self, int a1);

int func_0204014c(int arg) {
    if (strcmp(data_020fe55c.name, data_020fe64c) != 0) {
        data_020fe55c.flag = 1;
    }
    data_020fe55c.fields[2] = *(int *)(data_0219d9d4 + 0x120c);
    data_020fe55c.fields[3] = *(int *)(data_0219d9d4 + 0x1210);
    if (DwcHttp_InitRequest(*(void **)(data_0219d9d4 + 0x1314), &data_020fe55c) != 0) return 4;
    if (arg == 1) DWCi_BM_GetWiFiInfo(&data_0219d9d8);
    *(int *)(data_0219d9d4 + 0x1004) = func_0203f7c0(*(void **)(data_0219d9d4 + 0x1314), data_0219d9d4 + 0x1200, (void *)((unsigned int)data_0219d9d4 + 0x11cc));
    if (*(int *)(data_0219d9d4 + 0x1004) != 0) return 4;
    if (func_02041fd0(*(void **)(data_0219d9d4 + 0x1314)) != 0) return 4;
    DwcHttp_StartRequestThread(*(void **)(data_0219d9d4 + 0x1314), OS_GetThreadPriority(gOsThreadInfo[1]) - 1);
    return 0;
}

