#include "../game/ov005_local.h"

extern char gOv005_KanaA[], gOv005_KanaI[], gOv005_KanaU[], gOv005_KanaE[], gOv005_KanaO[],
    gOv005_KanaKa[], gOv005_KanaKi[], gOv005_KanaKu[], gOv005_KanaKe[], gOv005_KanaKo[],
    gOv005_KanaSa[], gOv005_KanaShi[], gOv005_KanaSu[], gOv005_KanaSe[], gOv005_KanaSo[],
    gOv005_KanaTa[], gOv005_KanaChi[], gOv005_KanaTsu[], gOv005_KanaTe[], gOv005_KanaTo[],
    gOv005_KanaNa[], gOv005_KanaNi[], gOv005_KanaNu[], gOv005_KanaNe[], gOv005_KanaNo[],
    gOv005_KanaHa[], gOv005_KanaHi[], gOv005_KanaFu[], gOv005_KanaHe[], gOv005_KanaHo[],
    gOv005_KanaMa[], gOv005_KanaMi[], gOv005_KanaMu[], gOv005_KanaMe[], gOv005_KanaMo[],
    gOv005_KanaYa[], gOv005_KanaNone[], gOv005_KanaYu[], gOv005_KanaYo[], gOv005_KanaRa[],
    gOv005_KanaRi[], gOv005_KanaRu[], gOv005_KanaRe[], gOv005_KanaRo[], gOv005_KanaWa[],
    gOv005_KanaWo[], gOv005_KanaN[];

/* For each key of the first five rows, one column after the other: the forms of its kana (small
 * ones, with other marks, and katakana). They come before the kanji on PAGE_KANJI. */
char *gOv005_KanaOfKeys[KANA_KEYS] = {
    gOv005_KanaA, gOv005_KanaI, gOv005_KanaU, gOv005_KanaE, gOv005_KanaO,
    gOv005_KanaKa, gOv005_KanaKi, gOv005_KanaKu, gOv005_KanaKe, gOv005_KanaKo,
    gOv005_KanaSa, gOv005_KanaShi, gOv005_KanaSu, gOv005_KanaSe, gOv005_KanaSo,
    gOv005_KanaTa, gOv005_KanaChi, gOv005_KanaTsu, gOv005_KanaTe, gOv005_KanaTo,
    gOv005_KanaNa, gOv005_KanaNi, gOv005_KanaNu, gOv005_KanaNe, gOv005_KanaNo,
    gOv005_KanaHa, gOv005_KanaHi, gOv005_KanaFu, gOv005_KanaHe, gOv005_KanaHo,
    gOv005_KanaMa, gOv005_KanaMi, gOv005_KanaMu, gOv005_KanaMe, gOv005_KanaMo,
    gOv005_KanaYa, gOv005_KanaNone, gOv005_KanaYu, gOv005_KanaNone, gOv005_KanaYo,
    gOv005_KanaRa, gOv005_KanaRi, gOv005_KanaRu, gOv005_KanaRe, gOv005_KanaRo,
    gOv005_KanaWa, gOv005_KanaWo, gOv005_KanaN, gOv005_KanaNone, gOv005_KanaNone,
};
