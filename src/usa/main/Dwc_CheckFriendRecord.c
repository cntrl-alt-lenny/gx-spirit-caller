/* Dwc_CheckFriendRecord: DWC_IsValidFriendData under another name. */

#include <nitro/dwc_friend.h>

int Dwc_CheckFriendRecord(const void *friendData) {
    return DWC_IsValidFriendData(friendData);
}
