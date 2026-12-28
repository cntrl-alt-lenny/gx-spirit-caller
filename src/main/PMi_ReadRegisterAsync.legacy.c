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

extern State gPmiWork;
extern Result gPMi_RegisterReadRequests[5];
/* PMi_ReadRegisterAsync: ask for value `index`. PMi_CommonCallback stores the answer in *value. */
int PMi_ReadRegisterAsync(int index, unsigned short *value, void (*callback)(int result, int *out),
    int *out) {
    if (PMi_Lock() == 0) {
        return 1;
    }
    gPMi_RegisterReadRequests[index].ready = 0;
    gPmiWork.callback = callback;
    gPmiWork.out = out;
    gPMi_RegisterReadRequests[index].out = value;
    PMi_SendPxiData((index & 0xff) | 0x03006500);
    return 0;
}
