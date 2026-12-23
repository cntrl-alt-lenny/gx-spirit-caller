/* func_0202c0c0: the game text with the given number. While the text files are
 * in memory it is found through their offset table; otherwise its two offsets
 * and then the text itself are read from the card into data_0219a948. */

/* An open file: func_02098388 clears it, and lo, hi and cur are its first,
 * last and current position on the card. */
typedef struct { int state[8]; char pad20[4]; int lo, hi, cur; char pad30[0x18]; } File;
typedef struct { char pad[0x18]; int *offsets; char *text; } Texts;

extern Texts *data_0219a93c;
extern int data_0219a948[];
extern char data_020c6af4[]; /* "bin/GAME_Indx_#.bin" */
extern char data_020c6b08[]; /* "bin/GAME_Text_#.bin" */
extern void func_02098388(File *file);
extern int func_0202b12c(void *file, const char *name);
extern int func_02097ea4(File *file, int val, int mode);
extern void func_02092904(void *p, int n);
extern int func_02038ad4(File *file, void *buf, int len);
extern int func_02097ff0(File *file);

char *func_0202c0c0(int id) {
    File file;
    unsigned int offset, size;

    if (data_0219a93c->text == 0) {
        offset = id * 4;
        func_02098388(&file);
        func_0202b12c(&file, data_020c6af4);
        func_02097ea4(&file, offset, 0);
        func_02092904(data_0219a948, 0x400);
        func_02038ad4(&file, data_0219a948, 8);
        func_02097ff0(&file);

        offset = data_0219a948[0];
        size = data_0219a948[1] - offset;
        func_02098388(&file);
        func_0202b12c(&file, data_020c6b08);
        func_02097ea4(&file, offset, 0);
        func_02092904(data_0219a948, 0x400);
        func_02038ad4(&file, data_0219a948, size);
        func_02097ff0(&file);
        return (char *)data_0219a948;
    }
    return data_0219a93c->text + data_0219a93c->offsets[id];
}
