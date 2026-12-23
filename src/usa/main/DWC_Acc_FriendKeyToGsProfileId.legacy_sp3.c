/* DWC_Acc_FriendKeyToGsProfileId: the low word of a 64-bit friend key, which is the profile's number, or 0 when the
 * key is not valid (DWC_Acc_CheckFriendKey). */
extern int DWC_Acc_CheckFriendKey(unsigned long long key, int code);

unsigned int DWC_Acc_FriendKeyToGsProfileId(unsigned long long key, int code) {
    if (DWC_Acc_CheckFriendKey(key, code)) return (unsigned int)(key & 0xffffffff);
    return 0;
}
