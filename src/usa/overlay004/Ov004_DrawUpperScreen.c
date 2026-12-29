#include "../game/ov004_core.h"

ConnectScene gOv004_Scene = {0};
extern char gOv004_PathCommUe[];
extern const char gOv004_PathWFIcons[], gOv004_PathWLIcons[];
extern char gOv004_PathBgUeWifi[], gOv004_PathBgUeMusen[];
extern char gOv004_PathAnimeWifi1[], gOv004_PathAnimeWifi2[], gOv004_PathAnimeWifi3[];
extern const char gOv004_PathAnimeMusen1[], gOv004_PathAnimeMusen2[];
extern char gOv004_FontMemory[FONT_MEMORY_SIZE];
/* Overlay 6: the scenes of the trunk and the recipes. */
extern int Ov006_RunTradeListScene(void);
extern int Ov006_RunSendRecipeScene(void);
extern int Ov006_RunReceiveRecipeScene(void);
extern void Ov004_DoNothing(void);
#define WAVE_TILES 4
#define GLOBE_TILES 10
#define TITLE_COLOUR 0x3860
#define MUSIC_CONNECT 0x27

/* The strength of the signal, and the animations: waves beside the two consoles, and with Wi-Fi the
 * globe between them. */
void Ov004_DrawUpperScreen(void) {
    Sprite icon;
    ConnectScene *scene = &gOv004_Scene;
    int strength = Link_GetSignalStrength();

    icon.attr2 = (strength << 8) / 128;
    icon.attr01 = ATTR01_16X16 | ATTR01_256_COLOURS | ATTR01_X(240) | ATTR01_Y(0);
    *SpriteList_Add(ENGINE_MAIN, 0) = icon;
    if (gOv004_Scene.isWifi != 0) {
        int frame = scene->frame;
        int phase = (frame / 20) % 12;
        int globe = (frame / 6) % 40;
        int left = 0;
        int right = 0;
        int row, y, x;

        if (phase >= 3 && phase < 6) {
            left = phase - 2;
        }
        if (phase >= 9 && phase < 12) {
            right = phase - 8;
        }
        for (row = 0, y = 0; row < WAVE_TILES; row++, y += MAP_COLUMNS) {
            for (x = 0; x < WAVE_TILES; x++) {
                u16 tile;

                if (left != 0) {
                    tile = scene->upperMap[(left - 1) * WAVE_TILES + y + x + 0x400];
                } else {
                    tile = 0;
                }
                ((u16 *)G2_GetBG2ScrPtr() + y + x)[MAP_AT(6, 8)] = tile;
                if (right != 0) {
                    tile = scene->upperMap[(right - 1) * WAVE_TILES + y + x + 0x480];
                } else {
                    tile = 0;
                }
                ((u16 *)G2_GetBG2ScrPtr() + y + x)[MAP_AT(22, 8)] = tile;
            }
        }
        for (row = 0; row < GLOBE_TILES; row++) {
            y = row * MAP_COLUMNS;
            for (x = 0; x < GLOBE_TILES; x++) {
                u16 tile;

                if (globe < 9) {
                    tile = scene->upperMap[(globe / 3) * 320 + (globe % 3) * GLOBE_TILES + y + x];
                } else {
                    tile = 0;
                }
                ((u16 *)G2_GetBG2ScrPtr() + y + x)[MAP_AT(11, 4)] = tile;
            }
        }
    } else {
        int phase = (scene->frame / 20) % 12;
        int left = 0;
        int right = 0;
        int row, y, x;

        if (phase >= 3 && phase < 6) {
            left = phase - 2;
        }
        if (phase >= 9 && phase < 12) {
            right = phase - 8;
        }
        for (row = 0, y = 0; row < WAVE_TILES; row++, y += MAP_COLUMNS) {
            for (x = 0; x < WAVE_TILES; x++) {
                u16 tile;

                if (left != 0) {
                    tile = scene->upperMap[(left - 1) * WAVE_TILES + y + x];
                } else {
                    tile = 0;
                }
                ((u16 *)G2_GetBG2ScrPtr() + y + x)[MAP_AT(11, 3)] = tile;
                if (right != 0) {
                    tile = scene->upperMap[(right - 1) * WAVE_TILES + y + x + 0x200];
                } else {
                    tile = 0;
                }
                ((u16 *)G2_GetBG2ScrPtr() + y + x)[MAP_AT(17, 3)] = tile;
            }
        }
    }
}

