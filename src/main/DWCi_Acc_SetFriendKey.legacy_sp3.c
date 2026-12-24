/* DWCi_Acc_SetFriendKey: store a 64-bit friend key in an entry. */
typedef struct {
    unsigned int flags;
    unsigned int keyLow, keyHigh;
} Entry;

void DWCi_Acc_SetFriendKey(Entry *entry, unsigned long long key) {
    entry->keyLow = (unsigned int)key;
    entry->keyHigh = (unsigned int)(key >> 32);
}
