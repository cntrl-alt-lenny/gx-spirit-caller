#include "ov002_core.h"

extern char data_ov002_022ccf74[];
extern int File_Load(void *path, int alignment, int group);
extern int Texture_Load(int file, int texture, int palette);
extern void Task_Invoke(int block);

int Ov002_LoadMiniMonsterPalette(int unused0) {
    int palette = File_Load(data_ov002_022ccf74, 4, 0);

    Texture_Load(palette, -1, 11264);
    Task_Invoke(palette);
    return 1;
}