void Ov004_OpenUpperScreen(void) {
    ConnectScene *scene = &gOv004_Scene;
    const char *path;
    GraphicsLoadRequest icons;
    GraphicsLoadRequest load;
    u16 palette[16];
    char *text;
    char *tiles;

    Vram_ResetBgBanks();
    Vram_ResetObjBanks();
    Vram_ResetBgExtPaletteBanks();
    Vram_ResetObjExtPaletteBanks();
    Vram_ResetTextureBanks();
    Vram_ResetTexturePaletteBanks();
    GX_SetBankForBG(VRAM_B);
    GX_SetBankForOBJ(VRAM_A);
    GX_SetBankForBGExtPltt(VRAM_G);
    GX_SetBankForOBJExtPltt(VRAM_F);
    REG_DISPCNT = (REG_DISPCNT & ~SPRITE_MAPPING_MASK) | SPRITE_MAPPING_1D_128K;
    Layer_SetSpriteMapping(LAYER_OBJ, 2);
    Ov004_LoadSprites(&gOv004_Scene.upperSprites, gOv004_PathCommUe, ENGINE_MAIN, 0x3400, 0);
    GraphicsLoad_Init(&icons);
    if (gOv004_Scene.isWifi != 0) {
        path = gOv004_PathWFIcons;
    } else {
        path = gOv004_PathWLIcons;
    }
    icons.file = File_Load(path, 4, 0);
    icons.tileOffset = 0;
    icons.layer = LAYER_OBJ;
    icons.useExtendedPalette = 1;
    icons.paletteOffset = 0;
    GraphicsLoad_Run(&icons);
    Memory_Free(icons.file);
    REG_BG3CNT = (REG_BG3CNT & ~BGCNT_PRIORITY) | 3;
    REG_BG3OFS = 0;
    REG_BG3CNT = (REG_BG3CNT & BGCNT_KEEP) | BG_256_COLOURS | BG_TILES(1) | BG_MAP(6);
    MIi_CpuClearFast(0, G2_GetBG3CharPtr(), 0x40);
    REG_BG2CNT = (REG_BG2CNT & ~BGCNT_PRIORITY) | 3;
    REG_BG2OFS = 0;
    REG_BG2CNT = (REG_BG2CNT & BGCNT_KEEP) | BG_256_COLOURS | BG_TILES(4) | BG_MAP(4);
    MIi_CpuClearFast(0, G2_GetBG2CharPtr(), 0x40);
    if (scene->isWifi) {
        GraphicsLoad_Init(&load);
        load.file = File_Load(gOv004_PathBgUeWifi, 4, 0);
        load.layer = LAYER_BG3;
        load.tileOffset = 0x40;
        load.map = 0;
        load.extendedSlot = 3;
        load.useExtendedPalette = 1;
        load.paletteOffset = 0;
        GraphicsLoad_Run(&load);
        Memory_Free(load.file);
        GraphicsLoad_Init(&load);
        load.file = File_Load(gOv004_PathAnimeWifi2, 4, 0);
        load.layer = LAYER_BG2;
        load.tileOffset = 0x1840;
        load.map = (int)scene->upperMap;
        load.extendedSlot = 2;
        load.useExtendedPalette = 1;
        load.paletteOffset = 0;
        GraphicsLoad_Run(&load);
        Memory_Free(load.file);
        GraphicsLoad_Init(&load);
        load.file = File_Load(gOv004_PathAnimeWifi1, 4, 0);
        load.layer = LAYER_BG2;
        load.tileOffset = 0x40;
        load.map = (int)&scene->upperMap[0x400];
        load.extendedSlot = 2;
        load.useExtendedPalette = 1;
        load.paletteOffset = 0x200;
        GraphicsLoad_Run(&load);
        Memory_Free(load.file);
        GraphicsLoad_Init(&load);
        load.file = File_Load(gOv004_PathAnimeWifi3, 4, 0);
        load.layer = LAYER_BG2;
        load.tileOffset = 0xc40;
        load.map = (int)&scene->upperMap[0x480];
        load.extendedSlot = 2;
        load.useExtendedPalette = 1;
        load.paletteOffset = 0x400;
        GraphicsLoad_Run(&load);
        Memory_Free(load.file);
    } else {
        GraphicsLoad_Init(&load);
        load.file = File_Load(gOv004_PathBgUeMusen, 4, 0);
        load.layer = LAYER_BG3;
        load.tileOffset = 0x40;
        load.map = 0;
        load.extendedSlot = 3;
        load.useExtendedPalette = 1;
        load.paletteOffset = 0;
        GraphicsLoad_Run(&load);
        Memory_Free(load.file);
        GraphicsLoad_Init(&load);
        load.file = File_Load(gOv004_PathAnimeMusen1, 4, 0);
        load.layer = LAYER_BG2;
        load.tileOffset = 0x40;
        load.map = (int)scene->upperMap;
        load.extendedSlot = 2;
        load.useExtendedPalette = 1;
        load.paletteOffset = 0;
        GraphicsLoad_Run(&load);
        Memory_Free(load.file);
        GraphicsLoad_Init(&load);
        load.file = File_Load(gOv004_PathAnimeMusen2, 4, 0);
        load.layer = LAYER_BG2;
        load.tileOffset = 0x4040;
        load.map = (int)&scene->upperMap[0x200];
        load.extendedSlot = 2;
        load.useExtendedPalette = 1;
        load.paletteOffset = 0x200;
        GraphicsLoad_Run(&load);
        Memory_Free(load.file);
    }
    REG_BG1CNT = (REG_BG1CNT & ~BGCNT_PRIORITY) | 3;
    REG_BG1OFS = 0;
    REG_BG1CNT = (REG_BG1CNT & BGCNT_KEEP) | BG_TILES(7) | BG_MAP(2);
    MIi_CpuClearFast(0, G2_GetBG1CharPtr(), 0x20);
    Palette_MakeGradient(palette, TITLE_COLOUR, 0x779b);
    MIi_CpuCopyFast(palette, BG_PALETTE(2), PALETTE_SIZE);
    MIi_CpuCopyFast(gTextPalette, BG_PALETTE(0), PALETTE_SIZE);
    Text_SetLanguage(gSave.language);
    Text_InitArea(&gTextState, MAP_COLUMNS, 2);
    text = GameText_Get(scene->isWifi + TEXT_CONNECTION);
    tiles = G2_GetBG1CharPtr();
    MIi_CpuClearFast(0, tiles + TILE_SIZE, 2 * MAP_COLUMNS * TILE_SIZE);
    Text_Draw(&gTextState, text, tiles + TILE_SIZE, 128 - Text_GetWidth(text, 12) / 2, 4,
                  12);
    Text_WriteMap(&gTextState, (u16 *)G2_GetBG1ScrPtr() + MAP_AT(0, 19), 1, 2);
    REG_DISPCNT =
        (REG_DISPCNT & ~PLANES_MASK) | PLANES(PLANE_BG1 | PLANE_BG2 | PLANE_BG3 | PLANE_OBJ);
    GX_DispOn();
    gSharedState.lastMusic = gSharedState.music;
    gSharedState.music = MUSIC_CONNECT;
    Sound_PlayMusic(MUSIC_CONNECT, 1, 0, -1);
}

