#include "../game/ov002_animation.h"
#include <nitro/mi.h>

struct Script;
extern struct Script *Script_Open(unsigned int *script);
struct Script;
extern int Script_Start(struct Script *script);
extern unsigned int SysWork_GetBackgroundVariant(void);
extern int Story_GetDuelEffectVariant(void);
extern int Script_SetSharedValue(unsigned int index, unsigned int value);
extern int Script_SetPath(int index, const char *path);
/* Passed the object, though it does not use it. */
extern int Ov002_LoadMiniMonsterPalette(Ov002Animation *unusedEffects);
extern char gOv002_DuelEffects[];
extern u32 gDuelEffectsMainScript[], gDuelEffectSubScript[];
extern char gSharedState[];
typedef struct { short key, value; } Pair;
extern Pair gOv002_DuelEffectSetByField[]; extern Pair gOv002_DuelPlaceEffectSets[];
extern int gSave[];

void Ov002_InitDuelEffects(Ov002Animation *effects) {
    int i, set, variant, key;
    u32 display;
    Ov002Picture *picture;
    Ov002Picture *stat;
    int j;
    Ov002Picture *effect;
    int k;
    Ov002Picture *preview;
    int m;
    Ov002Picture *extra;
    int n;
    Ov002BoardLocation *current, *last;

    Fill32(0, gOv002_DuelEffects, sizeof(Ov002Animation));
    effects->main = 0;
    effects->sub = 0;
    effects->cutIn = 0;
    effects->supports = 0;
    effects->tick = 0;
    display = (*(volatile u32 *)0x04000000 & 0x1f00) >> 8;
    *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | ((display | 1) << 8);
    effects->main = Script_Open(gDuelEffectsMainScript);
    Script_Start(effects->main);
    effects->sub = Script_Open(gDuelEffectSubScript);
    Script_Start(effects->sub);
    /* The scripts get a set number, looked up in a table of 65 pairs (12 if absent), and a
     * variant of that set. */
    key = *(int *)(gSharedState + 0xb84);
    variant = 0;
    set = 12;
    for (i = 0; i < 65; i++) {
        if (key == gOv002_DuelEffectSetByField[i].key) {
            set = gOv002_DuelPlaceEffectSets[i].key;
            break;
        }
    }
    switch (set) {
    case 18:
    case 19:
    case 20:
        variant = Story_GetDuelEffectVariant();
        break;
    case 12:
    case 13:
    case 14:
        variant = SysWork_GetBackgroundVariant();
        break;
    }
    Script_SetSharedValue(6, set);
    Script_SetSharedValue(7, variant);
    Script_SetSharedValue(4, (u32)(gSave[1] << 29) >> 29);
    for (i = 0, picture = effects->entries; i < 46; i++, picture++) {
        picture->path[0] = 0;
        picture->cardId = -1;
        picture->flags = 0;
        Script_SetPath(i, picture->path);
    }
    for (j = 0, stat = effects->stats; j < 10; j++, stat++) {
        stat->path[0] = 0;
        stat->cardId = -1;
        stat->flags = 0;
        Script_SetPath(j + 46, stat->path);
        effects->names[j][0] = 0;
    }
    for (i = 0, picture = effects->battle; i < 2; i++, picture++) {
        picture->path[0] = 0;
        picture->cardId = -1;
        picture->flags = 0;
        Script_SetPath(i + 56, picture->path);
    }
    for (k = 0, effect = effects->effects; k < 6; k++, effect++) {
        effect->path[0] = 0;
        effect->cardId = -1;
        effect->flags = 0;
        Script_SetPath(k + 58, effect->path);
    }
    for (m = 0, preview = effects->preview; m < 3; m++, preview++) {
        preview->path[0] = 0;
        preview->cardId = -1;
        preview->flags = 0;
        Script_SetPath(m + 64, preview->path);
    }
    for (n = 0, extra = effects->extra; n < 2; n++, extra++) {
        extra->path[0] = 0;
        extra->cardId = -1;
        extra->flags = 0;
        Script_SetPath(n + 67, extra->path);
    }
    for (i = 0; i < 3; i++) {
        effects->ids[i] = -1;
        effects->pending[i] = -1;
    }
    effects->shownId = -1;
    effects->pendingId = -1;
    effects->detailFlags = 0;
    effects->unkC44 = 0;
    effects->unkC48 = 1;
    effects->fieldSoundCard = 0;
    effects->mode = 0;
    effects->argument = 0;
    effects->cardId = -1;
    effects->step = 0;
    effects->timer = 0;
    effects->detail.player = 0;
    effects->detail.area = 31;
    for (i = 0, current = effects->current, last = effects->last; i < 2; i++, current++, last++) {
        current->player = (u16)i;
        current->area = 31;
        last->player = (u16)i;
        last->area = 31;
    }
    effects->fieldKind = 0;
    effects->unkCA8 = 0;
    effects->unkCAC = 0;
    for (i = 0; i < 5; i++) {
        effects->materialIds[i] = 0;
    }
    effects->nextMaterial = 0;
    effects->unkD10 = 0;
    Ov002_LoadMiniMonsterPalette(effects);
}
