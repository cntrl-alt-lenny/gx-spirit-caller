typedef struct {
    unsigned short f0;
    unsigned char f2;
    unsigned char f3;
} Arg2Struct0206c110;

extern void *SOCLi_InitCommandPipe(void *buffer, void *pipe, Arg2Struct0206c110 *settings);
extern int SOCLi_InitSocketBuffer(int buffer, int *descriptor, int size);
extern char *data_0219ec08;

char *SOCLi_InitSocket(char *obj, char *desc) {
    char *cursor = obj + 0x80;
    char *block;

    obj[0x73] = *(signed char *)desc;
    obj[0x72] = *(signed char *)(desc + 1);
    if (*(unsigned short *)(desc + 2)) {
        *(char **)(obj + 0x64) = cursor;
        *(unsigned short *)(cursor + 0xfc) = *(unsigned short *)(desc + 4);
        block = cursor;
        cursor = SOCLi_InitCommandPipe(cursor + 0x114, cursor, (Arg2Struct0206c110 *)(desc + 0x10));
        cursor = (char *)SOCLi_InitSocketBuffer((int)cursor, (int *)(obj + 0x3c),
            *(unsigned short *)(desc + 2));
        cursor = (char *)SOCLi_InitSocketBuffer((int)cursor, (int *)(obj + 0x50),
            *(unsigned short *)(desc + 8));
        *(unsigned short *)(block + 0x10a) = *(unsigned short *)(desc + 0xe);
        *(int *)(block + 0x110) = 0;
        *(int *)(block + 0x10c) = *(int *)(block + 0x110);
    }
    if (*(unsigned short *)(desc + 6) == 0) {
        *(int *)(obj + 0x68) = *(int *)(data_0219ec08 + 0x68);
    } else {
        *(char **)(obj + 0x68) = cursor;
        *(char **)(cursor + 0x10c) = obj;
        block = cursor;
        cursor = SOCLi_InitCommandPipe(cursor + 0x110, cursor, (Arg2Struct0206c110 *)(desc + 0x14));
        cursor = (char *)SOCLi_InitSocketBuffer((int)cursor, (int *)(obj + 0x48),
            *(unsigned short *)(desc + 6));
        cursor = (char *)SOCLi_InitSocketBuffer((int)cursor, (int *)(obj + 0x58),
            *(unsigned short *)(desc + 0xa));
        cursor = (char *)SOCLi_InitSocketBuffer((int)cursor, (int *)(block + 0xf8),
            *(unsigned short *)(desc + 0xc));
        *(int *)(block + 0x108) = 0;
        *(int *)(block + 0x104) = *(int *)(block + 0x108);
    }
    return cursor;
}
