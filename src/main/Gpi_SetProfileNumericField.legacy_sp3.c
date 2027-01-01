#include "game/profile_text.h"
#include "game/buddy_service.h"
#include <runtime/stdio.h>

/* Sets one of the profile fields that are numbers (GP_FIELD_), to be sent with the next update.
 * Returns 0, 2 for a wrong field or value, or the error of the update. */
int Gpi_SetProfileNumericField(struct GpConnection **self, int key, int value) {
    char buf[16];
    int result;
    switch (key) {
    case GP_FIELD_ZIP_CODE:
        if (value < 0) {
            Gpi_SetErrorString(self, gGpiInvalidZipCodeError);
            return 2;
        }
        sprintf(buf, gGpiProfileNumberFormat, value);
        result = Gpi_AppendProfileUpdateField(self, gGpiZipCodeKey, buf);
        if (result) {
            return result;
        }
        break;
    case GP_FIELD_SEX:
        switch (value) {
        case GP_SEX_MALE:
            result = Gpi_AppendProfileUpdateField(self, gGpi_SexKey, gGpi_SexMaleValue);
            if (result) {
                return result;
            }
            break;
        case GP_SEX_FEMALE:
            result = Gpi_AppendProfileUpdateField(self, gGpi_SexKey, gGpiSexFemale);
            if (result) {
                return result;
            }
            break;
        case GP_SEX_UNKNOWN:
            result = Gpi_AppendProfileUpdateField(self, gGpi_SexKey, gGpiSexUnknownValue);
            if (result) {
                return result;
            }
            break;
        default:
            Gpi_SetErrorString(self, gGpiInvalidSexError);
            return 2;
        }
        break;
    case GP_FIELD_ICQUIN:
        sprintf(buf, gGpiProfileNumberFormat, value);
        result = Gpi_AppendProfileUpdateField(self, gGpIcqUinKey, buf);
        if (result) {
            return result;
        }
        break;

    case GP_FIELD_CPU_BRAND_ID:
        sprintf(buf, gGpiProfileNumberFormat, value);
        result = Gpi_AppendUserUpdateField(self, gGpiCpuBrandIdKey, buf);
        if (result) {
            return result;
        }
        break;

    case GP_FIELD_CPU_SPEED:
        sprintf(buf, gGpiProfileNumberFormat, value);
        result = Gpi_AppendUserUpdateField(self, gGpiCpuSpeedKey, buf);
        if (result) {
            return result;
        }
        break;

    case GP_FIELD_MEMORY: /* sent in units of 16 */
        sprintf(buf, gGpiProfileNumberFormat, value / 16);
        result = Gpi_AppendUserUpdateField(self, gGpiMemoryKey, buf);
        if (result) {
            return result;
        }
        break;

    case GP_FIELD_VIDEO_CARD_1_RAM: /* sent in units of 4 */
        sprintf(buf, gGpiProfileNumberFormat, value / 4);
        result = Gpi_AppendUserUpdateField(self, gGpiVideoCard1RamKey, buf);
        if (result) {
            return result;
        }
        break;

    case GP_FIELD_VIDEO_CARD_2_RAM:
        sprintf(buf, gGpiProfileNumberFormat, value / 4);
        result = Gpi_AppendUserUpdateField(self, gGpiVideoCard2RamKey, buf);
        if (result) {
            return result;
        }
        break;

    case GP_FIELD_CONNECTION_ID:
        sprintf(buf, gGpiProfileNumberFormat, value);
        result = Gpi_AppendUserUpdateField(self, gGpiConnectionIdKey, buf);
        if (result) {
            return result;
        }
        break;

    case GP_FIELD_CONNECTION_SPEED:
        sprintf(buf, gGpiProfileNumberFormat, value);
        result = Gpi_AppendUserUpdateField(self, gGpiConnectionSpeedKey, buf);
        if (result) {
            return result;
        }
        break;

    case GP_FIELD_HAS_NETWORK:
        if (value != 0) {
            value = 1;
        }
        sprintf(buf, gGpiProfileNumberFormat, value);
        result = Gpi_AppendUserUpdateField(self, gGpiHasNetworkKey, buf);
        if (result) {
            return result;
        }
        break;

    case GP_FIELD_PIC:
        sprintf(buf, gGpiProfileNumberFormat, value);
        result = Gpi_AppendProfileUpdateField(self, gGpiPicKey, buf);
        if (result) {
            return result;
        }
        break;

    case GP_FIELD_OCC:
        sprintf(buf, gGpiProfileNumberFormat, value);
        result = Gpi_AppendProfileUpdateField(self, gGpiOccKey, buf);
        if (result) {
            return result;
        }
        break;

    case GP_FIELD_IND:
        sprintf(buf, gGpiProfileNumberFormat, value);
        result = Gpi_AppendProfileUpdateField(self, gGpiIndKey, buf);
        if (result) {
            return result;
        }
        break;

    case GP_FIELD_INC:
        sprintf(buf, gGpiProfileNumberFormat, value);
        result = Gpi_AppendProfileUpdateField(self, gGpiIncKey, buf);
        if (result) {
            return result;
        }
        break;

    case GP_FIELD_MAR:
        sprintf(buf, gGpiProfileNumberFormat, value);
        result = Gpi_AppendProfileUpdateField(self, gGpiMarKey, buf);
        if (result) {
            return result;
        }
        break;

    case GP_FIELD_CHC:
        sprintf(buf, gGpiProfileNumberFormat, value);
        result = Gpi_AppendProfileUpdateField(self, gGpiChcKey, buf);
        if (result) {
            return result;
        }
        break;

    case GP_FIELD_I1:
        sprintf(buf, gGpiProfileNumberFormat, value);
        result = Gpi_AppendProfileUpdateField(self, gGpiI1Key, buf);
        if (result) {
            return result;
        }
        break;
    default:
        Gpi_SetErrorString(self, gGpiInvalidInfoError);
        return 2;
    }
    return 0;
}

