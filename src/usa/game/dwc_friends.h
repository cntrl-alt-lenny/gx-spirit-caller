#ifndef GAME_DWC_FRIENDS_H_
#define GAME_DWC_FRIENDS_H_

#include "../game/buddy_service.h"
#include "game/dwc_record.h"

/* Synchronise friend records, buddy requests and presence. */

extern int DwcFriends_CheckBuddyResult(int result);
extern void DwcFriends_DeleteEntry(DwcRecord *friends, int removedIndex, int sameAsIndex);
extern void DwcFriends_DetachWork(void);
extern void DwcFriends_FailUpdate(int a, int b);
extern int DwcFriends_FindAndMergeDuplicates(DwcRecord *friends, int friendCount, int profileId);
extern int DwcFriends_FindFriendIndex(int key);
extern void DwcFriends_FinishUpdate(void);
extern int DwcFriends_GetFriendProfileId(int index);
extern void DwcFriends_HandleAuthorisedProfile(GpConnection **gp, GpProfileReply *profile,
    void *arg);
extern void DwcFriends_HandleBuddyRequest(GpConnection **gp, void *reply, void *user);
extern void DwcFriends_HandleRequesterProfile(GpConnection **gp, GpProfileReply *profile,
    void *arg);
extern void DwcFriends_HandleSearchResults(GpConnection **gp, GpProfileSearchReply *reply,
    void *arg);
extern void DwcFriends_NotifyBuddyStatus(GpConnection **gp, void *reply, void *user);
extern void DwcFriends_NotifyFriendChange(int index);
extern int DwcFriends_PollPresence(void);
extern void DwcFriends_ReconcileBuddyList(DwcRecord *friends, int friendCount);
extern int DwcFriends_RemoveDuplicate(DwcRecord *friends, int friendIndex, int profileId);
extern int DwcFriends_RequestBuddy(int profileId);
extern void DwcFriends_ResetCounterAndTick(void);
extern void DwcFriends_ResetUpdate(void);
extern int DwcFriends_SetCallbackPair(void (*firstFriendCallback)(int, int, void *, int),
    void (*secondFriendCallback)(int, int, int, int, void *));
extern int DwcFriends_SetPresence(int status, char *statusString, char *locationString);
extern void DwcFriends_UpdateFriends(void);

#endif /* GAME_DWC_FRIENDS_H_ */
