typedef struct {
    char pad_0[4];
    int field_4;
    int field_8;
    int field_c;
} data_021a83e4_t;

extern data_021a83e4_t data_021a83e4;
extern int PMi_Lock(void);
extern void PMi_SendPxiData(void *data);

int PM_GetLEDPatternAsync(int *pattern, void (*callback)(int result, int *out), int *arg) {
    if (PMi_Lock() == 0) {
        return 1;
    }
    data_021a83e4.field_4 = (int)callback;
    data_021a83e4.field_8 = (int)arg;
    data_021a83e4.field_c = (int)pattern;
    PMi_SendPxiData((void *)0x03006700);
    return 0;
}
