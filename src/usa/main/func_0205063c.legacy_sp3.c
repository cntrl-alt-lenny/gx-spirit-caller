typedef struct { unsigned char zero; unsigned char type; unsigned short port; int address; } Header;
/* The Fill32 assembly entry takes value, destination and size in r0-r2. */
extern void Fill32(int value, void *dest, int size);
extern void *func_0204987c(void);
extern void func_02066208(void *object, unsigned char *text, int length, Header *header);
extern void func_02064fd8(unsigned char *p, int len, int arg);
extern int func_020a734c(unsigned char *p0, unsigned char *p1, int count);
extern unsigned char data_021014b8[];
int func_0205063c(int unused, int address, int port, unsigned char *text, int length) {
    Header header;
    unsigned char first;
    if (length == 0 || text == 0) return 0;
    Fill32(0, &header, 8);
    header.type = 2;
    header.port = ((port >> 8) & 0xff) | ((port << 8) & 0xff00);
    header.address = address;
    first = text[0];
    if ((first == 0xfe && text[1] == 0xfd) || first == 0x5c) {
        if (*(void **)((char *)func_0204987c() + 0x10)) {
            func_02066208(*(void **)((char *)func_0204987c() + 0x10), text, length, &header);
        }
    } else if (func_020a734c(text, data_021014b8, 6) == 0) {
        func_02064fd8(text, length, (int)&header);
    } else {
        int result;
        if (first != 0xfe) {
            result = 0;
        } else {
            return 0;
        }
        return result;
    }
    return 1;
}
