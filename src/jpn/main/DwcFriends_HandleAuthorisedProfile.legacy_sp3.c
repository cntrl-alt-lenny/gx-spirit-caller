#include <nitro/dwc_friend.h>
#include <runtime/string_compare.h>

typedef unsigned char u8;
typedef struct { int words[3]; } Entry;
typedef struct { char pad[0x14]; int count; Entry *entries; } State;
typedef struct { int state; int id; char pad[0x86]; u8 name[1]; } Request;
extern State *gDwcFriends;
extern void *DwcLogin_GetUserData(void);
extern int func_02048984(Entry *table, int count, int key);
extern void func_02048f38(int index);
extern void DWC_LoginIdToUserName(void *context, void *entry, char *out);
extern int DWC_GetGsProfileId(void *self, void *entry);
extern int func_020535d0(void *friendData);
void DwcFriends_HandleAuthorisedProfile(void *obj, Request *req, void *unused2) {
    int i;
    int found = 0;
    int ok = 1;
    int offset;
    int id;
    char buf[0x15];
    if (req->state != 0) return;
    i = 0;
    if (gDwcFriends->count > 0) {
        offset = 0;
        do {
            if (func_020535d0((char *)gDwcFriends->entries + offset) == 1) {
                DWC_LoginIdToUserName(DwcLogin_GetUserData(), (char *)gDwcFriends->entries + offset, buf);
                if (strcmp((const u8 *)buf, req->name) == 0) {
                    DWC_SetGsProfileId((char *)gDwcFriends->entries + offset, req->id);
                    DWCi_SetBuddyFriendData((char *)gDwcFriends->entries + offset);
                    found = 1;
                }
            } else if (func_020535d0((char *)gDwcFriends->entries + offset) == 3 || func_020535d0((char *)gDwcFriends->entries + offset) == 2) {
                if (DWC_IsBuddyFriendData((char *)gDwcFriends->entries + offset) == 1) {
                    ok = 0;
                } else {
                    id = req->id;
                    if (id == DWC_GetGsProfileId(DwcLogin_GetUserData(), (char *)gDwcFriends->entries + offset)) {
                        DWC_SetGsProfileId((char *)gDwcFriends->entries + offset, id);
                        DWCi_SetBuddyFriendData((char *)gDwcFriends->entries + offset);
                        found = 1;
                    }
                }
            }
            i++;
            offset += 12;
        } while (i < gDwcFriends->count);
    }
    if (found == 0) return;
    {
        int r = func_02048984(gDwcFriends->entries, gDwcFriends->count, req->id);
        if (ok) func_02048f38(r);
    }
    *((char *)gDwcFriends + 0x1d) = 1;
}