/* The first step: both screens, texts and friends. A duel that is over counts for the friend. */
int Ov004_InitWirelessScene(void) {
    ConnectScene *scene = &gOv004_Scene;

    MI_CpuFill8(scene, 0, sizeof(ConnectScene));
    Link_SetKind(LINK_KIND_WIRELESS);
    gOv004_Scene.fade = 16;
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, -gOv004_Scene.fade);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, -gOv004_Scene.fade);
    G2x_SetBlendAlpha_(&REG_BLDCNT, PLANE_BG0, WINDOW_0_MASK, 16, 0);
    REG_DB_BLDCNT = 0;
    REG_POWCNT1 |= LCD_SWAP;
    Screen_Reset();
    GX_SetBankForLCDC(VRAM_ALL_BANKS);
    MIi_CpuClearFast(0, ALL_VRAM, ALL_VRAM_SIZE);
    GX_DisableBankForLCDC();
    MIi_CpuClearFast(OAM_HIDDEN, MAIN_OAM, OAM_SIZE);
    MIi_CpuClearFast(OAM_HIDDEN, SUB_OAM, OAM_SIZE);
    MIi_CpuClearFast(0, BG_PALETTE(0), PALETTES_SIZE);
    MIi_CpuClearFast(0, DB_BG_PALETTE(0), PALETTES_SIZE);
    REG_DISPCNT &= ~PLANES_MASK;
    REG_DB_DISPCNT &= ~PLANES_MASK;
    REG_DISPCNT &= ~WINDOWS_MASK;
    REG_DB_DISPCNT &= ~WINDOWS_MASK;
    Text_LoadFonts(32);
    Text_LoadFontsTo(4, gOv004_FontMemory, FONT_MEMORY_SIZE);
    Text_SetLanguage(gSave.language);
    CardData_SetWork(&gOv004_Scene.cardData);
    CardData_Load(gSave.language);
    GameText_Load(gSave.language);
    GX_SetGraphicsMode(1, 0, 0);
    GX_SetBankForSubBG(VRAM_C);
    GX_SetBankForSubOBJ(VRAM_D);
    GX_SetBankForSubBGExtPltt(VRAM_H);
    GX_SetBankForSubOBJExtPltt(VRAM_I);
    GXS_SetGraphicsMode(0);
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~SPRITE_MAPPING_MASK) | SPRITE_MAPPING_1D_128K;
    Layer_SetSpriteMapping(LAYER_DB_OBJ, 2);
    {
        u32 planes = (REG_DB_DISPCNT & PLANES_MASK) >> 8;

        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(planes | PLANE_OBJ);
    }
    Ov004_LoadDialog(&gOv004_Dialog);
    GX_DispOn();
    REG_DB_DISPCNT |= DISPLAY_ON;
    Ov004_DoNothing();
    Sprite_DoNothing();
    SpriteList_Create(ENGINE_MAIN);
    SpriteList_Create(ENGINE_SUB);
    Save_ReadFriends(gOv004_Scene.friends);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, PLANE_BG2 | PLANE_BG3 | PLANE_OBJ, -16);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, 0);
    switch (Wireless_GetActivity()) {
    case LINK_DUEL:
    case LINK_MATCH:
        Ov004_OpenDialog(&gOv004_Dialog, GameText_Get(TEXT_SAVING), DIALOG_AT_ONCE);
        {
            int friend = gSharedState.opponentFriend;

            if (friend >= 0) {
                switch (gSharedState.duelResult) {
                case DUEL_WON:
                    scene->friends[friend].wins++;
                    break;
                case DUEL_LOST:
                    scene->friends[friend].losses++;
                    break;
                case DUEL_DRAWN:
                    scene->friends[friend].draws++;
                    break;
                }
                Save_WriteFriends(scene->friends);
            }
        }
        Save_Write();
        Ov004_CloseDialog(&gOv004_Dialog);
        break;
    }
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, -scene->fade);
    REG_DB_BLDCNT = 0;
    return 1;
}

