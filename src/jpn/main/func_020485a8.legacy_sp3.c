typedef unsigned char u8;
typedef struct { int id; char pad[0xa8]; } Item;
typedef struct { int state, count, status; Item *items; } Request;
typedef struct { int mode; char pad[0x14]; void *entries; u8 count, busy, changed; } State;
extern State *gDwcFriends;
extern int DwcFriends_CheckBuddyResult(int result);
extern int func_02048950(int a);
extern int func_02048a94(void *arr, int count, int target);
extern void func_02048f38(int index);
extern void DWC_SetGsProfileId(void *self, int profileId);
extern void DWCi_SetBuddyFriendData(void *friendData);
extern int func_020535d0(void *friendData);
extern int Gp_GetBuddyIndex(void **a0, int a1, int *out);
void func_020485a8(void **obj, Request *req, int index) {
    int i;
    int result;
    if (req->state == 0 && req->count != 0 && func_020535d0((char *)gDwcFriends->entries + index * 12) != 0) {
        if (gDwcFriends->mode != 1) return;
        gDwcFriends->busy = 1;
        for (i = 0; i < req->count; i++) {
            if (func_02048a94(gDwcFriends->entries, index, req->items[i].id)) {
                gDwcFriends->count++;
                gDwcFriends->changed = 1;
                req->status = 0x601;
                return;
            }
        }
        for (i = 0; i < req->count; i++) {
            DwcFriends_CheckBuddyResult(Gp_GetBuddyIndex(obj, req->items[i].id, &result));
            if (result == -1) {
                func_02048950(req->items[i].id);
            } else {
                DWC_SetGsProfileId((char *)gDwcFriends->entries + index * 12, req->items[0].id);
                DWCi_SetBuddyFriendData(((char *)gDwcFriends->entries + index * 12));
                func_02048f38(index);
                gDwcFriends->count++;
                gDwcFriends->changed = 1;
                req->status = 0x601;
                return;
            }
        }
        if (req->status != 0x600) {
            gDwcFriends->count++;
            gDwcFriends->changed = 1;
        }
    } else {
        if (req->state != 0) {
            if (DwcFriends_CheckBuddyResult(req->state) != 0) return;
        } else {
            if (gDwcFriends->mode != 1 && func_020535d0((char *)gDwcFriends->entries + index * 12) != 0) return;
            gDwcFriends->count++;
            gDwcFriends->changed = 1;
        }
    }
}

