/* DwcFriends_ReconcileBuddyList: bring the saved friends and the presence server's list of them into line. First
 * mark the saved friends that are in the list, and delete from it who is not saved. Then ask each
 * saved friend who is not in the list to be one; a friend of whom only the login ID is known must
 * be searched for first, and DwcFriends_HandleSearchResults goes on from there. */
#include "../game/dwc_session.h"
#include <nitro/dwc_friend.h>

extern void *DwcLogin_GetUserData(void);
extern void DwcFriends_HandleSearchResults(GpConnection **gp, GpProfileSearchReply *reply,
                                           void *arg);
extern int DwcFriends_CheckBuddyResult(int result);
extern int DwcFriends_RequestBuddy(int profileId);
extern int DwcFriends_RemoveDuplicate(DwcRecord *friends, int friendIndex, int profileId);
extern int DwcFriends_GetFriendProfileId(int friendIndex);
extern void DWC_LoginIdToUserName(DwcUserData *userData, DwcRecord *loginId, char *out);
extern int DWC_GetGsProfileId(DwcUserData *userData, DwcRecord *friendRecord);
extern int Gp_DeleteBuddy(GpConnection **gp, int profileId);
extern int Gp_GetBuddyIndex(GpConnection **gp, int profileId, int *index);
extern int Gp_GetBuddyStatus(GpConnection **gp, int index, GpBuddyStatus *status);
extern int Gp_GetBuddyCount(GpConnection **gp, int *buddyCount);

void DwcFriends_ReconcileBuddyList(DwcRecord *friends, int friendCount) {
    int buddyCount;
    int buddyIndex;
    char userName[DWC_USER_NAME_SIZE];
    GpBuddyStatus status;
    int i;
    int profileId;

    if (gDwcFriends->phase == DWC_UPDATE_START) {
        DwcFriends_CheckBuddyResult(Gp_GetBuddyCount(gDwcFriends->gp, &buddyCount));
        for (buddyIndex = 0; buddyIndex < buddyCount; buddyIndex++) {
            DwcFriends_CheckBuddyResult(Gp_GetBuddyStatus(gDwcFriends->gp, buddyIndex, &status));
            for (i = 0; i < friendCount; i++) {
                if (status.profileId == DwcFriends_GetFriendProfileId(i)) {
                    int offset = i * sizeof(DwcRecord);

                    /* The original works out the address twice; the two casts keep that. */
                    if (!DWC_IsBuddyFriendData((void *)((unsigned int)friends + offset))) {
                        DwcRecord *friendRecord = (DwcRecord *)((char *)friends + offset);

                        DWC_SetGsProfileId(friendRecord, status.profileId);
                        DWCi_SetBuddyFriendData(friendRecord);
                        gDwcFriends->isChanged = 1;
                    }
                    break;
                }
            }
            if (i == friendCount) {
                DwcFriends_CheckBuddyResult(Gp_DeleteBuddy(gDwcFriends->gp, status.profileId));
                buddyCount--;
                buddyIndex--;
            }
        }
        gDwcFriends->phase = DWC_UPDATE_ADD_BUDDIES;
    }
    while (gDwcFriends->checkedCount < friendCount) {
        profileId = DwcFriends_GetFriendProfileId(gDwcFriends->checkedCount);
        if (profileId != 0) {
            if (!DwcFriends_RemoveDuplicate(friends, gDwcFriends->checkedCount, profileId)) {
                DwcFriends_CheckBuddyResult(
                    Gp_GetBuddyIndex(gDwcFriends->gp, profileId, &buddyIndex));
                if (buddyIndex == -1) {
                    DwcFriends_RequestBuddy(profileId);
                }
            }
        } else {
            if (DWC_GetGsProfileId(DwcLogin_GetUserData(), &friends[gDwcFriends->checkedCount])
                == -1) {
                DwcFriendsWork *work;

                DWC_LoginIdToUserName(DwcLogin_GetUserData(), &friends[gDwcFriends->checkedCount],
                                      userName);
                work = gDwcFriends;
                Gp_SearchProfiles(work->gp, 0, 0, 0, 0, userName, 0, 0,
                                  DwcFriends_HandleSearchResults, (void *)work->checkedCount);
                gDwcFriends->phase = DWC_UPDATE_SEARCHING;
                return;
            }
        }
        gDwcFriends->checkedCount++;
    }
}
