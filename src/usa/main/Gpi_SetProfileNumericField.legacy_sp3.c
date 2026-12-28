#include <runtime/stdio.h>

struct GpConnection;
extern int Gpi_AppendUserUpdateField(struct GpConnection **connection, char *key, char *value);
extern int Gpi_AppendProfileUpdateField(struct GpConnection **connection, char *key, char *value);
extern void Gpi_SetErrorString(void *context, char *message);
extern char gGpiProfileNumberFormat[];
extern char gGpiInvalidInfoError[];
extern char gGpiZipCodeKey[];
extern char gGpi_SexMaleValue[];
extern char gGpiSexFemale[];
extern char gGpiSexUnknownValue[];
extern char gGpi_SexKey[];
extern char gGpIcqUinKey[];
extern char gGpiPicKey[];
extern char gGpiOccKey[];
extern char gGpiIndKey[];
extern char gGpiIncKey[];
extern char gGpiMarKey[];
extern char gGpiChcKey[];
extern char gGpiI1Key[];
extern char gGpiInvalidZipCodeError[];
extern char gGpiInvalidSexError[];
extern char gGpiCpuBrandIdKey[];
extern char gGpiCpuSpeedKey[];
extern char gGpiMemoryKey[];
extern char gGpiVideoCard1RamKey[];
extern char gGpiVideoCard2RamKey[];
extern char gGpiConnectionIdKey[];
extern char gGpiConnectionSpeedKey[];
extern char gGpiHasNetworkKey[];
int Gpi_SetProfileNumericField(struct GpConnection **self, int key, int value) {
    char buf[16];
    int result;
    switch (key) {
    case 0x708:
        if (value < 0) {
            Gpi_SetErrorString(self, gGpiInvalidZipCodeError);
            return 2;
        }
        sprintf(buf, gGpiProfileNumberFormat, value);
        result = Gpi_AppendProfileUpdateField(self, gGpiZipCodeKey, buf);
        if (result) return result;
        break;
    case 0x70b:
        switch (value) {
        case 0x500:
            result = Gpi_AppendProfileUpdateField(self, gGpi_SexKey, gGpi_SexMaleValue);
            if (result) return result;
            break;
        case 0x501:
            result = Gpi_AppendProfileUpdateField(self, gGpi_SexKey, gGpiSexFemale);
            if (result) return result;
            break;
        case 0x502:
            result = Gpi_AppendProfileUpdateField(self, gGpi_SexKey, gGpiSexUnknownValue);
            if (result) return result;
            break;
        default:
            Gpi_SetErrorString(self, gGpiInvalidSexError);
            return 2;
        }
        break;
    case 0x706:
        sprintf(buf, gGpiProfileNumberFormat, value);
        result = Gpi_AppendProfileUpdateField(self, gGpIcqUinKey, buf);
        if (result) return result;
        break;

    case 0x70c:
        sprintf(buf, gGpiProfileNumberFormat, value);
        result = Gpi_AppendUserUpdateField(self, gGpiCpuBrandIdKey, buf);
        if (result) return result;
        break;

    case 0x70d:
        sprintf(buf, gGpiProfileNumberFormat, value);
        result = Gpi_AppendUserUpdateField(self, gGpiCpuSpeedKey, buf);
        if (result) return result;
        break;

    case 0x70e:
        sprintf(buf, gGpiProfileNumberFormat, value / 16);
        result = Gpi_AppendUserUpdateField(self, gGpiMemoryKey, buf);
        if (result) return result;
        break;

    case 0x710:
        sprintf(buf, gGpiProfileNumberFormat, value / 4);
        result = Gpi_AppendUserUpdateField(self, gGpiVideoCard1RamKey, buf);
        if (result) return result;
        break;

    case 0x712:
        sprintf(buf, gGpiProfileNumberFormat, value / 4);
        result = Gpi_AppendUserUpdateField(self, gGpiVideoCard2RamKey, buf);
        if (result) return result;
        break;

    case 0x713:
        sprintf(buf, gGpiProfileNumberFormat, value);
        result = Gpi_AppendUserUpdateField(self, gGpiConnectionIdKey, buf);
        if (result) return result;
        break;

    case 0x714:
        sprintf(buf, gGpiProfileNumberFormat, value);
        result = Gpi_AppendUserUpdateField(self, gGpiConnectionSpeedKey, buf);
        if (result) return result;
        break;

    case 0x715:
        if (value != 0) value = 1;
        sprintf(buf, gGpiProfileNumberFormat, value);
        result = Gpi_AppendUserUpdateField(self, gGpiHasNetworkKey, buf);
        if (result) return result;
        break;

    case 0x718:
        sprintf(buf, gGpiProfileNumberFormat, value);
        result = Gpi_AppendProfileUpdateField(self, gGpiPicKey, buf);
        if (result) return result;
        break;

    case 0x719:
        sprintf(buf, gGpiProfileNumberFormat, value);
        result = Gpi_AppendProfileUpdateField(self, gGpiOccKey, buf);
        if (result) return result;
        break;

    case 0x71a:
        sprintf(buf, gGpiProfileNumberFormat, value);
        result = Gpi_AppendProfileUpdateField(self, gGpiIndKey, buf);
        if (result) return result;
        break;

    case 0x71b:
        sprintf(buf, gGpiProfileNumberFormat, value);
        result = Gpi_AppendProfileUpdateField(self, gGpiIncKey, buf);
        if (result) return result;
        break;

    case 0x71c:
        sprintf(buf, gGpiProfileNumberFormat, value);
        result = Gpi_AppendProfileUpdateField(self, gGpiMarKey, buf);
        if (result) return result;
        break;

    case 0x71d:
        sprintf(buf, gGpiProfileNumberFormat, value);
        result = Gpi_AppendProfileUpdateField(self, gGpiChcKey, buf);
        if (result) return result;
        break;

    case 0x71e:
        sprintf(buf, gGpiProfileNumberFormat, value);
        result = Gpi_AppendProfileUpdateField(self, gGpiI1Key, buf);
        if (result) return result;
        break;
    default:
        Gpi_SetErrorString(self, gGpiInvalidInfoError);
        return 2;
    }
    return 0;
}

