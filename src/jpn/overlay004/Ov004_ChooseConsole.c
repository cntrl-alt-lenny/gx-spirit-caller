#include "../game/ov004_core.h"

/* The row of an old game, as ListRow.oldGame has it: through the union the code comes out shorter. */
typedef struct {
    u32 kind;
    s8 language, pad;
    char name[26];
} OldRow;

/* Asks the console of this row for a connection, or takes the card that it gives away. */
void Ov004_ChooseConsole(int index) {
    ListRow row;
    ConnectScene *scene = &gOv004_Scene;

    Ov004_GetConsole(index, &row);
    if (row.kind >= ROW_FIRST_CARD) {
        if (Card_GetOwnedCount(row.kind) < MAX_COPIES) {
            gSharedState_NewCardBase.newCard = row.kind;
            gSharedState.newCards = MAX_COPIES - Card_GetOwnedCount(row.kind);
            scene->nextScreen = SCREEN_NEW_CARD;
            scene->step = STEP_NEW_CARD;
        } else {
            PLAY_SOUND(SOUND_UNABLE);
            return;
        }
    } else {
        /* The original uses the full index here, even when the displayed rows wrap. */
        if (scene->isRowOldGame[index] != 0) {
            OldRow *oldRow = (OldRow *)&row;

            gSharedState.nameLanguages[0] = oldRow->language;
            gSharedState.nameLanguages[1] = gSave.nameLanguage;
            strcpy(gSharedState_PlayerNames[0], (char *)oldRow->name);
            strcpy(gSharedState_Player1Name, gSave.name);
            scene->isOldGame = 1;
            Wireless_JoinParent(index);
        } else {
            gSharedState.nameLanguages[0] = row.language;
            gSharedState.nameLanguages[1] = gSave.nameLanguage;
            strcpy(gSharedState_PlayerNames[0], (char *)row.name.text);
            strcpy(gSharedState_Player1Name, gSave.name);
            scene->isOldGame = 0;
            Wireless_JoinParent(index);
        }
        scene->chosen = index;
        scene->list[index % LIST_ROWS].kind = ROW_BUSY;
        scene->isOpponentKnown = 0;
        scene->unk7c = 0;
        scene->answer = ANSWER_NONE;
        scene->step = STEP_WAIT;
        Ov004_OpenDialog(&gOv004_Dialog, GameText_Get(TEXT_CONNECTING), DIALOG_NO_BUTTON);
    }
    PLAY_SOUND(SOUND_DECIDE);
}
