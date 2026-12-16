typedef struct { unsigned char zero; unsigned char type; unsigned short port; int address; } Header;
/* The Fill32 assembly entry takes value, destination and size in r0-r2. */
extern void Fill32(int value, void *dest, int size);
extern void *func_020498f0(void);
extern void func_0206627c(void *object, unsigned char *text, int length, Header *header);
extern void func_0206504c(unsigned char *p, int len, int arg);
extern int func_020a7440(unsigned char *p0, unsigned char *p1, int count);
extern unsigned char data_02101598[];
int func_020506b0(int unused, int address, int port, unsigned char *text, int length) {
    Header header;
    unsigned char first;
    if (length == 0 || text == 0) return 0;
    Fill32(0, &header, 8);
    header.type = 2;
    header.port = ((port >> 8) & 0xff) | ((port << 8) & 0xff00);
    header.address = address;
    first = text[0];
    if ((first == 0xfe && text[1] == 0xfd) || first == 0x5c) {
        if (*(void **)((char *)func_020498f0() + 0x10)) {
            func_0206627c(*(void **)((char *)func_020498f0() + 0x10), text, length, &header);
        }
    } else if (func_020a7440(text, data_02101598, 6) == 0) {
        func_0206504c(text, length, (int)&header);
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
