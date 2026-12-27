#include <runtime/stdio.h>

extern int func_0205add8(void *a, char *b, char *c);
extern int Gpi_AppendProfileUpdateField(void *a, char *b, char *c);
extern void Gpi_SetErrorString(void *context, char *message);
extern char data_021006e4[];
extern char data_021006e8[];
extern char data_02100764[];
extern char data_02100798[];
extern char data_0210079c[];
extern char data_021007a0[];
extern char data_021007a4[];
extern char data_021007ac[];
extern char data_021007f4[];
extern char data_021007fc[];
extern char data_02100804[];
extern char data_0210080c[];
extern char data_02100814[];
extern char data_0210081c[];
extern char data_02100824[];
extern char data_0210082c[];
extern char data_02100840[];
extern char data_02100850[];
extern char data_02100860[];
extern char data_0210086c[];
extern char data_02100878[];
extern char data_02100888[];
extern char data_02100898[];
extern char data_021008a8[];
extern char data_021008bc[];
int Gpi_SetProfileNumericField(int *self, int key, int value) {
    char buf[16];
    int result;
    switch (key) {
    case 0x708:
        if (value < 0) {
            Gpi_SetErrorString(self, data_0210082c);
            return 2;
        }
        sprintf(buf, data_021006e4, value);
        result = Gpi_AppendProfileUpdateField(self, data_02100764, buf);
        if (result) return result;
        break;
    case 0x70b:
        switch (value) {
        case 0x500:
            result = Gpi_AppendProfileUpdateField(self, data_021007a4, data_02100798);
            if (result) return result;
            break;
        case 0x501:
            result = Gpi_AppendProfileUpdateField(self, data_021007a4, data_0210079c);
            if (result) return result;
            break;
        case 0x502:
            result = Gpi_AppendProfileUpdateField(self, data_021007a4, data_021007a0);
            if (result) return result;
            break;
        default:
            Gpi_SetErrorString(self, data_02100840);
            return 2;
        }
        break;
    case 0x706:
        sprintf(buf, data_021006e4, value);
        result = Gpi_AppendProfileUpdateField(self, data_021007ac, buf);
        if (result) return result;
        break;

    case 0x70c:
        sprintf(buf, data_021006e4, value);
        result = func_0205add8(self, data_02100850, buf);
        if (result) return result;
        break;

    case 0x70d:
        sprintf(buf, data_021006e4, value);
        result = func_0205add8(self, data_02100860, buf);
        if (result) return result;
        break;

    case 0x70e:
        sprintf(buf, data_021006e4, value / 16);
        result = func_0205add8(self, data_0210086c, buf);
        if (result) return result;
        break;

    case 0x710:
        sprintf(buf, data_021006e4, value / 4);
        result = func_0205add8(self, data_02100878, buf);
        if (result) return result;
        break;

    case 0x712:
        sprintf(buf, data_021006e4, value / 4);
        result = func_0205add8(self, data_02100888, buf);
        if (result) return result;
        break;

    case 0x713:
        sprintf(buf, data_021006e4, value);
        result = func_0205add8(self, data_02100898, buf);
        if (result) return result;
        break;

    case 0x714:
        sprintf(buf, data_021006e4, value);
        result = func_0205add8(self, data_021008a8, buf);
        if (result) return result;
        break;

    case 0x715:
        if (value != 0) value = 1;
        sprintf(buf, data_021006e4, value);
        result = func_0205add8(self, data_021008bc, buf);
        if (result) return result;
        break;

    case 0x718:
        sprintf(buf, data_021006e4, value);
        result = Gpi_AppendProfileUpdateField(self, data_021007f4, buf);
        if (result) return result;
        break;

    case 0x719:
        sprintf(buf, data_021006e4, value);
        result = Gpi_AppendProfileUpdateField(self, data_021007fc, buf);
        if (result) return result;
        break;

    case 0x71a:
        sprintf(buf, data_021006e4, value);
        result = Gpi_AppendProfileUpdateField(self, data_02100804, buf);
        if (result) return result;
        break;

    case 0x71b:
        sprintf(buf, data_021006e4, value);
        result = Gpi_AppendProfileUpdateField(self, data_0210080c, buf);
        if (result) return result;
        break;

    case 0x71c:
        sprintf(buf, data_021006e4, value);
        result = Gpi_AppendProfileUpdateField(self, data_02100814, buf);
        if (result) return result;
        break;

    case 0x71d:
        sprintf(buf, data_021006e4, value);
        result = Gpi_AppendProfileUpdateField(self, data_0210081c, buf);
        if (result) return result;
        break;

    case 0x71e:
        sprintf(buf, data_021006e4, value);
        result = Gpi_AppendProfileUpdateField(self, data_02100824, buf);
        if (result) return result;
        break;
    default:
        Gpi_SetErrorString(self, data_021006e8);
        return 2;
    }
    return 0;
}
