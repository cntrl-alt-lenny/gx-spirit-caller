#include "../game/card_tables.h"

extern char gCardPasswordPath[];
extern void *File_Load(const char *path, int alignment, int group);
extern unsigned int Card_GetId(int index);
extern void Task_InvokeLocked(void *block);

int Card_FindByPassword(int password) {
    int card = -1;
    int *passwords;
    int i;

    if (password == 0) {
        return card;
    }
    passwords = File_Load(gCardPasswordPath, 4, 0);
    for (i = 1; i < gCardTableLength; i++) {
        if (password == passwords[i]) {
            card = Card_GetId(i);
            break;
        }
    }
    if (passwords != 0) {
        Task_InvokeLocked(passwords);
    }
    return card;
}
