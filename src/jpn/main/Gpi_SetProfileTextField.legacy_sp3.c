#include "../game/buddy_profiles.h"
#include "../game/character_tables.h"

#include <runtime/stdio.h>
#include "../game/buddy_service.h"

extern void *__memcpy(void *dst, const void *src, unsigned long size);
extern char gGpiInvalidInfoError[];
extern char gGpiInvalidValueError[];
extern char gGpiNickKey[];    /* \nick\ */
extern char gGpiProfileUniqueNickKey[];    /* \uniquenick\ */
extern char gGpiEmailKey[];    /* \email\ */
extern char gGpiPasswordKey[];    /* \password\ */
extern char gGpFirstNameKey[];    /* \firstname\ */
extern char gGpiLastNameKey[];    /* \lastname\ */
extern char gGpiHomepageKey[];    /* \homepage\ */
extern char gGpiZipCodeKey[];    /* \zipcode\ */
extern char gGpiInvalidCountryCodeError[];
extern char gGpiCountryCodeKey[];    /* \countrycode\ */
extern char gGpi_SexMaleValue[];    /* 0 */
extern char gGpiSexFemale[];    /* 1 */
extern char gGpiSexUnknownValue[];    /* 2 */
extern char gGpi_SexKey[];    /* \sex\ */
extern char gGpIcqUinKey[];    /* \icquin\ */
extern char gGpiVideoCard1StringKey[];    /* \videocard1string\ */
extern char gGpiVideoCard2StringKey[];    /* \videocard2string\ */
extern char gGpiOsStringKey[];    /* \osstring\ */
extern char gGpiAimKey[];    /* \aim\ */
extern char gGpiPicKey[];    /* \pic\ */
extern char gGpiOccKey[];    /* \occ\ */
extern char gGpiIndKey[];    /* \ind\ */
extern char gGpiIncKey[];    /* \inc\ */
extern char gGpiMarKey[];    /* \mar\ */
extern char gGpiChcKey[];    /* \chc\ */
extern char gGpiI1Key[];    /* \i1\ */

#define CHECK(call) { \
    result = (call); \
    if (result) { \
        return result; \
    } \
}
#define REFUSE_EMPTY_VALUE \
    if (!*value) { \
        Gpi_SetErrorString(connection, gGpiInvalidValueError); \
        return GP_INVALID_CALL; \
    }

