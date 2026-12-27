#include <nitro/dwc_friend.h>
#include <runtime/string_compare.h>

typedef unsigned char u8;
typedef struct { int words[3]; } Entry;
typedef struct { char pad[0x14]; int count; Entry *entries; } State;
typedef struct { int state; int id; char pad[0x86]; u8 name[1]; } Request;
extern State *gDwcFriends;
extern void *DwcLogin_GetUserData(void);
extern int func_02048950(int a);
extern void DWC_LoginIdToUserName(void *context, void *entry, char *out);
extern int DWC_GetGsProfileId(void *self, void *entry);
extern int func_020535d0(void *friendData);
extern int func_020558c4(void *arg0, int key);
extern int func_020559a4(void *pp, int key);
void func_0204844c(void *obj, Request *req, void *unused2) {
    int found = 0;
    int i;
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
                    func_020559a4(obj, req->id);
                    DWC_SetGsProfileId((char *)gDwcFriends->entries + offset, req->id);
                    found = 1;
                }
            } else if (func_020535d0((char *)gDwcFriends->entries + offset) == 3 || func_020535d0((char *)gDwcFriends->entries + offset) == 2) {
                id = req->id;
                if (id == DWC_GetGsProfileId(DwcLogin_GetUserData(), (char *)gDwcFriends->entries + offset)) {
                    func_020559a4(obj, id);
                    found = 1;
                }
            }
            i++;
            offset += 12;
        } while (i < gDwcFriends->count);
    }
    if (found) func_02048950(req->id);
    else func_020558c4(obj, req->id);
}
