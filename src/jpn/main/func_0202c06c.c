/* func_0202c06c: the game text with the given number. While the text files are
 * in memory it is found through their offset table; otherwise its two offsets
 * and then the text itself are read from the card into data_0219a868. */

/* An open file: func_02098294 clears it, and lo, hi and cur are its first,
 * last and current position on the card. */
typedef struct { int state[8]; char pad20[4]; int lo, hi, cur; char pad30[0x18]; } File;
typedef struct { char pad[0x18]; int *offsets; char *text; } Texts;

extern Texts *data_0219a85c;
extern int data_0219a868[];
extern char data_020c6a14[]; /* "bin/GAME_Indx_#.bin" */
extern char data_020c6a28[]; /* "bin/GAME_Text_#.bin" */
extern void func_02098294(File *file);
extern int func_0202b0d8(void *file, const char *name);
extern int func_02097db0(File *file, int val, int mode);
extern void func_0209281c(void *p, int n);
extern int func_02038a84(File *file, void *buf, int len);
extern int func_02097efc(File *file);

char *func_0202c06c(int id) {
    File file;
    unsigned int offset, size;

    if (data_0219a85c->text == 0) {
        offset = id * 4;
        func_02098294(&file);
        func_0202b0d8(&file, data_020c6a14);
        func_02097db0(&file, offset, 0);
        func_0209281c(data_0219a868, 0x400);
        func_02038a84(&file, data_0219a868, 8);
        func_02097efc(&file);

        offset = data_0219a868[0];
        size = data_0219a868[1] - offset;
        func_02098294(&file);
        func_0202b0d8(&file, data_020c6a28);
        func_02097db0(&file, offset, 0);
        func_0209281c(data_0219a868, 0x400);
        func_02038a84(&file, data_0219a868, size);
        func_02097efc(&file);
        return (char *)data_0219a868;
    }
    return data_0219a85c->text + data_0219a85c->offsets[id];
}
