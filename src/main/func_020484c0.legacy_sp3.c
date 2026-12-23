#include <nitro/dwc_friend.h>
#include <runtime/string_compare.h>

typedef unsigned char u8;
typedef struct { int words[3]; } Entry;
typedef struct { char pad[0x14]; int count; Entry *entries; } State;
typedef struct { int state; int id; char pad[0x86]; u8 name[1]; } Request;
extern State *data_0219dc80;
extern int func_02048108(void);
extern int func_020489c4(int a);
extern void DWC_LoginIdToUserName(int context, void *entry, char *out);
extern int DWC_GetGsProfileId(int context, void *entry);
/* The existing void thunk preserves the integer returned by DWCi_Acc_GetFlag_DataType. */
extern int func_02053644(void *p);
/* Existing definition takes one argument; this caller explicitly supplies r1 too. */
extern int func_02055938(void *arg0, int id);
extern int func_02055a18(void *arg0, int id);
void func_020484c0(void *obj, Request *req) {
    int found = 0;
    int i;
    int offset;
    int id;
    char buf[0x15];
    if (req->state != 0) return;
    i = 0;
    if (data_0219dc80->count > 0) {
        offset = 0;
        do {
            if (func_02053644((char *)data_0219dc80->entries + offset) == 1) {
                DWC_LoginIdToUserName(func_02048108(), (char *)data_0219dc80->entries + offset, buf);
                if (strcmp((const u8 *)buf, req->name) == 0) {
                    func_02055a18(obj, req->id);
                    DWC_SetGsProfileId((char *)data_0219dc80->entries + offset, req->id);
                    found = 1;
                }
            } else if (func_02053644((char *)data_0219dc80->entries + offset) == 3 || func_02053644((char *)data_0219dc80->entries + offset) == 2) {
                id = req->id;
                if (id == DWC_GetGsProfileId(func_02048108(), (char *)data_0219dc80->entries + offset)) {
                    func_02055a18(obj, id);
                    found = 1;
                }
            }
            i++;
            offset += 12;
        } while (i < data_0219dc80->count);
    }
    if (found) func_020489c4(req->id);
    else func_02055938(obj, req->id);
}
