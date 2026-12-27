extern void *DwcData_GetPlayerSlot(int idx);
extern int DwcData_CanSendMessage(int a0, int a1);
extern void func_020526f4(char *a0, int a1, int a2);
extern void DwcData_SendToPlayer(int self, void *a, int b, int c);
extern int DwcData_GetSendSpace(int self);
extern char *data_0219e30c;

typedef struct {
    void *data;
    int pad4[2];
    int done;
    int pad10;
    int size;
    int pad18;
    unsigned char active;
} Slot;

int func_02052974(int kind, int id, void *data, int size) {
    Slot *slot;
    char header[8];
    int count;
    int total;
    void (*cb)(int, int);
    slot = DwcData_GetPlayerSlot(id);
    if (DwcData_CanSendMessage(id, kind) == 0) return 0;
    slot->active = 1;
    slot->data = data;
    slot->done = 0;
    slot->size = size;
    func_020526f4(header, kind, size);
    DwcData_SendToPlayer(id, header, 8, 1);
    count = *(unsigned short *)(data_0219e30c + 0x610);
    if (size <= count) count = size;
    if (count > DwcData_GetSendSpace(id)) return 1;
    DwcData_SendToPlayer(id, data, count, 1);
    slot->done += count;
    total = slot->size;
    if (slot->done == total) {
        slot->active = 0;
        slot->data = 0;
        slot->done = 0;
        slot->size = 0;
        cb = *(void (**)(int, int))(data_0219e30c + 0x600);
        if (cb != 0 && kind == 1) cb(total, id);
    }
    return 1;
}

