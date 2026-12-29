#include "../game/ov006_tables.h"

/* The text in the window, and below it the names of the buttons in four rows of their own. */
int Ov006_DrawDialogTexts(Dialog *dialog) {
    char buffer[256];
    DialogLayout *layout;
    short *names;
    int i;
    int count;
    int x;
    int width;
    int height;
    char *tiles;
    int tileCount;
    char *text;
    char *buttonTiles;

    if (gSave.language == LANGUAGE_JAPANESE) {
        layout = &gOv006_DialogsJapanese[dialog->number];
    } else {
        layout = &gOv006_Dialogs[dialog->number];
    }
    width = (layout->x + layout->textWidth + 7) / 8;
    height = (layout->y + layout->textHeight + 7) / 8;
    MIi_CpuClearFast(0, G2S_GetBG2ScrPtr(), MAP_SIZE);
    Text_InitArea(&dialog->text, width, height);
    Text_WriteMap(&dialog->text, G2S_GetBG2ScrPtr(), dialog->textTile, dialog->textPalette);
    tiles = (char *)G2S_GetBG2CharPtr() + dialog->textTile * TILE_SIZE;
    tileCount = width * height;
    MIi_CpuClearFast(0, tiles, tileCount * TILE_SIZE);
    text = 0;
    if (layout->text) {
        text = GameText_Get(layout->text);
        if (layout->argument == DIALOG_WITH_CARD) {
            sprintf(buffer, text, Card_GetName(dialog->argument));
        } else if (layout->argument == DIALOG_WITH_RECIPE) {
            sprintf(buffer, text, ((Deck *)dialog->argument)->name);
        } else {
            sprintf(buffer, text);
        }
        text = buffer;
    }
    if (text) {
        if (layout->argument == DIALOG_WITH_RECIPE) {
            Text_SetWidthModeForLanguage(((Deck *)dialog->argument)->language);
        } else {
            Text_SetWidthModeForLanguage(gSave.language);
        }
        Text_SetSpaceWidth(&dialog->text, 5);
        Text_DrawWithOutline(&dialog->text, text, tiles, layout->x, layout->y, 12);
        Text_SetSpaceWidth(&dialog->text, -1);
    }
    text = 0;
    if (layout->secondText) {
        text = GameText_Get(layout->secondText);
    }
    if (text) {
        Text_SetWidthModeForLanguage(gSave.language);
        Text_SetSpaceWidth(&dialog->text, 5);
        Text_DrawWithOutline(&dialog->text, text, tiles, layout->x, layout->y, 12);
        Text_SetSpaceWidth(&dialog->text, -1);
    }
    if (layout->buttons) {
        Text_InitArea(&dialog->text, MAP_COLUMNS, 4);
        Text_WriteMap(&dialog->text, G2S_GetBG2ScrPtr() + MAP_AT(0, dialog->height - 4),
            dialog->textTile + tileCount, dialog->textPalette);
        buttonTiles = (char *)G2S_GetBG2CharPtr() + (dialog->textTile + tileCount) * TILE_SIZE;
        MIi_CpuClearFast(0, buttonTiles, MAP_AT(0, 4) * TILE_SIZE);
        count = dialog->columns;
        if (layout->buttons == DIALOG_YES_NO) {
            names = gOv006_DialogYesNoTexts;
        } else if (layout->buttons == DIALOG_OK) {
            names = gOv006_DialogOkText;
        } else {
            names = 0;
        }
        for (i = 0; i < count; i++) {
            int length;
            int left;

            text = GameText_Get(names[i]);
            length = Text_GetWidthWithSpaces(text, 12, 5);
            left = dialog->width * 8 / 2 - length / 2;
            x = left + (1 - count + i * 2) * DIALOG_BUTTON_STEP / 2;
            Text_SetSpaceWidth(&dialog->text, 5);
            Text_DrawWithOutline(&dialog->text, text, buttonTiles, x, 5, 12);
            Text_SetSpaceWidth(&dialog->text, -1);
        }
    }
    GXS_LoadBGPltt(gTextPalette, dialog->textPalette * PALETTE_SIZE, sizeof(gTextPalette));
    return 1;
}
