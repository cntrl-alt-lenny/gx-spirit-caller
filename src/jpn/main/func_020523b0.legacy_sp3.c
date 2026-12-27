#include <nitro/os_time.h>

typedef unsigned long long u64;
typedef struct {
    char *buffer;
    int x4, x8;
    int offset;
    int x10;
    int length;
    int x18;
    unsigned char active;
    char pad1d[7];
    u64 tick;
    unsigned int interval;
} Rec;
typedef struct {
    char pad[0x600];
    void (*complete)(int, int);
    int x604;
    void (*timer)(int);
    int x60c;
    unsigned short chunk;
} Context;
extern Context *data_0219e30c;
extern int func_02046964(int a0);
extern int func_020469f0(unsigned char **out);
extern int Dwc_GetLocalPlayerId(void);
extern int DwcData_GetSendSpace(int unused0);
/* The wrapper names its first argument void *self; this caller passes a byte slot ID. */
extern void DwcData_SendToPlayer(int self, void *a, int b, int c);
extern unsigned char func_020522dc(int idx);
extern void *DwcData_GetPlayerSlot(int idx);
extern u64 _ll_udiv(u64, u64);
void func_020523b0(void) {
    unsigned char *list;
    int count;
    int i;
    int id;
    Rec *rec;
    u64 now;
    int size;
    if (data_0219e30c == 0) return;
    count = func_020469f0(&list);
    for (i = 0; i < count; i++) {
        id = list[i];
        if (func_02046964(id)) {
            rec = DwcData_GetPlayerSlot(id);
            if (data_0219e30c->timer && rec->interval) {
                now = OS_GetTick();
                if ((unsigned int)_ll_udiv((now - rec->tick) << 6, 0x82ea) > rec->interval) {
                    data_0219e30c->timer(id);
                    rec->tick = now;
                }
            }
        }
        if (id != Dwc_GetLocalPlayerId() && func_020522dc(id) == 1) {
            rec = DwcData_GetPlayerSlot(id);
            size = data_0219e30c->chunk;
            if (rec->length - rec->offset <= size) size = rec->length - rec->offset;
            if (DwcData_GetSendSpace(id) >= size) {
                DwcData_SendToPlayer(id, rec->buffer + rec->offset, size, 1);
                rec->offset += size;
                int length = rec->length;
                if (rec->offset == length) {
                    rec->active = 0;
                    rec->buffer = 0;
                    rec->offset = 0;
                    rec->length = 0;
                    if (data_0219e30c->complete) data_0219e30c->complete(length, id);
                }
            }
        }
    }
}


