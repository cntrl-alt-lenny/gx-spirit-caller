#include "game/profile_text.h"
#include "game/buddy_profiles.h"
#include "game/runtime_math.h"
#include <runtime/stdio.h>
#include <runtime/string_compare.h>

#include "game/buddy_service.h"

extern float _d2f(double);

/* The answer to OPERATION_GET_PROFILE: reads the profile, stores it if profiles are kept, and gives
 * it to the game. A peer that waits for the profile can go on. */
int Gpi_HandleProfileReply(GpConnection **connection, GpOperation *operation, char *line) {
    int profileId;
    GpConnection *c = *connection;
    GpProfile *profile;
    GpCallback callback;
    char value[0x40];
    char nick[GP_NICK_SIZE], uniqueNick[GP_UNIQUE_NICK_SIZE], email[GP_EMAIL_SIZE];
    char firstName[GP_FIRST_NAME_SIZE], lastName[GP_LAST_NAME_SIZE], aim[GP_AIM_SIZE];

    GpPeer *peer;
    int keepSignature;
    GpProfileReply *reply;
    int result;

    if (Gpi_HandleServerError(connection, line, 1)) {
        return GP_SERVER_ERROR;
    }
    if (strncmp((unsigned char *)line, (unsigned char *)gGpiProfileReplyTag, 4)) {
        Gpi_SetError(connection, GP_ERROR_UNEXPECTED_DATA, gGpiProfileUnexpectedDataError);
        Gpi_QueueError(connection, GP_CONNECTION_FAILED, GP_FATAL);
        return GP_CONNECTION_FAILED;
    }
    if (!Gpi_CopyCommandValue(line, gGpiProfileIdKey, value, 0x40)) {
        Gpi_SetError(connection, GP_ERROR_UNEXPECTED_DATA, gGpiProfileUnexpectedDataError);
        Gpi_QueueError(connection, GP_CONNECTION_FAILED, GP_FATAL);
        return GP_CONNECTION_FAILED;
    }
    profileId = atol(value);
    if (profileId <= 0) {
        Assert_Fail(gGpiAssertProfileIdPositive, gGpiInfoFileName, 0, 0x15a);
    }
    Gpi_FindProfile(connection, profileId, &profile);
    GpProfileInfo info = {0};
    char homepage[GP_HOMEPAGE_SIZE];
    info.nick = nick;
    info.uniqueNick = uniqueNick;
    info.email = email;
    info.firstName = firstName;
    info.lastName = lastName;
    info.homepage = homepage;
    info.aim = aim;
    if (!Gpi_CopyCommandValue(line, gGpiNickKey, info.nick, GP_NICK_SIZE)) {
        info.nick[0] = 0;
    }
    if (!Gpi_CopyCommandValue(line, gGpiProfileUniqueNickKey, info.uniqueNick,
        GP_UNIQUE_NICK_SIZE)) {
        info.uniqueNick[0] = 0;
    }
    if (!Gpi_CopyCommandValue(line, gGpiEmailKey, info.email, GP_EMAIL_SIZE)) {
        info.email[0] = 0;
    }
    if (!Gpi_CopyCommandValue(line, gGpFirstNameKey, info.firstName, GP_FIRST_NAME_SIZE)) {
        info.firstName[0] = 0;
    }
    if (!Gpi_CopyCommandValue(line, gGpiLastNameKey, info.lastName, GP_LAST_NAME_SIZE)) {
        info.lastName[0] = 0;
    }
    if (!Gpi_CopyCommandValue(line, gGpIcqUinKey, value, 0x40)) {
        info.icquin = -1;
    } else {
        info.icquin = atol(value);
    }
    if (!Gpi_CopyCommandValue(line, gGpiHomepageKey, info.homepage, GP_HOMEPAGE_SIZE)) {
        info.homepage[0] = 0;
    }
    if (!Gpi_CopyCommandValue(line, gGpiZipCodeKey, info.zipCode, GP_ZIP_CODE_SIZE)) {
        info.zipCode[0] = 0;
    }
    if (!Gpi_CopyCommandValue(line, gGpiCountryCodeKey, info.countryCode, GP_COUNTRY_CODE_SIZE)) {
        info.countryCode[0] = 0;
    }
    if (!Gpi_CopyCommandValue(line, gGpiLongitudeKey, value, 0x40)) {
        info.longitude = 0;
    } else {
        info.longitude = _d2f(Runtime_ParseDoubleValue(value));
    }
    if (!Gpi_CopyCommandValue(line, gGpiLatitudeKey, value, 0x40)) {
        info.latitude = 0;
    } else {
        info.latitude = _d2f(Runtime_ParseDoubleValue(value));
    }
    if (!Gpi_CopyCommandValue(line, gGpiProfileLocationKey, info.place, GP_PLACE_SIZE)) {
        info.place[0] = 0;
    }
    if (!Gpi_CopyCommandValue(line, gGpiBirthdayKey, value, 0x40)) {
        info.birthDay = 0;
        info.birthMonth = 0;
        info.birthYear = 0;
    } else {
        result = Gpi_UnpackDate(connection, atol(value), &info.birthDay, &info.birthMonth, &info.birthYear);
        if (result) {
            return result;
        }
    }
    if (!Gpi_CopyCommandValue(line, gGpi_SexKey, value, 0x40)) {
        info.sex = GP_SEX_UNKNOWN;
    } else if (value[0] == '0') {
        info.sex = GP_SEX_MALE;
    } else if (value[0] == '1') {
        info.sex = GP_SEX_FEMALE;
    } else {
        info.sex = GP_SEX_UNKNOWN;
    }
    if (!Gpi_CopyCommandValue(line, gGpiPmaskKey, value, 0x40)) {
        info.pmask = -1;
    } else {
        info.pmask = atol(value);
    }
    if (!Gpi_CopyCommandValue(line, gGpiAimKey, info.aim, GP_AIM_SIZE)) {
        info.aim[0] = 0;
    }
    if (!Gpi_CopyCommandValue(line, gGpiPicKey, value, 0x40)) {
        info.pic = 0;
    } else {
        info.pic = atol(value);
    }
    if (!Gpi_CopyCommandValue(line, gGpiOccKey, value, 0x40)) {
        info.occ = 0;
    } else {
        info.occ = atol(value);
    }
    if (!Gpi_CopyCommandValue(line, gGpiIndKey, value, 0x40)) {
        info.ind = 0;
    } else {
        info.ind = atol(value);
    }
    if (!Gpi_CopyCommandValue(line, gGpiIncKey, value, 0x40)) {
        info.inc = 0;
    } else {
        info.inc = atol(value);
    }
    if (!Gpi_CopyCommandValue(line, gGpiMarKey, value, 0x40)) {
        info.mar = 0;
    } else {
        info.mar = atol(value);
    }
    if (!Gpi_CopyCommandValue(line, gGpiChcKey, value, 0x40)) {
        info.chc = 0;
    } else {
        info.chc = atol(value);
    }
    if (!Gpi_CopyCommandValue(line, gGpiI1Key, value, 0x40)) {
        info.i1 = 0;
    } else {
        info.i1 = atol(value);
    }
    if (!Gpi_CopyCommandValue(line, gGpiO1Key, value, 0x40)) {
        info.o1 = 0;
    } else {
        info.o1 = atol(value);
    }
    if (!Gpi_CopyCommandValue(line, gGpiInfoConnKey, value, 0x40)) {
        info.conn = 0;
    } else {
        info.conn = atol(value);
    }
    if (!Gpi_CopyCommandValue(line, gGpiProfileSignatureKey, value, 0x40)) {
        Gpi_SetError(connection, GP_ERROR_UNEXPECTED_DATA, gGpiProfileUnexpectedDataError);
        Gpi_QueueError(connection, GP_CONNECTION_FAILED, GP_FATAL);
        return GP_CONNECTION_FAILED;
    }
    peer = c->peers;
    keepSignature = c->keepProfiles;
    for (; peer; peer = peer->next) {
        if (peer->profileId == profileId && peer->state == PEER_WAIT_PROFILE) {
            if (!profile) {
                profile = Gpi_GetOrCreateProfile(connection, profileId);
            }
            peer->state = PEER_HAS_PROFILE;
            keepSignature = 1;
        }
    }
    if (!profile && c->keepProfiles) {
        profile = Gpi_GetOrCreateProfile(connection, profileId);
    }
    if (keepSignature) {
        GsMem_Free(profile->peerSignature);
        profile->peerSignature = 0;
        profile->peerSignature = Gs_DuplicateString(value);
    }
    if (c->keepProfiles) {
        Gpi_StoreProfileInfo(connection, profile, &info);
    }
    callback = operation->callback;
    if (callback.function) {
        reply = GsMem_Alloc(sizeof(GpProfileReply));
        if (!reply) {
            Gpi_SetErrorString(connection, gGpiProfileOutOfMemoryText);
            return GP_OUT_OF_MEMORY;
        }
        Gpi_CopyProfileInfo(&info, reply);
        reply->result = GP_NO_ERROR;
        reply->profileId = profileId;
        result = Gpi_QueueCallback(connection, callback, reply, operation, CALLBACK_PLAIN);
        if (result) {
            return result;
        }
    }
    Gpi_RemoveOperation(connection, operation);
    return GP_NO_ERROR;
}
