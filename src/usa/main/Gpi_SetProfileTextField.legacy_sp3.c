#include <runtime/stdio.h>

extern void *__memcpy(void *dst, const void *src, unsigned long n);
extern char *func_02055224(char *str);
extern int Gpi_SetProfileNumericField(int *self, int key, int value);
extern int func_0205add8(void *a, char *b, char *c);
extern int Gpi_AppendProfileUpdateField(void *a, char *b, char *c);
extern void Gpi_SetErrorString(void *context, char *message);
extern void Gpi_CopyString(char *dst, char *src, int capacity);
extern int func_020aace8(const char *s);
extern unsigned char data_020c35e0[];
extern char data_021006e8[];
extern char data_02100704[];
extern char data_02100714[];
extern char data_0210071c[];
extern char data_0210072c[];
extern char data_02100734[];
extern char data_02100740[];
extern char data_0210074c[];
extern char data_02100758[];
extern char data_02100764[];
extern char data_02100770[];
extern char data_02100788[];
extern char data_02100798[];
extern char data_0210079c[];
extern char data_021007a0[];
extern char data_021007a4[];
extern char data_021007ac[];
extern char data_021007b8[];
extern char data_021007cc[];
extern char data_021007e0[];
extern char data_021007ec[];
extern char data_021007f4[];
extern char data_021007fc[];
extern char data_02100804[];
extern char data_0210080c[];
extern char data_02100814[];
extern char data_0210081c[];
extern char data_02100824[];
int Gpi_SetProfileTextField(int *self, int key, char *value) {
    int base = *self;
    char buf[256];
    int result;
    if (!value) {
        Gpi_SetErrorString(self, data_02100704);
        return 2;
    }
    switch (key) {
    case 0x700:
        if (!*value) { Gpi_SetErrorString(self, data_02100704); return 2; }
        Gpi_CopyString(buf, value, 31);
        Gpi_CopyString((char *)(base + 0x110), buf, 31);
        result = Gpi_AppendProfileUpdateField(self, data_02100714, buf);
        if (result) return result;
        break;
    case 0x701:
        if (!*value) { Gpi_SetErrorString(self, data_02100704); return 2; }
        Gpi_CopyString(buf, value, 21);
        Gpi_CopyString((char *)(base + 0x12f), buf, 21);
        result = Gpi_AppendProfileUpdateField(self, data_0210071c, buf);
        if (result) return result;
        break;
    case 0x702:
        if (!*value) { Gpi_SetErrorString(self, data_02100704); return 2; }
        Gpi_CopyString(buf, value, 51);
        func_02055224(buf);
        Gpi_CopyString((char *)(base + 0x144), buf, 51);
        result = func_0205add8(self, data_0210072c, buf);
        if (result) return result;
        break;
    case 0x703:
        if (!*value) { Gpi_SetErrorString(self, data_02100704); return 2; }
        Gpi_CopyString(buf, value, 31);
        Gpi_CopyString((char *)(base + 0x177), buf, 31);
        result = func_0205add8(self, data_02100734, buf);
        if (result) return result;
        break;
    case 0x704:
        Gpi_CopyString(buf, value, 31);
        result = Gpi_AppendProfileUpdateField(self, data_02100740, buf);
        if (result) return result;
        break;
    case 0x705:
        Gpi_CopyString(buf, value, 31);
        result = Gpi_AppendProfileUpdateField(self, data_0210074c, buf);
        if (result) return result;
        break;
    case 0x707:
        Gpi_CopyString(buf, value, 76);
        result = Gpi_AppendProfileUpdateField(self, data_02100758, buf);
        if (result) return result;
        break;
    case 0x708:
        Gpi_CopyString(buf, value, 11);
        result = Gpi_AppendProfileUpdateField(self, data_02100764, buf);
        if (result) return result;
        break;
    case 0x709:
        if (func_020aace8(value) != 2) { Gpi_SetErrorString(self, data_02100770); return 2; }
        Gpi_CopyString(buf, value, 3);
        result = Gpi_AppendProfileUpdateField(self, data_02100788, buf);
        if (result) return result;
        break;
    case 0x70b:
        {
            int c = *value;
            c = (c < 0 || c >= 0x80) ? c : data_020c35e0[c];
            if ((char)c == 'M') { __memcpy(buf, data_02100798, 2); }
            else if ((char)c == 'F') { __memcpy(buf, data_0210079c, 2); }
            else { __memcpy(buf, data_021007a0, 2); }
        }
        result = Gpi_AppendProfileUpdateField(self, data_021007a4, buf);
        if (result) return result;
        break;
    case 0x706:
        Gpi_CopyString(buf, value, 256);
        result = Gpi_AppendProfileUpdateField(self, data_021007ac, buf);
        if (result) return result;
        break;
    case 0x70d:
        result = Gpi_SetProfileNumericField(self, 0x70d, atol(value));
        if (result) return result;
        break;
    case 0x70e:
        result = Gpi_SetProfileNumericField(self, 0x70e, atol(value));
        if (result) return result;
        break;
    case 0x70f:
        Gpi_CopyString(buf, value, 256);
        result = Gpi_AppendProfileUpdateField(self, data_021007b8, buf);
        if (result) return result;
        break;
    case 0x710:
        result = Gpi_SetProfileNumericField(self, 0x710, atol(value));
        if (result) return result;
        break;
    case 0x711:
        Gpi_CopyString(buf, value, 256);
        result = Gpi_AppendProfileUpdateField(self, data_021007cc, buf);
        if (result) return result;
        break;
    case 0x712:
        result = Gpi_SetProfileNumericField(self, 0x712, atol(value));
        if (result) return result;
        break;
    case 0x714:
        result = Gpi_SetProfileNumericField(self, 0x714, atol(value));
        if (result) return result;
        break;
    case 0x715:
        result = Gpi_SetProfileNumericField(self, 0x715, atol(value));
        if (result) return result;
        break;
    case 0x716:
        Gpi_CopyString(buf, value, 256);
        result = Gpi_AppendProfileUpdateField(self, data_021007e0, buf);
        if (result) return result;
        break;
    case 0x717:
        Gpi_CopyString(buf, value, 51);
        result = Gpi_AppendProfileUpdateField(self, data_021007ec, buf);
        if (result) return result;
        break;
    case 0x718:
        Gpi_CopyString(buf, value, 256);
        result = Gpi_AppendProfileUpdateField(self, data_021007f4, buf);
        if (result) return result;
        break;
    case 0x719:
        Gpi_CopyString(buf, value, 256);
        result = Gpi_AppendProfileUpdateField(self, data_021007fc, buf);
        if (result) return result;
        break;
    case 0x71a:
        Gpi_CopyString(buf, value, 256);
        result = Gpi_AppendProfileUpdateField(self, data_02100804, buf);
        if (result) return result;
        break;
    case 0x71b:
        Gpi_CopyString(buf, value, 256);
        result = Gpi_AppendProfileUpdateField(self, data_0210080c, buf);
        if (result) return result;
        break;
    case 0x71c:
        Gpi_CopyString(buf, value, 256);
        result = Gpi_AppendProfileUpdateField(self, data_02100814, buf);
        if (result) return result;
        break;
    case 0x71d:
        Gpi_CopyString(buf, value, 256);
        result = Gpi_AppendProfileUpdateField(self, data_0210081c, buf);
        if (result) return result;
        break;
    case 0x71e:
        Gpi_CopyString(buf, value, 256);
        result = Gpi_AppendProfileUpdateField(self, data_02100824, buf);
        if (result) return result;
        break;
    default:
        Gpi_SetErrorString(self, data_021006e8);
        return 2;
    }
    return 0;
}
