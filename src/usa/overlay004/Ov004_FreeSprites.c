#include "../game/ov004_core.h"

void Ov004_FreeSprites(SpriteSheet *sheet) {
    if (sheet->files[0] != 0) {
        Task_Invoke(sheet->files[0]);
    }
    if (sheet->files[1] != 0) {
        Task_Invoke(sheet->files[1]);
    }
    sheet->files[0] = 0;
    sheet->files[1] = 0;
}
