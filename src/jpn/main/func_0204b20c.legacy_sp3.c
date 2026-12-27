#include "../game/match_record.h"

extern int DwcFriends_GetFriendProfileId(int a);

int func_0204b20c(int target) {
    int i;

    if (DwcMatch_GetWork()->unk2f4 == 0) {
        return 0;
    }

    for (i = 0; i < DwcMatch_GetWork()->unk33c; i++) {
        int ret = DwcFriends_GetFriendProfileId(*(unsigned char *)((char *)DwcMatch_GetWork() + i + 0x2fc));
        if (ret > 0 && ret == target) {
            return 1;
        }
    }
    return 0;
}
