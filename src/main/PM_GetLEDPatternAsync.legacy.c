typedef struct {
    char pad_0[4];
    int field_4;
    int field_8;
    int field_c;
} data_021a83e4_t;

extern data_021a83e4_t data_021a83e4;
extern int PMi_Lock(void);
extern void PMi_SendPxiData(void *p);

int PM_GetLEDPatternAsync(int *a0, void (*a1)(int result, int *out), int *a2) {
    if (PMi_Lock() == 0) {
        return 1;
    }
    data_021a83e4.field_4 = (int)a1;
    data_021a83e4.field_8 = (int)a2;
    data_021a83e4.field_c = (int)a0;
    PMi_SendPxiData((void *)0x03006700);
    return 0;
}
