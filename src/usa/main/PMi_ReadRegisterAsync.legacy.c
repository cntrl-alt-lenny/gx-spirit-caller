#include <nitro/pm.h>

typedef struct {
    unsigned short ready;
    unsigned short *out;
} Result;

typedef struct {
    int busy;
    void (*callback)(int result, int *out);
    int *out;
    unsigned int *value;
} State;

extern State data_021a8304;
extern Result data_021a832c[5];
/* PMi_ReadRegisterAsync: ask for value `index`. PMi_CommonCallback stores the answer in *value. */
int PMi_ReadRegisterAsync(int index, unsigned short *value, void (*callback)(int result, int *out),
    int *out) {
    if (PMi_Lock() == 0) {
        return 1;
    }
    data_021a832c[index].ready = 0;
    data_021a8304.callback = callback;
    data_021a8304.out = out;
    data_021a832c[index].out = value;
    PMi_SendPxiData((index & 0xff) | 0x03006500);
    return 0;
}
