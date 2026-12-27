#include <nitro/dwc_friend.h>

extern int DwcFriends_GetFriendProfileId(int index);
extern void func_02048bc0(void *table, int index, int j);
extern void *gDwcFriends;

int func_02048b08(void *arr, int count, int target) {
    int i;

    for (i = 0; i < count; i++) {
        int val = DwcFriends_GetFriendProfileId(i);
        if (val != 0 && val == target) {
            if (DWC_IsBuddyFriendData((char *)arr + count * 0xc) &&
                !DWC_IsBuddyFriendData((char *)arr + i * 0xc)) {
                func_02048bc0(arr, i, count);
            } else {
                func_02048bc0(arr, count, i);
            }
            *((char *)gDwcFriends + 0x1d) = 1;
            return 1;
        }
    }
    return 0;
}
