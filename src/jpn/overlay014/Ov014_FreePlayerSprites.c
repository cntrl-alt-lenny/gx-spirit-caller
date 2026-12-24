#include "../game/ov014_core.h"

/* Frees the sprites of the character, and colours that have not been sent yet. */
int Ov014_FreePlayerSprites(CharaMakePlayer *player) {
    int i;

    for (i = 0; i < PARTS; i++) {
        SpriteSet_Free(player->parts[i].animationBank, &player->parts[i].sprite,
            player->parts[i].files);
        player->parts[i].files[0] = player->parts[i].files[1] = 0;
    }
    VBlank_ClearCallback();
    for (i = 0; i < 2; i++) {
        if (gOv014_PlayerPalettes[i] != 0) {
            Task_InvokeLocked(gOv014_PlayerPalettes[i]);
        }
    }
    return 1;
}
