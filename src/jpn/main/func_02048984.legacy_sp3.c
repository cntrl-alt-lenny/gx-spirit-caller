typedef struct { char pad[12]; } Entry;
typedef struct { char pad[0x1d]; unsigned char changed; } State;
extern State *data_0219dba0;
extern void func_02048b4c(Entry *table, int index, int arg);
extern int func_02049118(int index);
extern void DWC_SetGsProfileId(void *self, int a1);
extern void DWCi_SetBuddyFriendData(int a0);
/* The original reads the return from this forwarding thunk. */
extern int func_020535d0(void *p);
extern int DWC_IsBuddyFriendData(int a0);
int func_02048984(Entry *table, int count, int key) {
    int result = -1;
    int value, i, j;
    for (i = 0; i < count; i++) {
        value = func_02049118(i);
        if (value != 0) {
            if (value == key) result = i;
            for (j = i + 1; j < count; j++) {
                if (value == func_02049118(j)) {
                    if (func_020535d0((void *)((int)table + i * 12)) == 2 && func_020535d0(&table[j]) == 3)
                        DWC_SetGsProfileId(&table[i], value);
                    if (DWC_IsBuddyFriendData((int)&table[j]) != 0)
                        DWCi_SetBuddyFriendData((int)&table[i]);
                    func_02048b4c(table, j, i);
                    data_0219dba0->changed = 1;
                }
            }
        }
    }
    return result;
}


