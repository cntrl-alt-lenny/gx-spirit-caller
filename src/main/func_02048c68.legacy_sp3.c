typedef unsigned char u8;
typedef struct { int key, field4, source; } Entry;
typedef struct { int id; char pad[0xa8]; } Item;
typedef struct { int state, count, status; Item *items; } Request;
typedef struct { char pad[0x108]; int x108; } Conn;
typedef struct { int x0,x4,x8,xc; } Status;
typedef void (*StatusCb)(Conn **pp, Status *st, void *user);
typedef struct { int mode; void **conn; char pad[0x14]; u8 index, changed, phase; } State;
extern State *gDwcFriends;
extern int func_02048108(void);
extern void func_0204861c(void **obj, Request *req, int index);
extern int func_02048880(int value);
extern int func_020489c4(int a);
extern int func_02048b08(void *arr, int count, int target);
extern int func_0204918c(int index);
extern void DWC_LoginIdToUserName(int context, void *entry, void *out);
extern void DWC_SetGsProfileId(void *self, int a1);
extern int DWC_GetGsProfileId(int context, Entry *request);
extern void DWCi_SetBuddyFriendData(int a0);
extern int DWC_IsBuddyFriendData(int a0);
extern int func_02055654(void **self, int key);
extern int func_02055738(void **a0, int a1, int *out);
extern int func_020557b8(void **self, int index, void *out);
extern int func_020558fc(void **self, int *out);
extern int func_02055d58(Conn **pp,int a1,int a2,int a3,int a4,int a5,int a6,int a7,StatusCb cb,void *user);
void func_02048c68(Entry *entries, int count) {
    int n;
    int i;
    struct { int words[6]; } small;
    struct { int key; char pad[0x20c]; } item;
    int j;
    int key;
    if (gDwcFriends->phase == 0) {
        func_02048880(func_020558fc(gDwcFriends->conn, &n));
        for (i=0; i<n; i++) {
            func_02048880(func_020557b8(gDwcFriends->conn,i,&item));
            for (j=0; j<count; j++) {
                if (item.key == func_0204918c(j)) {
                    int offset = j * 12;
                    if (!DWC_IsBuddyFriendData((int)entries + offset)) {
                        void *slot = (char *)entries + offset;
                        DWC_SetGsProfileId(slot,item.key);
                        DWCi_SetBuddyFriendData((int)slot);
                        gDwcFriends->changed=1;
                    }
                    break;
                }
            }
            if (j==count) {
                func_02048880(func_02055654(gDwcFriends->conn,item.key));
                n--;
                i--;
            }
        }
        gDwcFriends->phase=1;
    }
    while (gDwcFriends->index < count) {
        key=func_0204918c(gDwcFriends->index);
        if (key != 0) {
            if (!func_02048b08(entries,gDwcFriends->index,key)) {
                func_02048880(func_02055738(gDwcFriends->conn,key,&i));
                if (i == -1) func_020489c4(key);
            }
        } else {
            if (DWC_GetGsProfileId(func_02048108(),&entries[gDwcFriends->index]) == -1) {
                DWC_LoginIdToUserName(func_02048108(),&entries[gDwcFriends->index],&small);
                {
                    State *state = gDwcFriends;
                    func_02055d58((Conn **)state->conn,0,0,0,0,(int)&small,0,0,(StatusCb)func_0204861c,(void *)state->index);
                }
                gDwcFriends->phase=2;
                return;
            }
        }
        gDwcFriends->index++;
    }
}







