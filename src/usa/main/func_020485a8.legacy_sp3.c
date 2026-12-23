typedef unsigned char u8;
typedef struct { int id; char pad[0xa8]; } Item;
typedef struct { int state, count, status; Item *items; } Request;
typedef struct { int mode; char pad[0x14]; void *entries; u8 count, busy, changed; } State;
extern State *data_0219dba0;
extern int func_0204880c(int value);
extern int func_02048950(int a);
extern int func_02048a94(void *arr, int count, int target);
extern void func_02048f38(int index);
extern void DWC_SetGsProfileId(void *self, int a1);
extern void DWCi_SetBuddyFriendData(int a0);
/* The void C thunk forwards the integer return of DWCi_Acc_GetFlag_DataType, read here. */
extern int func_020535d0(void *p);
extern int func_020556c4(void **a0, int a1, int *out);
void func_020485a8(void **obj, Request *req, int index) {
    int i;
    int result;
    if (req->state == 0 && req->count != 0 && func_020535d0((char *)data_0219dba0->entries + index * 12) != 0) {
        if (data_0219dba0->mode != 1) return;
        data_0219dba0->busy = 1;
        for (i = 0; i < req->count; i++) {
            if (func_02048a94(data_0219dba0->entries, index, req->items[i].id)) {
                data_0219dba0->count++;
                data_0219dba0->changed = 1;
                req->status = 0x601;
                return;
            }
        }
        for (i = 0; i < req->count; i++) {
            func_0204880c(func_020556c4(obj, req->items[i].id, &result));
            if (result == -1) {
                func_02048950(req->items[i].id);
            } else {
                DWC_SetGsProfileId((char *)data_0219dba0->entries + index * 12, req->items[0].id);
                DWCi_SetBuddyFriendData((int)((char *)data_0219dba0->entries + index * 12));
                func_02048f38(index);
                data_0219dba0->count++;
                data_0219dba0->changed = 1;
                req->status = 0x601;
                return;
            }
        }
        if (req->status != 0x600) {
            data_0219dba0->count++;
            data_0219dba0->changed = 1;
        }
    } else {
        if (req->state != 0) {
            if (func_0204880c(req->state) != 0) return;
        } else {
            if (data_0219dba0->mode != 1 && func_020535d0((char *)data_0219dba0->entries + index * 12) != 0) return;
            data_0219dba0->count++;
            data_0219dba0->changed = 1;
        }
    }
}

