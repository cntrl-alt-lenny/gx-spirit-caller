#include "../game/ov010_core.h"

void Ov010_LoadBackground(u32 layer, int highSlot, u32 file) {
    GraphicsLoadRequest load;
    void *data;
    int index;

    switch (file) {
    case BG_FILE_TUTORIAL:
        index = BG_FILE_TUTORIAL;
        break;
    case BG_FILE_PUZZLE:
        index = BG_FILE_PUZZLE;
        break;
    case BG_FILE_NORMAL:
        index = BG_FILE_NORMAL;
        break;
    case BG_FILE_MAIL:
        index = BG_FILE_MAIL;
        break;
    case BG_FILE_DETAIL_BAR:
        index = BG_FILE_DETAIL_BAR;
        break;
    default:
        index = BG_FILE_ACADEMY;
        break;
    }
    data = File_Load(gOv010_BackgroundFiles[index], 4, 0);
    GraphicsLoad_Init(&load);
    switch (layer) {
    case MAIN_BG0:
        load.layer = LAYER_BG0;
        load.extendedSlot = highSlot == 0 ? 0 : 2;
        break;
    case MAIN_BG1:
        load.layer = LAYER_BG1;
        load.extendedSlot = highSlot == 0 ? 1 : 3;
        break;
    case MAIN_BG2:
        load.layer = LAYER_BG2;
        load.extendedSlot = 2;
        break;
    case MAIN_BG3:
        load.layer = LAYER_BG3;
        load.extendedSlot = 3;
        break;
    case SUB_BG0:
        load.layer = LAYER_DB_BG0;
        load.extendedSlot = highSlot == 0 ? 0 : 2;
        break;
    case SUB_BG1:
        load.layer = LAYER_DB_BG1;
        load.extendedSlot = highSlot == 0 ? 1 : 3;
        break;
    case SUB_BG2:
        load.layer = LAYER_DB_BG2;
        load.extendedSlot = 2;
        break;
    case SUB_BG3:
        load.layer = LAYER_DB_BG3;
        load.extendedSlot = 3;
        break;
    }
    load.file = data;
    load.useExtendedPalette = 1;
    GraphicsLoad_Run(&load);
    Task_Invoke(data);
}
