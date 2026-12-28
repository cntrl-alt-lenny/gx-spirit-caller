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
extern Context *gDwcDataWork;
extern int Dwc_IsPlayerConnected(int a0);
extern int Dwc_GetPlayerList(unsigned char **out);
extern int Dwc_GetLocalPlayerId(void);
extern int DwcData_GetSendSpace(int unused0);
/* The wrapper names its first argument void *self; this caller passes a byte slot ID. */
extern void DwcData_SendToPlayer(int self, void *a, int b, int c);
extern unsigned char DwcData_GetSendState(int idx);
extern void *DwcData_GetPlayerSlot(int idx);
extern u64 _ll_udiv(u64, u64);
void DwcData_UpdateTransfers(void) {
    unsigned char *list;
    int count;
    int i;
    int id;
    Rec *rec;
    u64 now;
    int size;
    if (gDwcDataWork == 0) return;
    count = Dwc_GetPlayerList(&list);
    for (i = 0; i < count; i++) {
        id = list[i];
        if (Dwc_IsPlayerConnected(id)) {
            rec = DwcData_GetPlayerSlot(id);
            if (gDwcDataWork->timer && rec->interval) {
                now = OS_GetTick();
                if ((unsigned int)_ll_udiv((now - rec->tick) << 6, 0x82ea) > rec->interval) {
                    gDwcDataWork->timer(id);
                    rec->tick = now;
                }
            }
        }
        if (id != Dwc_GetLocalPlayerId() && DwcData_GetSendState(id) == 1) {
            rec = DwcData_GetPlayerSlot(id);
            size = gDwcDataWork->chunk;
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
                    if (gDwcDataWork->complete) gDwcDataWork->complete(length, id);
                }
            }
        }
    }
}


