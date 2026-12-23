typedef struct { unsigned int pad0:13; unsigned int lo:1; unsigned int pad1:8; unsigned int hi:8; unsigned int pad2:2; char pad[16]; } Row;
typedef struct { char pad[0x30]; Row rows[5]; char tail[0x7d4]; } Player;
extern char data_ov002_022cd314[];
extern char data_ov002_022cf08c[];
extern char data_ov002_022d0170[];
extern unsigned int data_ov002_022cd408[];
extern unsigned int data_ov002_022cd41c[];

int func_ov002_0225a78c(void) {
    unsigned int rowVal;
    unsigned int computed;
    unsigned int tableVal;
    int index;
    Row *row;
    row = &((Row *)(data_ov002_022cf08c + (*(int *)data_ov002_022cd314 & 1) * 0x868 + 0x30))[*(int *)(data_ov002_022cd314 + 0x1c)];
    computed = row->hi * 2 + row->lo;
    if (*(unsigned int *)(data_ov002_022cd314 + 0xec) != computed ||
        *(unsigned int *)(data_ov002_022cd314 + 0xf0) != ((unsigned int)*(unsigned short *)(data_ov002_022d0170 + *(unsigned int *)(data_ov002_022cd314 + 0xec) * 4) << 17) >> 30)
        return 1;
    if (*(int *)(data_ov002_022cd314 + 8) == 0) {
        index = *(int *)(data_ov002_022cd314 + 0x20);
        row = &((Row *)(data_ov002_022cf08c + (*(int *)(data_ov002_022cd314 + 4) & 1) * 0x868 + 0x30))[index];
        if (data_ov002_022cd408[index] != row->hi * 2 + row->lo ||
            data_ov002_022cd41c[index] != ((unsigned int)*(unsigned short *)(data_ov002_022d0170 + data_ov002_022cd408[index] * 4) << 17) >> 30)
            return 1;
    }
    return 0;
}





