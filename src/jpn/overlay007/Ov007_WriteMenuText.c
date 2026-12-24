#include "../game/ov007_core.h"

/* Writes the menu, with number and name of each choice. */
int Ov007_WriteMenuText(EffectMenu *menu) {
    char *tiles;
    int offset;
    char *monsterName;
    const char *attackName;
    char text[256];

    tiles = G2S_GetBG3CharPtr();
    offset = menu->monster * sizeof(CardMonster);
    monsterName = func_0202b0ac(((CardMonster *)((char *)data_020c95b4 + offset))->id);
    attackName = Ov007_GetAttackName(&gOv007_View, menu->attack);
    MIi_CpuClearFast(0, tiles, 0x6000);
    sprintf(text, gOv007_MenuFormat, menu->attack, attackName, menu->size,
        gOv007_SizeTexts[menu->size], menu->position, gOv007_PositionTexts[menu->position],
        menu->isReflected, gOv007_ReflectionTexts[menu->isReflected], menu->monster,
        ((CardMonster *)((char *)data_020c95b4 + offset))->id, monsterName);
    func_02004f3c(&menu->text, text, tiles, 0, 0, 12);
    return 1;
}
