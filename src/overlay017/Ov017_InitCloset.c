#include "game/ov017_core.h"

/* First step: video memory, layers, texts and fonts; then the titles that depend on numbers (cards,
 * levels, duels, spirits, clothes), and the two screens.
 *
 * Several variables are used twice; the code only matches like this. */
int Ov017_InitCloset(void) {
    /* How many cards there are, the player has and the player has used, of each kind. */
    int monsters, spells, traps;
    int ownMonsters, ownSpells, ownTraps;
    int usedMonsters, usedSpells, usedTraps;
    int monsterShare, spellShare, trapShare, cardShare;
    int level, cards, i, card;
    int duelist, kind;
    char *record;

    /* This variable, and `power` below, are only there to match. */
    {
        u32 display = REG_DISPCNT;

        display &= ~PLANES_MASK;
        REG_DISPCNT = display;
    }
    REG_DB_DISPCNT = REG_DB_DISPCNT & ~PLANES_MASK;
    MIi_CpuClearFast(OAM_HIDDEN, MAIN_OAM, OAM_SIZE);
    MIi_CpuClearFast(OAM_HIDDEN, SUB_OAM, OAM_SIZE);
    MIi_CpuClearFast(0, BG_PALETTE(0), PALETTES_SIZE);
    MIi_CpuClearFast(0, DB_BG_PALETTE(0), PALETTES_SIZE);
    Screen_Reset();
    GX_SetBankForLCDC(VRAM_ALL_BANKS);
    MIi_CpuClearFast(0, ALL_VRAM, ALL_VRAM_SIZE);
    GX_DisableBankForLCDC();

    REG_BLDCNT = 0;
    REG_DB_BLDCNT = 0;
    G2x_SetBlendAlpha_(&REG_BLDCNT, 0, 0, 0, 0);
    G2x_SetBlendAlpha_(&REG_DB_BLDCNT, 0, 0, 0, 0);
    G2x_SetPlaneBrightness(&REG_BLDCNT, 0, 0);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0, 0);
    {
        u16 power = REG_POWCNT1;

        power |= LCD_SWAP;
        REG_POWCNT1 = power;
    }

    GX_SetGraphicsMode(1, 0, 0);
    GX_SetBankForBG(VRAM_A);
    GX_SetBankForBGExtPltt(VRAM_E);
    GX_SetBankForOBJ(VRAM_B);
    GX_SetBankForOBJExtPltt(VRAM_F);
    REG_DISPCNT = (REG_DISPCNT & ~SPRITE_MAPPING_MASK) | SPRITE_MAPPING_1D_128K;
    Layer_SetSpriteMapping(LAYER_OBJ, 2);
    REG_BG3CNT = (REG_BG3CNT & BGCNT_KEEP) | BG_256_COLOURS | BG_MAP(25);
    REG_BG2CNT = (REG_BG2CNT & BGCNT_KEEP) | BG_WIDTH_512 | BG_256_COLOURS | BG_MAP(30);
    REG_BG1CNT = (REG_BG1CNT & BGCNT_KEEP) | BG_WIDTH_512 | BG_TILES(2) | BG_MAP(28);
    REG_BG0CNT = (REG_BG0CNT & BGCNT_KEEP) | BG_TILES(2) | BG_MAP(26);

    GXS_SetGraphicsMode(0);
    GX_SetBankForSubBG(VRAM_C);
    GX_SetBankForSubBGExtPltt(VRAM_H);
    GX_SetBankForSubOBJ(VRAM_D);
    GX_SetBankForSubOBJExtPltt(VRAM_I);
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~SPRITE_MAPPING_MASK) | SPRITE_MAPPING_1D_128K;
    Layer_SetSpriteMapping(LAYER_DB_OBJ, 2);
    REG_DB_BG3CNT = (REG_DB_BG3CNT & BGCNT_KEEP) | BG_256_COLOURS | BG_MAP(31);
    REG_DB_BG2CNT = (REG_DB_BG2CNT & BGCNT_KEEP) | BG_TILES(2) | BG_MAP(30);
    REG_DB_BG1CNT = (REG_DB_BG1CNT & BGCNT_KEEP) | BG_TILES(2) | BG_MAP(29);
    REG_DB_BG0CNT = (REG_DB_BG0CNT & BGCNT_KEEP) | BG_HEIGHT_512;

    SpriteList_Create(ENGINE_MAIN | ENGINE_SUB);
    Touch_Init();
    CardData_SetWork(&gOv017_GameText);
    CardData_Load(gSave.language);
    GameText_Load(gSave.language);
    Text_LoadHalfWidthFonts(6);
    Text_SetWidthModeForLanguage(gSave.language);
    GXx_SetMasterBrightness_((u16 *)&REG_MASTER_BRIGHT, -16);
    GXx_SetMasterBrightness_((u16 *)&REG_DB_MASTER_BRIGHT, -16);
    REG_BG3CNT = (REG_BG3CNT & ~BGCNT_PRIORITY) | 3;
    REG_BG2CNT = (REG_BG2CNT & ~BGCNT_PRIORITY) | 2;
    REG_BG1CNT = (REG_BG1CNT & ~BGCNT_PRIORITY) | 1;
    REG_BG0CNT = (REG_BG0CNT & ~BGCNT_PRIORITY) | 1;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & ~BGCNT_PRIORITY) | 3;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & ~BGCNT_PRIORITY) | 2;
    REG_DB_BG1CNT = REG_DB_BG1CNT & ~BGCNT_PRIORITY;
    REG_DB_BG0CNT = REG_DB_BG0CNT & ~BGCNT_PRIORITY;

    monsters = 0;
    spells = 0;
    traps = 0;
    ownTraps = 0;
    cards = gCardTableLength;
    ownMonsters = 0;
    ownSpells = 0;
    usedMonsters = 0;
    usedSpells = 0;
    usedTraps = 0;
    for (i = 1; i < cards; i++) {
        card = Card_GetId(i);
        if (card != CARD_MASKED_CHOPPER) {
            switch (Card_GetFrame(card)) {
            case 0:
            case 1:
            case 2:
            case 3:
                if (Card_IsToken(card) == 0) {
                    monsters++;
                    if (Card_WasObtained(card)) {
                        ownMonsters++;
                    }
                    if (Card_HasDuelUseMark(card)) {
                        usedMonsters++;
                    }
                }
                break;
            case 7:
                spells++;
                if (Card_WasObtained(card)) {
                    ownSpells++;
                }
                if (Card_HasDuelUseMark(card)) {
                    usedSpells++;
                }
                break;
            case 8:
                traps++;
                if (Card_WasObtained(card)) {
                    ownTraps++;
                }
                if (Card_HasDuelUseMark(card)) {
                    usedTraps++;
                }
                break;
            }
        }
    }

    /* Per cent. */
    if (monsters == 0) {
        monsterShare = 0;
    } else {
        monsterShare = ownMonsters * 100 / monsters;
    }
    if (spells == 0) {
        spellShare = 0;
    } else {
        spellShare = ownSpells * 100 / spells;
    }
    if (traps == 0) {
        trapShare = 0;
    } else {
        trapShare = ownTraps * 100 / traps;
    }
    {
        int total = monsters + spells + traps;
        int own = ownMonsters + ownSpells + ownTraps;

        if (total == 0) {
            cardShare = 0;
        } else {
            cardShare = own * 100 / total;
        }
    }
    if (usedMonsters == 0) {
        usedMonsters = 0;
    } else {
        usedMonsters = usedMonsters * 100 / monsters;
    }
    if (usedSpells == 0) {
        spells = 0;
    } else {
        spells = usedSpells * 100 / spells;
    }
    if (usedTraps == 0) {
        traps = 0;
    } else {
        traps = usedTraps * 100 / traps;
    }
    if (monsterShare >= 80) {
        PlayerTitle_Unlock(TITLE_MONSTER_COLLECTOR);
    }
    if (spellShare >= 80) {
        PlayerTitle_Unlock(TITLE_SPELL_COLLECTOR);
    }
    if (trapShare >= 80) {
        PlayerTitle_Unlock(TITLE_TRAP_COLLECTOR);
    }
    if (cardShare >= 100) {
        PlayerTitle_Unlock(TITLE_CARD_COMPLETER);
    }
    if (usedMonsters >= 50) {
        PlayerTitle_Unlock(TITLE_PRINCE_OF_SUMMONING);
    }
    if (usedMonsters >= 100) {
        PlayerTitle_Unlock(TITLE_KING_OF_SUMMONING);
    }
    if (spells >= 50) {
        PlayerTitle_Unlock(TITLE_PRINCE_OF_SPELLS);
    }
    if (spells >= 100) {
        PlayerTitle_Unlock(TITLE_KING_OF_SPELLS);
    }
    if (traps >= 50) {
        PlayerTitle_Unlock(TITLE_PRINCE_OF_TRAPS);
    }
    if (traps >= 100) {
        PlayerTitle_Unlock(TITLE_KING_OF_TRAPS);
    }

    {
        u32 schoolLevel = gSave.level;
        u32 wifiLevel = gSave.wifiLevel;

        level = wifiLevel;
        if (wifiLevel <= schoolLevel) {
            level = schoolLevel;
        }
    }
    if (level >= 5) {
        PlayerTitle_Unlock(TITLE_NOVICE_DUELIST);
    }
    if (level >= 10) {
        PlayerTitle_Unlock(TITLE_MID_CLASS_DUELIST);
    }
    if (level >= 20) {
        PlayerTitle_Unlock(TITLE_FIRST_CLASS_DUELIST);
    }
    if (level >= 30) {
        PlayerTitle_Unlock(TITLE_CHARISMATIC_DUELIST);
    }
    if (level >= 40) {
        PlayerTitle_Unlock(TITLE_PRO_DUELIST);
    }

    {
        int results[3] = { 0, 0, 0 };   /* won, lost, drawn */

        /* The three bytes of each duelist, as in Duelist_GetRecord. */
        record = (char *)&GetSystemWork()->people[1];
        for (duelist = 1; duelist < 87; duelist++, record += sizeof(DuelistState)) {
            for (kind = 0; kind < 3; kind++) {
                results[kind] += (u8)record[kind - 4];
            }
        }
        results[0] += gSave.wins;
        results[1] += gSave.losses;
        results[2] += gSave.draws;
        if (results[0] + results[1] + results[2] >= 100) {
            PlayerTitle_Unlock(TITLE_DUEL_ADMIRER);
        }
        if (results[0] >= 500) {
            PlayerTitle_Unlock(TITLE_KING_OF_DUELS);
        }
        if (results[1] >= 100) {
            PlayerTitle_Unlock(TITLE_DROPOUT_BOY);
        }
    }

    /* Now the numbers of spirits, disks and clothes. The last disk and the last kind of clothes do
     * not count. */
    monsters = Ov017_CountBits(gSave.spirits);
    spells = Ov017_CountBits((u16)gSave.disks & 0x7f);
    traps = Ov017_CountBits(gSave.clothes & 0x7ff);
    if (monsters >= 8) {
        PlayerTitle_Unlock(TITLE_SPIRIT_FRIEND);
    }
    if (monsters >= 16) {
        PlayerTitle_Unlock(TITLE_SPIRIT_SUMMONER);
    }
    if (spells >= 3) {
        PlayerTitle_Unlock(TITLE_DISK_COLLECTOR);
    }
    if (spells >= 7) {
        PlayerTitle_Unlock(TITLE_DISK_USER);
    }
    if (traps >= 5) {
        PlayerTitle_Unlock(TITLE_CLOTHES_COLLECTOR);
    }
    if (traps >= 11) {
        PlayerTitle_Unlock(TITLE_FASHIONABLE_DUELIST);
    }
    /* And the number of spirits on the third level or higher. */
    monsters = 0;
    for (i = 0; i < SPIRITS; i++) {
        if (gSave.spiritStates[i].level >= 2) {
            monsters++;
        }
    }
    if (monsters >= 8) {
        PlayerTitle_Unlock(TITLE_SPIRIT_MESSENGER);
    }
    if (monsters >= 16) {
        PlayerTitle_Unlock(TITLE_SPIRIT_KING);
    }

    Ov017_InitPlayer(&gOv017_Player);
    Ov017_InitMenu(&gOv017_Menu);
    return 1;
}
