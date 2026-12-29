#include "../game/buddy_service.h"

/* A random generator of its own: set the seed, and get a number from `lower` to below `upper`. */
extern void Gs_SetRandomSeed(int seed);
extern int Gs_GetRandomInRange(int lower, int upper);
extern void Gs_EncodeBase64Variant(char *src, signed char *dst, int size, int variant);

extern char gGpiNewUserTag[];    /* \newuser\ */
extern char gGpiNewUserEmailKey[];    /* \email\ */
extern char gGpiNewUserNickKey[];    /* \nick\ */
extern char gGpiPasswordEncKey[];    /* \passwordenc\ */
extern char gGpiProductIdKey[];    /* \productid\ */
extern char gGpiGameNameKey[];    /* \gamename\ */
extern char gGsGameName[];    /* the name of the game for the service */
extern char gGpiNamespaceIdKey[];    /* \namespaceid\ */
extern char gGpiLoginUniqueNickKey[];    /* \uniquenick\ */
extern char gGpiCdKeyEncKey[];    /* \cdkeyenc\ */
extern char gGpiRequestIdOneField[];    /* \id\1 */
extern char gGpiRequestFinalTag[];    /* \final\ */

#define SCRAMBLE_SEED 0x79707367

/* Password and CD key are scrambled with random numbers from a fixed seed, then sent as text. */
int Gpi_AppendNewUserRequest(GpConnection **connection, GpLogin *login) {
    GpConnection *c = *connection;
    char password[GP_PASSWORD_SIZE];
    signed char encodedPassword[0x2d];
    char cdKey[GP_CD_KEY_SIZE];
    signed char encodedCdKey[0x5f];
    unsigned int i, length;

    length = Runtime_GetStringLength(c->password);
    Gs_SetRandomSeed(SCRAMBLE_SEED);
    for (i = 0; i < length; i++) {
        password[i] = c->password[i] ^ (char)Gs_GetRandomInRange(0, 255);
    }
    password[i] = 0;
    Gs_EncodeBase64Variant(password, encodedPassword, length, 1);
    Gpi_AppendString(connection, &c->outputBuffer, gGpiNewUserTag);
    Gpi_AppendString(connection, &c->outputBuffer, gGpiNewUserEmailKey);
    Gpi_AppendString(connection, &c->outputBuffer, c->email);
    Gpi_AppendString(connection, &c->outputBuffer, gGpiNewUserNickKey);
    Gpi_AppendString(connection, &c->outputBuffer, c->nick);
    Gpi_AppendString(connection, &c->outputBuffer, gGpiPasswordEncKey);
    Gpi_AppendString(connection, &c->outputBuffer, (char *)encodedPassword);
    Gpi_AppendString(connection, &c->outputBuffer, gGpiProductIdKey);
    Gpi_AppendInt(connection, &c->outputBuffer, c->productId);
    Gpi_AppendString(connection, &c->outputBuffer, gGpiGameNameKey);
    Gpi_AppendString(connection, &c->outputBuffer, gGsGameName);
    Gpi_AppendString(connection, &c->outputBuffer, gGpiNamespaceIdKey);
    Gpi_AppendInt(connection, &c->outputBuffer, c->namespaceId);
    Gpi_AppendString(connection, &c->outputBuffer, gGpiLoginUniqueNickKey);
    Gpi_AppendString(connection, &c->outputBuffer, c->uniqueNick);
    if (login->cdKey[0] != 0) {
        unsigned int keyLength;

        keyLength = Runtime_GetStringLength(login->cdKey);
        Gs_SetRandomSeed(SCRAMBLE_SEED);
        for (i = 0; i < keyLength; i++) {
            cdKey[i] = login->cdKey[i] ^ (char)Gs_GetRandomInRange(0, 255);
        }
        cdKey[i] = 0;
        Gs_EncodeBase64Variant(cdKey, encodedCdKey, keyLength, 1);
        Gpi_AppendString(connection, &c->outputBuffer, gGpiCdKeyEncKey);
        Gpi_AppendString(connection, &c->outputBuffer, (char *)encodedCdKey);
    }
    Gpi_AppendString(connection, &c->outputBuffer, gGpiRequestIdOneField);
    Gpi_AppendString(connection, &c->outputBuffer, gGpiRequestFinalTag);
    return GP_NO_ERROR;
}
