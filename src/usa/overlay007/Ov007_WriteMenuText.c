#include "../game/ov007_core.h"

/* Writes the menu, with number and name of each choice. */
int Ov007_WriteMenuText(EffectMenu *menu) {
    char *tiles;
    CardMonster *monster;
    char *monsterName;
    const char *attackName;
    char text[256];

    tiles = G2S_GetBG3CharPtr();
    monster = &gCardModels.entries[menu->monster];
    monsterName = Card_GetName(monster->id);
    attackName = Ov007_GetAttackName(&gOv007_View, menu->attack);
    MIi_CpuClearFast(0, tiles, MAP_AT(0, 24) * TILE_SIZE);
    sprintf(text, gOv007_MenuFormat, menu->attack, attackName, menu->size,
        gOv007_SizeTexts[menu->size], menu->position, gOv007_PositionTexts[menu->position],
        menu->isReflected, gOv007_ReflectionTexts[menu->isReflected], menu->monster,
        monster->id, monsterName);
    Text_Draw(&menu->text, text, tiles, 0, 0, 12);
    return 1;
}