/* The second step: which screen comes first, after a duel or a visit to the trunk. */
int Ov004_ChooseFirstScreen(void) {
    ConnectScene *scene = &gOv004_Scene;

    if (Wireless_IsConnected() != 0) {
        switch (Wireless_GetActivity()) {
        case LINK_SEND_RECIPE:
            scene->nextScreen = SCREEN_MENU;
            scene->step = STEP_RECIPE_CHOSEN;
            break;
        case LINK_RECEIVE_RECIPE:
            scene->nextScreen = SCREEN_MENU;
            scene->step = STEP_RECIPE_RECEIVED;
            break;
        case LINK_TRADE:
            {
                u32 count;
                int player;
                u32 i;
                DeckCards *deck = gDuelDecks;

                for (player = 0; player < PLAYERS; player++) {
                    count = deck->count;
                    scene->cardCount[player] = count;
                    for (i = 0; i < count; i++) {
                        scene->cards[player][i] = deck->cards[i];
                    }
                    deck++;
                }
                scene->nextScreen = SCREEN_TRADE;
                scene->step = STEP_TRADE_START;
                break;
            }
        case LINK_DUEL:
            scene->nextScreen = SCREEN_MENU;
            scene->step = STEP_MENU_START;
            break;
        case LINK_MATCH:
            scene->nextScreen = SCREEN_MENU;
            if (gSharedState.duelResult == 0) {
                scene->step = STEP_NEXT_DUEL_START;
            } else {
                scene->step = STEP_MENU_START;
            }
            break;
        default:
            scene->nextScreen = SCREEN_MENU;
            scene->step = STEP_MENU_START;
            break;
        }
    } else {
        if (Wireless_HasActivity() != 0) {
            scene->nextScreen = SCREEN_LIST;
            scene->step = STEP_RESTART;
            scene->transition = 0;
            Wireless_SetActivity(LINK_NOTHING);
        } else {
            scene->nextScreen = SCREEN_LIST;
            scene->step = STEP_LOOK;
        }
    }
    scene->screen = scene->nextScreen == SCREEN_LIST;
    return 1;
}

