/* nitro/dwc_friend.h: friend records of the Wi-Fi library.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NITRO_DWC_FRIEND_H_
#define NITRO_DWC_FRIEND_H_

#ifdef __cplusplus
extern "C" {
#endif

int DWC_IsValidFriendData(const void *friendData);
int DWC_IsBuddyFriendData(const void *friendData);
/* The kind of record: the lowest two bits of its flags. */
int DWCi_Acc_GetFlag_DataType(const void *friendData);
void DWCi_Acc_SetFlag_DataType(void *friendData, int type);
void DWCi_SetBuddyFriendData(void *friendData);
void DWC_SetGsProfileId(void *friendData, int profileId);
unsigned long long DWCi_Acc_GetFriendKey(const void *friendData);
unsigned long long DWCi_Acc_GetUserId(const void *login);

#ifdef __cplusplus
}
#endif

#endif
