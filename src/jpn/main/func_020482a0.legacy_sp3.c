#include <nitro/dwc_friend.h>
#include <runtime/string_compare.h>

typedef unsigned char u8;
typedef struct { int words[3]; } Entry;
typedef struct { char pad[0x14]; int count; Entry *entries; } State;
typedef struct { int state; int id; char pad[0x86]; u8 name[1]; } Request;
extern State *data_0219dba0;
extern int func_02048094(void);
extern int func_02048984(Entry *table, int count, int key);
extern void func_02048f38(int index);
extern void DWC_LoginIdToUserName(int context, void *entry, char *out);
extern int DWC_GetGsProfileId(int context, void *entry);
extern int func_020535d0(void *p);
void func_020482a0(void *obj, Request *req) {
    int i;
    int found = 0;
    int ok = 1;
    int offset;
    int id;
    char buf[0x15];
    if (req->state != 0) return;
    i = 0;
    if (data_0219dba0->count > 0) {
        offset = 0;
        do {
            if (func_020535d0((char *)data_0219dba0->entries + offset) == 1) {
                DWC_LoginIdToUserName(func_02048094(), (char *)data_0219dba0->entries + offset, buf);
                if (strcmp((const u8 *)buf, req->name) == 0) {
                    DWC_SetGsProfileId((char *)data_0219dba0->entries + offset, req->id);
                    DWCi_SetBuddyFriendData((char *)data_0219dba0->entries + offset);
                    found = 1;
                }
            } else if (func_020535d0((char *)data_0219dba0->entries + offset) == 3 || func_020535d0((char *)data_0219dba0->entries + offset) == 2) {
                if (DWC_IsBuddyFriendData((char *)data_0219dba0->entries + offset) == 1) {
                    ok = 0;
                } else {
                    id = req->id;
                    if (id == DWC_GetGsProfileId(func_02048094(), (char *)data_0219dba0->entries + offset)) {
                        DWC_SetGsProfileId((char *)data_0219dba0->entries + offset, id);
                        DWCi_SetBuddyFriendData((char *)data_0219dba0->entries + offset);
                        found = 1;
                    }
                }
            }
            i++;
            offset += 12;
        } while (i < data_0219dba0->count);
    }
    if (found == 0) return;
    {
        int r = func_02048984(data_0219dba0->entries, data_0219dba0->count, req->id);
        if (ok) func_02048f38(r);
    }
    *((char *)data_0219dba0 + 0x1d) = 1;
}