/* The third step: runs the screens, with a fade between them. */
int Ov004_RunWirelessScreens(void) {
    ConnectScene *scene = &gOv004_Scene;

    scene->isCursorHidden = 0;
    if (scene->nextScreen != scene->screen) {
        if (++scene->fade > 16) {
            scene->fade = 16;
            switch (scene->screen) {
            case SCREEN_LIST:
                Ov004_CloseConsoles();
                break;
            case SCREEN_MENU:
                Ov004_CloseMenu();
                break;
            case SCREEN_TRADE:
                Ov004_CloseTrade();
                break;
            case SCREEN_NEW_CARD:
                Ov004_CloseNewCard();
                break;
            }
            scene->screen = scene->nextScreen;
            switch (scene->screen) {
            case SCREEN_LIST:
                Ov004_OpenConsoles();
                break;
            case SCREEN_MENU:
                Ov004_OpenMenu();
                break;
            case SCREEN_TRADE:
                Ov004_OpenTrade();
                break;
            case SCREEN_NEW_CARD:
                Ov004_OpenNewCard();
                break;
            case SCREEN_DUEL:
            case SCREEN_NEXT_DUEL:
            case SCREEN_TRUNK:
            case SCREEN_RECIPE:
                return 1;
            case SCREEN_LEAVE:
                Wireless_Close();
                return 1;
            }
        }
    } else if (scene->fade > 0) {
        --scene->fade;
    }
    switch (scene->screen) {
    case SCREEN_LIST:
        if (Ov004_RunConsoles() != 0) {
            return 1;
        }
        break;
    case SCREEN_MENU:
        if (Ov004_RunMenu() != 0) {
            return 1;
        }
        break;
    case SCREEN_TRADE:
        if (Ov004_RunTrade() != 0) {
            return 1;
        }
        break;
    case SCREEN_NEW_CARD:
        if (Ov004_RunNewCard() != 0) {
            return 1;
        }
        break;
    }
    scene->frame++;
    SpriteList_Send(ENGINE_MAIN);
    SpriteList_Send(ENGINE_SUB);
    SpriteList_Clear(ENGINE_MAIN);
    SpriteList_Clear(ENGINE_SUB);
    G2x_SetBlendAlpha_(&REG_BLDCNT, PLANE_BG0, WINDOW_0_MASK, 16, 0);
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, -scene->fade);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, -scene->fade);
    return 0;
}

int Ov004_CloseUpperScreen(void) {
    Ov004_FreeSprites(&gOv004_Scene.upperSprites);
    return 1;
}

/* The last step: ends the scene and goes to the next one. */
int Ov004_EndWirelessScene(void) {
    ConnectScene *scene = &gOv004_Scene;
    int player;
    u32 i;
    DeckCards *deck;

    G2x_SetPlaneBrightness(&REG_BLDCNT, WINDOW_0_MASK, -16);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, WINDOW_0_MASK, -16);
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, 0);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, 0);
    Ov004_FreeSprites(&gOv004_Scene.sprites);
    SpriteList_Free(ENGINE_MAIN);
    SpriteList_Free(ENGINE_SUB);
    Text_FreeFonts();
    GameText_Free();
    CardData_Free();
    Memory_FreeGroups();
    switch (gOv004_Scene.screen) {
    case SCREEN_DUEL:
        if (Wireless_HasActivity()) {
            gSharedState.fieldBackground = gSharedState.random % 18;
            if (Wireless_IsParent()) {
                gSharedState.player = 0;
                gSharedState.controls[0] = 0;
                gSharedState.controls[1] = 2;
            } else {
                gSharedState.player = 1;
                gSharedState.controls[0] = 2;
                gSharedState.controls[1] = 0;
            }
            gSharedState.duelists[0] = 0;
            gSharedState.duelists[1] = 0;
            gSharedState.timedDuel = 0;
            gSharedState.timeLimit = -1;
            gSharedState.firstPlayer = 2;
            if (Wireless_GetActivity() == LINK_MATCH) {
                gSharedState.duelType = 1;
            } else {
                gSharedState.duelType = 0;
            }
            gSharedState.duelStep = 0;
            Scene_SetFunction(Duel_RunScene);
            return 0;
        }
        break;
    case SCREEN_NEXT_DUEL:
        Scene_SetFunction(Duel_RunScene);
        return 0;
    case SCREEN_RECIPE:
        if (Wireless_GetActivity() == LINK_SEND_RECIPE) {
            Overlay_Request(5, 6, Ov006_RunSendRecipeScene);
        } else {
            Overlay_Request(5, 6, Ov006_RunReceiveRecipeScene);
        }
        return 0;
    case SCREEN_TRUNK:
        deck = gDuelDecks;
        for (player = 0; player < PLAYERS; player++) {
            deck->count = scene->cardCount[player];
            for (i = 0; i < deck->count; i++) {
                deck->cards[i] = scene->cards[player][i];
            }
            deck++;
        }
        Overlay_Request(5, 6, Ov006_RunTradeListScene);
        return 0;
    }
    gSharedState.opponentFriend = -1;
    Link_SetKind(LINK_KIND_NONE);
    if (Scene_ReturnToPrevious()) {
        return 0;
    } else {
        return 1;
    }
}
