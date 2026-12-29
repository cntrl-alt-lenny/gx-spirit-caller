#include "../../game/ov002_card_list_sprite.h"

char gOv002_AttributeObjectPath[24] = "/duel2d/attr_obj.LZ5bg";
char gOv002_ScrollLeftPath[24] = "/duel2d/scroll_l.LZ5bg";
char gOv002_SortOnPath[24] = "/duel2d/sort_on.LZ5bg";
char gOv002_InfoObjectPath[24] = "/duel2d/info_obj.LZ5bg";
char gOv002_SortIconPath[24] = "/duel2d/sort_icon.LZ5bg";
char gOv002_CardPositionPath[24] = "/duel2d/card_posi.LZ5bg";
char gOv002_CardFontPath[24] = "/duel2d/card_font.LZ5bg";
char gOv002_TypeObjectPath[24] = "/duel2d/type_obj.LZ5bg";
char gOv002_IconObjectPath[24] = "/duel2d/icon_obj.LZ5bg";
char gOv002_ScrollRightPath[24] = "/duel2d/scroll_r.LZ5bg";
char gOv002_CardStatePath[28] = "/duel2d/card_state.LZ5bg";
char gOv002_ScrollBoxPath[28] = "/duel2d/scroll_box.LZ5bg";
char gOv002_CardOwnerPath[28] = "/duel2d/card_owner.LZ5bg";
char gOv002_CursorSelect2Path[28] = "/duel2d/cursor_sel2.LZ5bg";
SpriteFile gOv002_CardListSpriteFiles[] = {
    {gOv002_SortOnPath, 0xc180},
    {gOv002_SortIconPath, 0xc380},
    {gOv002_CardOwnerPath, 0xca80},
    {gOv002_CardPositionPath, 0xce80},
    {gOv002_CardStatePath, 0xd480},
    {gOv002_CursorSelect2Path, 0xda80},
    {gOv002_AttributeObjectPath, 0xea80},
    {gOv002_TypeObjectPath, 0xf380},
    {gOv002_IconObjectPath, 0x10880},
    {gOv002_InfoObjectPath, 0x10e80},
    {gOv002_CardFontPath, 0x10f80},
    {gOv002_ScrollBoxPath, 0x11200},
    {gOv002_ScrollLeftPath, 0x11600},
    {gOv002_ScrollRightPath, 0x11a00},
};
