typedef struct { char pad[12]; } Entry;
typedef struct { char pad[0x1d]; unsigned char changed; } State;
extern State *gDwcFriends;
extern void func_02048bc0(Entry *table, int index, int arg);
extern int DwcFriends_GetFriendProfileId(int index);
extern void DWC_SetGsProfileId(void *self, int profileId);
extern void DWCi_SetBuddyFriendData(void *friendData);
/* The original reads the return from this forwarding thunk. */
extern int func_02053644(void *friendData);
extern int DWC_IsBuddyFriendData(const void *friendData);
int func_020489f8(Entry *table, int count, int key) {
    int result = -1;
    int value, i, j;
    for (i = 0; i < count; i++) {
        value = DwcFriends_GetFriendProfileId(i);
        if (value != 0) {
            if (value == key) result = i;
            for (j = i + 1; j < count; j++) {
                if (value == DwcFriends_GetFriendProfileId(j)) {
                    if (func_02053644((void *)((int)table + i * 12)) == 2 && func_02053644(&table[j]) == 3)
                        DWC_SetGsProfileId(&table[i], value);
                    if (DWC_IsBuddyFriendData(&table[j]) != 0)
                        DWCi_SetBuddyFriendData(&table[i]);
                    func_02048bc0(table, j, i);
                    gDwcFriends->changed = 1;
                }
            }
        }
    }
    return result;
}


