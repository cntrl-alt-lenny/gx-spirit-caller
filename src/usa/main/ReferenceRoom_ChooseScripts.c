/* On arrival check for newly visible items. On departure report completed sets. */
struct Bit10 {
    unsigned int pad : 10;
    unsigned int b : 1;
};
extern char *GetSystemWork(void);
extern int ReferenceRoom_IsOpen(void);
extern int Tutorial_UpdateShown(void);
extern int Puzzle_UpdateShown(void);
extern int Tutorial_TakeCompleted(int part);
extern int Puzzle_TakeCompleted(int difficulty);

unsigned int ReferenceRoom_ChooseScripts(int mode) {
    char *system = GetSystemWork();
    unsigned int flags = 0;
    int i;

    switch (mode) {
    case 0:
        if (ReferenceRoom_IsOpen() == 0) {
            flags |= 0x400;
        } else {
            if (((struct Bit10 *)(system + 0x8e8))->b == 0) {
                *(unsigned int *)(system + 0x8e8) |= 0x400;
                flags |= 0x800;
            } else {
                if (Tutorial_UpdateShown() != 0) {
                    flags |= 0x1000;
                }
                if (Puzzle_UpdateShown() != 0) {
                    flags |= 0x2000;
                }
            }
            if (flags == 0) {
                flags |= 0x4000;
            }
        }
        break;
    case 1:
        if (ReferenceRoom_IsOpen() != 0) {
            for (i = 0; i < 3; i++) {
                flags |= Tutorial_TakeCompleted(i) << (i + 0xf);
            }
            for (i = 0; i < 3; i++) {
                flags |= Puzzle_TakeCompleted(i) << (i + 0x12);
            }
            flags |= 0x200000;
        }
        break;
    }
    return flags;
}
