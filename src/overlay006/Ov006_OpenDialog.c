#include "game/ov006_core.h"

extern const u32 gOv006_DialogScript[];               /* the script of the buttons */

/* argument is the card or the recipe that the text needs. */
int Ov006_OpenDialog(Dialog *dialog, int number, int argument) {
    DialogLayout *layout;

    if (gSave.language == LANGUAGE_JAPANESE) {
        layout = &gOv006_DialogsJapanese[number];
    } else {
        layout = &gOv006_Dialogs[number];
    }
    dialog->number = number;
    dialog->argument = argument;
    dialog->frame = 0;
    dialog->width = layout->width;
    dialog->height = layout->height;
    dialog->column = 0;
    dialog->row = 0;
    dialog->oldColumn = dialog->column;
    dialog->oldRow = dialog->row;
    dialog->x = 128 - dialog->width * 8 / 2;
    dialog->y = 96 - dialog->height * 8 / 2;
    switch (layout->buttons) {
    case DIALOG_YES_NO:
        dialog->columns = 2;
        dialog->rows = 1;
        break;
    case DIALOG_OK:
        dialog->columns = 1;
        dialog->rows = 1;
        break;
    default:
        dialog->columns = 0;
        dialog->rows = 0;
        break;
    }
    Ov006_InitDialogWindow(dialog);
    Ov006_InitDialogText(dialog);
    Ov006_LoadDialogWindow(dialog);
    Ov006_DrawDialogWindow(dialog);
    Ov006_DrawDialogTexts(dialog);
    Ov006_ShowDialogWindow(dialog, 1);
    Ov006_ShowDialogText(dialog, 1);
    dialog->script = Script_Open(gOv006_DialogScript);
    Script_Start(dialog->script);
    return 1;
}
