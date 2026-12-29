#include "../game/card_file_data.h"
#include "../game/card_properties.h"
#include "../game/scene2d.h"
#include "../game/card_tables.h"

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
        Memory_FreeBlock(passwords);
    }
    return card;
}
