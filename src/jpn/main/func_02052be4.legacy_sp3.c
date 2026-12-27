/* func_02052be4: 3-way dispatcher on DWCi_Acc_GetFlag_DataType(arg1) (fresh call
 * each time, never cached). DWCi_Acc_GetFriendKey returns a 64-bit value
 * (occupies r0:r1), so func_02053414's 2nd arg (a local buffer
 * address) naturally lands in r2, not r1 -- no extra register move
 * needed, matching the target's instruction sequence exactly.
 */

#include <nitro/dwc_friend.h>

typedef struct {
    char _pad[0x24];
    int f24;
} Arg0Struct02052c58;

extern void func_02053414(long long key, void *text);
extern void DWCi_Acc_LoginIdToUserName(void *login, int b, void *out);

void func_02052be4(Arg0Struct02052c58 *arg0, void *arg1) {
    char local[0x24];

    if (DWCi_Acc_GetFlag_DataType(arg1) == 3) {
        DWC_IsBuddyFriendData(arg1);
        return;
    }
    if (DWCi_Acc_GetFlag_DataType(arg1) == 2) {
        func_02053414(DWCi_Acc_GetFriendKey(arg1), local);
        return;
    }
    if (DWCi_Acc_GetFlag_DataType(arg1) == 1) {
        DWCi_Acc_LoginIdToUserName(arg1, arg0->f24, local + 0xd);
    }
}
