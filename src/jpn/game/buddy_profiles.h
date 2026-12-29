#ifndef GAME_BUDDY_PROFILES_H_
#define GAME_BUDDY_PROFILES_H_

#include "../game/buddy_service.h"

/* Maintain buddy profiles, process requests and search profile lists. */

extern void DArray_ClearItems(DArray *array);
extern void *DArray_FindByCallback(DArray *array, int (*fn)(void *, void *), void *arg);
extern void *DArray_FindInsertionPoint(void *key, char *base, int n, int size, int (*cmp)(void *,
    void *), int *found);
extern void *DArray_FindLinearMatch(void *key, char *base, int n, int size, int (*cmp)(void *,
    void *));
extern void DArray_GrowArray(DArray *array);
extern void DArray_InsertItem(DArray *array, void *item, int index);
extern void DArray_RemoveSlot(DArray *array, int index);
extern void DArray_VisitItems(DArray *array, void (*fn)(void *, void *), void *arg);
extern int Gp_AuthoriseBuddy(GpConnection **connection, int profileId);
extern int Gp_DeleteBuddy(GpConnection **connection, int profileId);
extern void Gp_DestroyConnection(GpConnection **pp);
extern int Gp_DiscardBuddyRequest(GpConnection **connection, int profileId);
extern void Gp_Disconnect(GpConnection **obj);
extern int Gp_GetBuddyCount(GpConnection **connection, int *count);
extern int Gp_GetBuddyIndex(GpConnection **connection, int profileId, int *index);
extern int Gp_InitConnection(GpConnection **out, int productId, int namespaceId);
extern int Gp_IsBuddy(GpConnection **connection, int profileId);
extern int Gp_RequestBuddy(GpConnection **connection, int profileId, char *reason);
extern int Gp_SendBuddyMessage(GpConnection **connection, int profileId, char *text);
extern int Gp_SetCallback(GpConnection **pp, int index, GpCallbackFunction callback, void *user);
extern int Gp_SetProfileField(GpConnection **connection, int field, char *value);
extern int Gp_SetStatus(GpConnection **connection, int status, char *statusString,
    char *locationString);
extern int Gp_UpdateConnection(GpConnection **connection);
extern int Gpi_AuthoriseBuddy(GpConnection **connection, int profileId);
/* Clear the buddy, both signatures and the request count. */
extern int Gpi_ClearProfileFields(GpConnection **connection, GpProfile *profile, void *unused);
extern int Gpi_DeleteBuddy(GpConnection **connection, int profileId);
extern void Gpi_RequestLargerSocketBuffers(int socket);
extern void Gpi_FreePeerMessage(void *item);
extern int Gpi_IsValidDate(int day, int month, int year);
extern void Gpi_MakeAlphanumericString(char *out, int n);
extern int Gpi_MatchProfileByNickEmail(GpConnection **connection, GpProfile *profile, void *arg);
extern int Gpi_ProcessSearchOperation(GpConnection **connection, GpOperation *operation);
/* Return zero if the profile was removed. */
extern int Gpi_ReleaseProfileData(GpConnection **connection, GpProfile *profile, void *unused);
extern int Gpi_SetProfileTextField(GpConnection **connection, int field, char *value);
extern int Gpi_ShiftBuddyIndex(GpConnection **connection, GpProfile *profile, void *arg);
extern int Gpi_UnpackDate(GpConnection **connection, int date, int *dayOut, int *monthOut,
    int *yearOut);
extern int GsHash_CountItems(HashTable *p);
extern void *GsHash_FindByCallback(HashTable *table, int (*fn)(void *, void *), void *arg);
extern void GsHash_VisitItems(HashTable *table, void (*fn)(void *, void *), void *arg);

#endif /* GAME_BUDDY_PROFILES_H_ */