/* Changes a field of the player's own profile. The change is sent at the next update. */
int Gpi_SetProfileTextField(GpConnection **connection, int field, char *value) {
    GpConnection *c = *connection;
    char text[256];
    int result;

    if (!value) {
        Gpi_SetErrorString(connection, gGpiInvalidValueError);
        return GP_INVALID_CALL;
    }
    switch (field) {
    case GP_FIELD_NICK:
        REFUSE_EMPTY_VALUE
        Gpi_CopyString(text, value, GP_NICK_SIZE);
        Gpi_CopyString(c->nick, text, GP_NICK_SIZE);
        CHECK(Gpi_AppendProfileUpdateField(connection, gGpiNickKey, text))
        break;
    case GP_FIELD_UNIQUE_NICK:
        REFUSE_EMPTY_VALUE
        Gpi_CopyString(text, value, GP_UNIQUE_NICK_SIZE);
        Gpi_CopyString(c->uniqueNick, text, GP_UNIQUE_NICK_SIZE);
        CHECK(Gpi_AppendProfileUpdateField(connection, gGpiProfileUniqueNickKey, text))
        break;
    case GP_FIELD_EMAIL:
        REFUSE_EMPTY_VALUE
        Gpi_CopyString(text, value, GP_EMAIL_SIZE);
        Gs_LowercaseString(text);
        Gpi_CopyString(c->email, text, GP_EMAIL_SIZE);
        CHECK(Gpi_AppendUserUpdateField(connection, gGpiEmailKey, text))
        break;
    case GP_FIELD_PASSWORD:
        REFUSE_EMPTY_VALUE
        Gpi_CopyString(text, value, GP_PASSWORD_SIZE);
        Gpi_CopyString(c->password, text, GP_PASSWORD_SIZE);
        CHECK(Gpi_AppendUserUpdateField(connection, gGpiPasswordKey, text))
        break;
    case GP_FIELD_FIRST_NAME:
        Gpi_CopyString(text, value, GP_FIRST_NAME_SIZE);
        CHECK(Gpi_AppendProfileUpdateField(connection, gGpFirstNameKey, text))
        break;
    case GP_FIELD_LAST_NAME:
        Gpi_CopyString(text, value, GP_LAST_NAME_SIZE);
        CHECK(Gpi_AppendProfileUpdateField(connection, gGpiLastNameKey, text))
        break;
    case GP_FIELD_HOMEPAGE:
        Gpi_CopyString(text, value, GP_HOMEPAGE_SIZE);
        CHECK(Gpi_AppendProfileUpdateField(connection, gGpiHomepageKey, text))
        break;
    case GP_FIELD_ZIP_CODE:
        Gpi_CopyString(text, value, GP_ZIP_CODE_SIZE);
        CHECK(Gpi_AppendProfileUpdateField(connection, gGpiZipCodeKey, text))
        break;
    case GP_FIELD_COUNTRY_CODE:
        if (Runtime_GetStringLength(value) != 2) {
            Gpi_SetErrorString(connection, gGpiInvalidCountryCodeError);
            return GP_INVALID_CALL;
        }
        Gpi_CopyString(text, value, GP_COUNTRY_CODE_SIZE);
        CHECK(Gpi_AppendProfileUpdateField(connection, gGpiCountryCodeKey, text))
        break;
    case GP_FIELD_SEX: {
        int letter = *value;

        letter = (letter < 0 || letter >= 0x80) ? letter : gUpperCaseTable[letter];
        if ((char)letter == 'M') {
            __memcpy(text, gGpi_SexMaleValue, 2);
        } else if ((char)letter == 'F') {
            __memcpy(text, gGpiSexFemale, 2);
        } else {
            __memcpy(text, gGpiSexUnknownValue, 2);
        }
        CHECK(Gpi_AppendProfileUpdateField(connection, gGpi_SexKey, text))
        break;
    }
    case GP_FIELD_ICQUIN:
        Gpi_CopyString(text, value, sizeof(text));
        CHECK(Gpi_AppendProfileUpdateField(connection, gGpIcqUinKey, text))
        break;
    case GP_FIELD_CPU_SPEED:
        CHECK(Gpi_SetProfileNumericField(connection, GP_FIELD_CPU_SPEED, atol(value)))
        break;
    case GP_FIELD_MEMORY:
        CHECK(Gpi_SetProfileNumericField(connection, GP_FIELD_MEMORY, atol(value)))
        break;
    /* The original puts the texts about the computer into \updatepro\, the numbers into
     * \updateui\. */
    case GP_FIELD_VIDEO_CARD_1_STRING:
        Gpi_CopyString(text, value, sizeof(text));
        CHECK(Gpi_AppendProfileUpdateField(connection, gGpiVideoCard1StringKey, text))
        break;
    case GP_FIELD_VIDEO_CARD_1_RAM:
        CHECK(Gpi_SetProfileNumericField(connection, GP_FIELD_VIDEO_CARD_1_RAM, atol(value)))
        break;
    case GP_FIELD_VIDEO_CARD_2_STRING:
        Gpi_CopyString(text, value, sizeof(text));
        CHECK(Gpi_AppendProfileUpdateField(connection, gGpiVideoCard2StringKey, text))
        break;
    case GP_FIELD_VIDEO_CARD_2_RAM:
        CHECK(Gpi_SetProfileNumericField(connection, GP_FIELD_VIDEO_CARD_2_RAM, atol(value)))
        break;
    case GP_FIELD_CONNECTION_SPEED:
        CHECK(Gpi_SetProfileNumericField(connection, GP_FIELD_CONNECTION_SPEED, atol(value)))
        break;
    case GP_FIELD_HAS_NETWORK:
        CHECK(Gpi_SetProfileNumericField(connection, GP_FIELD_HAS_NETWORK, atol(value)))
        break;
    case GP_FIELD_OS_STRING:
        Gpi_CopyString(text, value, sizeof(text));
        CHECK(Gpi_AppendProfileUpdateField(connection, gGpiOsStringKey, text))
        break;
    case GP_FIELD_AIM:
        Gpi_CopyString(text, value, GP_AIM_SIZE);
        CHECK(Gpi_AppendProfileUpdateField(connection, gGpiAimKey, text))
        break;
    case GP_FIELD_PIC:
        Gpi_CopyString(text, value, sizeof(text));
        CHECK(Gpi_AppendProfileUpdateField(connection, gGpiPicKey, text))
        break;
    case GP_FIELD_OCC:
        Gpi_CopyString(text, value, sizeof(text));
        CHECK(Gpi_AppendProfileUpdateField(connection, gGpiOccKey, text))
        break;
    case GP_FIELD_IND:
        Gpi_CopyString(text, value, sizeof(text));
        CHECK(Gpi_AppendProfileUpdateField(connection, gGpiIndKey, text))
        break;
    case GP_FIELD_INC:
        Gpi_CopyString(text, value, sizeof(text));
        CHECK(Gpi_AppendProfileUpdateField(connection, gGpiIncKey, text))
        break;
    case GP_FIELD_MAR:
        Gpi_CopyString(text, value, sizeof(text));
        CHECK(Gpi_AppendProfileUpdateField(connection, gGpiMarKey, text))
        break;
    case GP_FIELD_CHC:
        Gpi_CopyString(text, value, sizeof(text));
        CHECK(Gpi_AppendProfileUpdateField(connection, gGpiChcKey, text))
        break;
    case GP_FIELD_I1:
        Gpi_CopyString(text, value, sizeof(text));
        CHECK(Gpi_AppendProfileUpdateField(connection, gGpiI1Key, text))
        break;
    default:
        Gpi_SetErrorString(connection, gGpiInvalidInfoError);
        return GP_INVALID_CALL;
    }
    return GP_NO_ERROR;
}
