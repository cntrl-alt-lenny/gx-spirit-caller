#include "game/ov022_core.h"

#define MUSIC_GAME_OVER 0x2e        /* JG_GAMEOVER1, a stream of sound_data.sdat */

/* Second step: loads the backgrounds and the letters and makes both screens black. */
int Ov022_LoadGameOverGraphics(void) {
    GameOver *game = &gOv022_GameOver;
    void *picture;
    void *colours;
    void *file;
    int i;

    Ov022_LoadBackground(FILE_UPPER_BG, LAYER_BG0, 1, gOv022_GameOver.colours[UPPER]);
    Ov022_LoadBackground(FILE_LOWER_BG, LAYER_DB_BG0, 1, gOv022_GameOver.colours[LOWER]);
    file = SpriteFile_LoadPicture(&picture, data_ov022_021ab9a0[FILE_NCGR]);
    NNS_G2dLoadImage1DMapping(picture, 0, VRAM_2D_MAIN, gOv022_ImageProxy);
    Task_Invoke(file);
    file = SpriteFile_LoadPalette(&colours, data_ov022_021ab9a0[FILE_NCLR]);
    NNS_G2dLoadPalette(colours, 0, VRAM_2D_MAIN, gOv022_PaletteProxy);
    Task_Invoke(file);
    Copy32(OBJ_PALETTE(0), gOv022_GameOver.letterColours, PALETTE_SIZE);

    gOv022_Allocator.gameOver.animationFile =
        SpriteFile_LoadAnimations(&gOv022_GameOver.animationBank, data_ov022_021ab9a0[FILE_NANR]);
    gOv022_Allocator.gameOver.cellFile =
        SpriteFile_LoadCells(&gOv022_GameOver.cellBank, data_ov022_021ab9a0[FILE_NCER]);
    for (i = 0; i < MESSAGE_LETTERS; i++) {
        int letter = gOv022_Messages[gSave.language].letters[i];
        if (letter != SPACE) {
            game->cells[i] = NNS_G2dGetCellDataByIdx(game->cellBank, (u16)letter);
        }
    }

    gOv022_Allocator.gameOver.fadeLength = FRAMES(20);
    gOv022_Allocator.gameOver.timer = FRAMES(20);
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, -16);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, -16);
    Sound_PlayMusic(MUSIC_GAME_OVER, 1, 0, -1);
    return 1;
}
