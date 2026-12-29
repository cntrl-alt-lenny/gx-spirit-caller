#include <runtime/stdio.h>
#include "../game/buddy_service.h"

extern void Gpi_MakeAlphanumericString(char *out, int length);

extern char gGpiRequestFinalTag[];    /* \final\ */
extern char gGpiChallengeKey[];    /* \challenge\ */
extern char gGpiUserIdKey[];    /* \userid\ */
extern char gGpiLoginProfileIdKey[];    /* \profileid\ */
extern char gGpiLoginUniqueNickKey[];    /* \uniquenick\ */
extern char gGpiLoginUserFormat[];    /* %s@%s */
extern char gGpiLoginProofFormat[];    /* %s%s%s%s%s%s */
extern char gGpiLoginProofSpaces[];    /* 48 spaces */
extern char gGpiProductIdKey[];    /* \productid\ */
extern char gGpiGameNameKey[];    /* \gamename\ */
extern char gGpiNamespaceIdKey[];    /* \namespaceid\ */
extern char gGpiRequestIdOneField[];    /* \id\1 */
extern char gGpiLoginKey[];    /* \login\ */
extern char gGpiLoginAuthTokenKey[];    /* \authtoken\ */
extern char gGpiLoginUserKey[];    /* \user\ */
extern char gGpiLoginUserAtSign[];    /* @ */
extern char gGpiLoginResponseKey[];    /* \response\ */
extern char gGpiLoginFirewallField[];    /* \firewall\1 */
extern char gGpiPortKey[];    /* \port\ */
extern char gGsGameName[];    /* the name of the game for the service */

static inline unsigned short swapPort(unsigned short port) {
    return ((port >> 8) & 0xff) | ((port << 8) & 0xff00);
}

/* Answers the challenge of the server. The password is not sent, only a digest made of it (or of
 * the token's password), the user and both challenges. The user is the token, else the unique nick,
 * else nick@email. */
int Gpi_AppendLoginRequest(GpConnection **connection, GpLogin *login) {
    GpConnection *c = *connection;
    char *text;
    GpProfile *profile;
    char response[GP_DIGEST_SIZE];
    char buffer[0x200];
    char nickAndEmail[0x51];

    Gpi_MakeAlphanumericString(login->clientChallenge, 32);
    if (login->tokenPassword[0]) {
        text = login->tokenPassword;
    } else {
        text = c->password;
    }
    Gs_FormatDigestHex(text, Runtime_GetStringLength(text), login->passwordDigest);
    if (login->authToken[0]) {
        text = login->authToken;
    } else if (c->uniqueNick[0]) {
        text = c->uniqueNick;
    } else {
        sprintf(nickAndEmail, gGpiLoginUserFormat, c->nick, c->email);
        text = nickAndEmail;
    }
    sprintf(buffer, gGpiLoginProofFormat, login->passwordDigest, gGpiLoginProofSpaces, text,
            login->clientChallenge, login->serverChallenge, login->passwordDigest);
    Gs_FormatDigestHex(buffer, Runtime_GetStringLength(buffer), response);
    if (c->keepProfiles) {
        Gpi_FindProfileByNickEmail(connection, c->nick, c->email, &profile);
        if (profile) {
            c->userId = profile->userId;
            c->profileId = profile->profileId;
        }
    }
    Gpi_AppendString(connection, &c->outputBuffer, gGpiLoginKey);
    Gpi_AppendString(connection, &c->outputBuffer, gGpiChallengeKey);
    Gpi_AppendString(connection, &c->outputBuffer, login->clientChallenge);
    if (login->authToken[0]) {
        Gpi_AppendString(connection, &c->outputBuffer, gGpiLoginAuthTokenKey);
        Gpi_AppendString(connection, &c->outputBuffer, login->authToken);
    } else if (c->uniqueNick[0]) {
        Gpi_AppendString(connection, &c->outputBuffer, gGpiLoginUniqueNickKey);
        Gpi_AppendString(connection, &c->outputBuffer, c->uniqueNick);
    } else {
        Gpi_AppendString(connection, &c->outputBuffer, gGpiLoginUserKey);
        Gpi_AppendString(connection, &c->outputBuffer, c->nick);
        Gpi_AppendString(connection, &c->outputBuffer, gGpiLoginUserAtSign);
        Gpi_AppendString(connection, &c->outputBuffer, c->email);
    }
    if (c->userId) {
        Gpi_AppendString(connection, &c->outputBuffer, gGpiUserIdKey);
        Gpi_AppendInt(connection, &c->outputBuffer, c->userId);
    }
    if (c->profileId) {
        Gpi_AppendString(connection, &c->outputBuffer, gGpiLoginProfileIdKey);
        Gpi_AppendInt(connection, &c->outputBuffer, c->profileId);
    }
    Gpi_AppendString(connection, &c->outputBuffer, gGpiLoginResponseKey);
    Gpi_AppendString(connection, &c->outputBuffer, response);
    if (c->firewall == 1) {
        Gpi_AppendString(connection, &c->outputBuffer, gGpiLoginFirewallField);
    }
    Gpi_AppendString(connection, &c->outputBuffer, gGpiPortKey);
    Gpi_AppendInt(connection, &c->outputBuffer, (short)swapPort(c->peerPort));
    Gpi_AppendString(connection, &c->outputBuffer, gGpiProductIdKey);
    Gpi_AppendInt(connection, &c->outputBuffer, c->productId);
    Gpi_AppendString(connection, &c->outputBuffer, gGpiGameNameKey);
    Gpi_AppendString(connection, &c->outputBuffer, gGsGameName);
    Gpi_AppendString(connection, &c->outputBuffer, gGpiNamespaceIdKey);
    Gpi_AppendInt(connection, &c->outputBuffer, c->namespaceId);
    Gpi_AppendString(connection, &c->outputBuffer, gGpiRequestIdOneField);
    Gpi_AppendString(connection, &c->outputBuffer, gGpiRequestFinalTag);
    return GP_NO_ERROR;
}
