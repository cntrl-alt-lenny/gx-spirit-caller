#ifndef GAME_DWC_ACCOUNT_H_
#define GAME_DWC_ACCOUNT_H_

#include "../game/saved_user.h"

/* Create user and login records and check friend identifiers. */

extern int DWC_Acc_CheckFriendKey(unsigned long long id, int extra);
extern unsigned long long DWC_Acc_CreateFriendKey(int profileId, unsigned int gameCode);
extern unsigned int DWC_Acc_FriendKeyToGsProfileId(unsigned long long key, int code);
extern int DWCi_Acc_CheckConsoleUserId(DwcRecord *p);
extern void DWCi_Acc_ClearDirty(DwcUserData *obj);
extern void DWCi_Acc_CreateTempLoginId(void *self);
extern void DWCi_Acc_CreateUserData(DwcUserData *self, int value);
extern unsigned int DWCi_Acc_GetFlags(const void *record);
extern int DWCi_Acc_GetGsProfileId(void *friendData);
extern int DWCi_Acc_GetPlayerId(void *loginId);
extern int DWCi_Acc_IsAuthentic(const void *p);
extern int DWCi_Acc_IsDirty(DwcUserData *p);
extern int DWCi_Acc_IsValidLoginId(const DwcRecord *login);
extern void DWCi_Acc_LoginIdToUserName(void *loginId, unsigned int gameCode, char *userName);
extern int DWCi_Acc_SetFlags(void *record, int flags);
extern void DWCi_Acc_SetFriendKey(DwcRecord *entry, unsigned long long key);
extern void DWCi_Acc_SetGsProfileId(void *friendData, int profileId);
extern void DWCi_Acc_SetLoginIdToUserData(DwcUserData *userData, DwcRecord *loginId, int profileId);
extern int DWCi_Acc_SetMaskBits(int *word, int value, int shift, int mask);
extern void DWCi_Acc_SetPlayerId(void *loginId, int playerId);
extern void DWCi_Acc_U64ToString32(unsigned long long v, int bits, char *out);
extern void Dwc_ClearBuddyFlag(void *record);
extern void Dwc_ClearUserDataDirtyFlag(DwcUserData *userData);
extern void Dwc_CreateUserRecord(DwcUserData *userData, int gameCode);
extern void Dwc_FormatFriendKey(unsigned long long key, void *text);
extern int Dwc_GetFriendDataType(const void *friendData);
extern void Dwc_InspectLoginIds(DwcUserData *userData);
extern void Dwc_InspectRecord(DwcUserData *userData, DwcRecord *record);
extern int Dwc_IsUserDataDirty(DwcUserData *userData);

#endif /* GAME_DWC_ACCOUNT_H_ */
