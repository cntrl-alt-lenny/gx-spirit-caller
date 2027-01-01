#include "../game/ov004_core.h"

/* The Wi-Fi task looks at .chosen and connects. No friend gives a card away here; that part is the
 * same as in the list of consoles. */
void Ov004_ChooseFriend(int index) {
    ConnectScene *scene = &gOv004_Scene;
    ListRow row;

    Ov004_GetFriend(index, &row);
    if (row.kind >= ROW_FIRST_CARD) {
        if (Card_GetOwnedCount(row.kind) < MAX_COPIES) {
            gSharedState_NewCardBase.newCard = row.kind;
            gSharedState.newCards = MAX_COPIES - Card_GetOwnedCount(row.kind);
            scene->nextScreen = SCREEN_NEW_CARD;
        } else {
            PLAY_SOUND(SOUND_UNABLE);
            return;
        }
    } else {
        scene->chosen = index;
        scene->isOpponentKnown = 0;
        scene->unk7c = 0;
        scene->answer = ANSWER_NONE;
    }
    PLAY_SOUND(SOUND_DECIDE);
}
