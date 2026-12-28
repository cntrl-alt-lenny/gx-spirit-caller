/* Dwc_HandleBuddyMessage: a message from a friend came through the presence server. If it is a command for a
 * match ("GPCM3vMAT...") and its version is ours, carry it out while a match is being set up, or
 * while one of type HOST or JOIN is running. */
#include "../game/dwc_session.h"
#include <runtime/string.h>
#include <runtime/string_size.h>

enum { MAX_VERSION_LENGTH = 10 };

extern char gDwcBuddyMessageTag[];        /* "GPCM" */
extern char gDwcMatchMessageTag[];        /* "MAT" */

extern int DwcFriends_HandleAuthorisationNotice(GpConnection **gp, GpMessage *message, void *user);
extern void DwcMatch_HandleBuddyCommand(int unused, int profileId, char *command);
extern unsigned int strtoul(const char *text, char **end, int base);

void Dwc_HandleBuddyMessage(GpConnection **gp, void *reply, void *user) {
    GpMessage *message = reply;
    char version[12] = {0};
    char *text = message->text;
    unsigned int length;

    if (DwcFriends_HandleAuthorisationNotice(gp, message, user)) {
        return;
    }
    if (memcmp(text, gDwcBuddyMessageTag, Runtime_GetStringLength(gDwcBuddyMessageTag))) {
        return;
    }
    text += Runtime_GetStringLength(gDwcBuddyMessageTag);
    length = Strchr(text, 'v') - text;
    strncpy(version, text, length);
    if (length > MAX_VERSION_LENGTH) {
        return;
    }
    if (strtoul(version, 0, 10) != DWC_MATCH_VERSION) {
        return;
    }
    text += length + 1;
    if (memcmp(text, gDwcMatchMessageTag, Runtime_GetStringLength(gDwcMatchMessageTag))) {
        return;
    }
    if (gDwcControl->state == DWC_SESSION_MATCHING
        || (gDwcControl->state == DWC_SESSION_MATCHED
            && (gDwcControl->match.type == DWC_MATCH_HOST
                || gDwcControl->match.type == DWC_MATCH_JOIN))) {
        text += Runtime_GetStringLength(gDwcMatchMessageTag);
        DwcMatch_HandleBuddyCommand((int)gp, message->profileId, text);
    }
}
