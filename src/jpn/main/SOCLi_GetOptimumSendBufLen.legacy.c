#include <nitro/os_irq.h>

typedef struct {
    char pad[0x2c];
    unsigned short limit2c;
    unsigned short limit2e;
} Limits;

typedef struct {
    char pad[0xa4];
    Limits *limits;
} Context;

typedef struct {
    void *head;
    Context *context;
} GlobalList;

typedef struct {
    char pad[0x24];
    int limit;
} Settings;

extern GlobalList gOsThreadInfo;
extern Settings data_0219ec0c;
int SOCLi_GetOptimumSendBufLen(int size) {
    Limits *limits = gOsThreadInfo.context->limits;
    int saved = OS_DisableIrq();
    int quantum;
    int count;

    if (limits != 0) {
        int a = limits->limit2e;

        if (a != 0 && limits->limit2c != 0) {
            int b = limits->limit2c;
            int cap = data_0219ec0c.limit;

            if (a > b) {
                a = b;
            }
            if (a > cap) {
                a = cap;
            }
            quantum = a * 2;
        } else {
            quantum = data_0219ec0c.limit * 2;
        }
    } else {
        quantum = data_0219ec0c.limit * 2;
    }
    OS_RestoreIrq(saved);
    if (quantum > 0) {
        count = size / quantum;
        if (count > 0) {
            return quantum * count;
        }
    }
    return size;
}
