#include <runtime/stdio.h>

extern int func_0205ae4c(void *a, char *b, char *c);
extern int Gpi_AppendProfileUpdateField(void *a, char *b, char *c);
extern void Gpi_SetErrorString(void *context, char *message);
extern char data_021007c4[];
extern char data_021007c8[];
extern char data_02100844[];
extern char data_02100878[];
extern char data_0210087c[];
extern char data_02100880[];
extern char data_02100884[];
extern char data_0210088c[];
extern char data_021008d4[];
extern char data_021008dc[];
extern char data_021008e4[];
extern char data_021008ec[];
extern char data_021008f4[];
extern char data_021008fc[];
extern char data_02100904[];
extern char data_0210090c[];
extern char data_02100920[];
extern char data_02100930[];
extern char data_02100940[];
extern char data_0210094c[];
extern char data_02100958[];
extern char data_02100968[];
extern char data_02100978[];
extern char data_02100988[];
extern char data_0210099c[];
int Gpi_SetProfileNumericField(int *self, int key, int value) {
    char buf[16];
    int result;
    switch (key) {
    case 0x708:
        if (value < 0) {
            Gpi_SetErrorString(self, data_0210090c);
            return 2;
        }
        sprintf(buf, data_021007c4, value);
        result = Gpi_AppendProfileUpdateField(self, data_02100844, buf);
        if (result) return result;
        break;
    case 0x70b:
        switch (value) {
        case 0x500:
            result = Gpi_AppendProfileUpdateField(self, data_02100884, data_02100878);
            if (result) return result;
            break;
        case 0x501:
            result = Gpi_AppendProfileUpdateField(self, data_02100884, data_0210087c);
            if (result) return result;
            break;
        case 0x502:
            result = Gpi_AppendProfileUpdateField(self, data_02100884, data_02100880);
            if (result) return result;
            break;
        default:
            Gpi_SetErrorString(self, data_02100920);
            return 2;
        }
        break;
    case 0x706:
        sprintf(buf, data_021007c4, value);
        result = Gpi_AppendProfileUpdateField(self, data_0210088c, buf);
        if (result) return result;
        break;

    case 0x70c:
        sprintf(buf, data_021007c4, value);
        result = func_0205ae4c(self, data_02100930, buf);
        if (result) return result;
        break;

    case 0x70d:
        sprintf(buf, data_021007c4, value);
        result = func_0205ae4c(self, data_02100940, buf);
        if (result) return result;
        break;

    case 0x70e:
        sprintf(buf, data_021007c4, value / 16);
        result = func_0205ae4c(self, data_0210094c, buf);
        if (result) return result;
        break;

    case 0x710:
        sprintf(buf, data_021007c4, value / 4);
        result = func_0205ae4c(self, data_02100958, buf);
        if (result) return result;
        break;

    case 0x712:
        sprintf(buf, data_021007c4, value / 4);
        result = func_0205ae4c(self, data_02100968, buf);
        if (result) return result;
        break;

    case 0x713:
        sprintf(buf, data_021007c4, value);
        result = func_0205ae4c(self, data_02100978, buf);
        if (result) return result;
        break;

    case 0x714:
        sprintf(buf, data_021007c4, value);
        result = func_0205ae4c(self, data_02100988, buf);
        if (result) return result;
        break;

    case 0x715:
        if (value != 0) value = 1;
        sprintf(buf, data_021007c4, value);
        result = func_0205ae4c(self, data_0210099c, buf);
        if (result) return result;
        break;

    case 0x718:
        sprintf(buf, data_021007c4, value);
        result = Gpi_AppendProfileUpdateField(self, data_021008d4, buf);
        if (result) return result;
        break;

    case 0x719:
        sprintf(buf, data_021007c4, value);
        result = Gpi_AppendProfileUpdateField(self, data_021008dc, buf);
        if (result) return result;
        break;

    case 0x71a:
        sprintf(buf, data_021007c4, value);
        result = Gpi_AppendProfileUpdateField(self, data_021008e4, buf);
        if (result) return result;
        break;

    case 0x71b:
        sprintf(buf, data_021007c4, value);
        result = Gpi_AppendProfileUpdateField(self, data_021008ec, buf);
        if (result) return result;
        break;

    case 0x71c:
        sprintf(buf, data_021007c4, value);
        result = Gpi_AppendProfileUpdateField(self, data_021008f4, buf);
        if (result) return result;
        break;

    case 0x71d:
        sprintf(buf, data_021007c4, value);
        result = Gpi_AppendProfileUpdateField(self, data_021008fc, buf);
        if (result) return result;
        break;

    case 0x71e:
        sprintf(buf, data_021007c4, value);
        result = Gpi_AppendProfileUpdateField(self, data_02100904, buf);
        if (result) return result;
        break;
    default:
        Gpi_SetErrorString(self, data_021007c8);
        return 2;
    }
    return 0;
}

