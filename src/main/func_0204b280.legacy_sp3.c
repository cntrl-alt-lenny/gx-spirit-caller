extern void *DwcMatch_GetWork(void);
extern int DwcFriends_GetFriendProfileId(int index);

int func_0204b280(int target) {
    int i;

    if (*(int *)((char *)DwcMatch_GetWork() + 0x2fc) == 0) {
        return 0;
    }

    for (i = 0; i < *(int *)((char *)DwcMatch_GetWork() + 0x344); i++) {
        int ret = DwcFriends_GetFriendProfileId(*(unsigned char *)((char *)DwcMatch_GetWork() + i + 0x304));
        if (ret > 0 && ret == target) {
            return 1;
        }
    }
    return 0;
}
