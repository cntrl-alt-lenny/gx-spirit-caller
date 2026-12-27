typedef unsigned char u8;
typedef struct { int key, field4, source; } Entry;
typedef struct { int id; char pad[0xa8]; } Item;
typedef struct { int state, count, status; Item *items; } Request;
typedef struct { char pad[0x108]; int x108; } Conn;
typedef struct { int x0,x4,x8,xc; } Status;
typedef void (*StatusCb)(Conn **pp, Status *st, void *user);
typedef struct { int mode; void **conn; char pad[0x14]; u8 index, changed, phase; } State;
extern State *gDwcFriends;
extern void *DwcLogin_GetUserData(void);
extern void func_0204861c(void **obj, Request *req, int index);
extern int DwcFriends_CheckBuddyResult(int result);
extern int func_020489c4(int a);
extern int func_02048b08(void *arr, int count, int target);
extern int DwcFriends_GetFriendProfileId(int index);
extern void DWC_LoginIdToUserName(void *context, void *entry, void *out);
extern void DWC_SetGsProfileId(void *self, int profileId);
extern int DWC_GetGsProfileId(void *self, Entry *request);
extern void DWCi_SetBuddyFriendData(void *friendData);
extern int DWC_IsBuddyFriendData(const void *friendData);
extern int func_02055654(void **self, int value);
extern int Gp_GetBuddyIndex(void **a0, int a1, int *out);
extern int Gp_GetBuddyStatus(void **self, int index, void *out);
extern int func_020558fc(void **self, int *out);
extern int Gp_SearchProfiles(Conn **pp,int a1,int a2,int a3,int a4,int a5,int a6,int a7,StatusCb cb,void *user);
void func_02048c68(Entry *entries, int count) {
    int n;
    int i;
    struct { int words[6]; } small;
    struct { int key; char pad[0x20c]; } item;
    int j;
    int key;
    if (gDwcFriends->phase == 0) {
        DwcFriends_CheckBuddyResult(func_020558fc(gDwcFriends->conn, &n));
        for (i=0; i<n; i++) {
            DwcFriends_CheckBuddyResult(Gp_GetBuddyStatus(gDwcFriends->conn,i,&item));
            for (j=0; j<count; j++) {
                if (item.key == DwcFriends_GetFriendProfileId(j)) {
                    int offset = j * 12;
                    /* Word arithmetic keeps the first slot address calculation separate. */
                    if (!DWC_IsBuddyFriendData((void *)((unsigned int)entries + offset))) {
                        void *slot = (char *)entries + offset;
                        DWC_SetGsProfileId(slot,item.key);
                        DWCi_SetBuddyFriendData(slot);
                        gDwcFriends->changed=1;
                    }
                    break;
                }
            }
            if (j==count) {
                DwcFriends_CheckBuddyResult(func_02055654(gDwcFriends->conn,item.key));
                n--;
                i--;
            }
        }
        gDwcFriends->phase=1;
    }
    while (gDwcFriends->index < count) {
        key=DwcFriends_GetFriendProfileId(gDwcFriends->index);
        if (key != 0) {
            if (!func_02048b08(entries,gDwcFriends->index,key)) {
                DwcFriends_CheckBuddyResult(Gp_GetBuddyIndex(gDwcFriends->conn,key,&i));
                if (i == -1) func_020489c4(key);
            }
        } else {
            if (DWC_GetGsProfileId(DwcLogin_GetUserData(),&entries[gDwcFriends->index]) == -1) {
                DWC_LoginIdToUserName(DwcLogin_GetUserData(),&entries[gDwcFriends->index],&small);
                {
                    State *state = gDwcFriends;
                    Gp_SearchProfiles((Conn **)state->conn,0,0,0,0,(int)&small,0,0,(StatusCb)func_0204861c,(void *)state->index);
                }
                gDwcFriends->phase=2;
                return;
            }
        }
        gDwcFriends->index++;
    }
}







