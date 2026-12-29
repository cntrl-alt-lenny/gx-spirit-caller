/* The player on the upper screen of the closet: five sprite sets on top of each other, and beside
 * them the texts. */
#include "../game/ov005_core.h"
#include "../game/ov017_core.h"

SpriteFiles gOv017_PathBuffers = {
    gOv017_NcerPath,
    gOv017_NanrPath,
    gOv017_NcgrPath,
    gOv017_NclrPath,
};

/* The texts, in tiles: of BG0 the word "Status", of BG1 the others. */
#define STATUS_TILE 0x12c
#define STATUS_COLUMNS 8
#define NAME_TILE 0x26
#define NAME_COLUMNS 16
#define DECK_TILE 0x46
#define DECK_COLUMNS 20

#define TEXT_LABELS (TEXT_NAME - 10)    /* the code counts from 10 */

/* Draws the upper screen and loads the sprites of the player, from what is saved. */
int Ov017_InitPlayer(ClosetPlayer *player) {
    int margin;
    u16 labelTile;
    GraphicsLoadRequest load;
    u16 *map;
    int i;
    int offset;
    int k;
    u16 tile;
    char *text;
    int message;
    int j;
    char *heading;
    u32 value;
    u16 *line;
    u16 colours[16];
    u16 number;

    Text_InitArea(&gTextState, STATUS_COLUMNS, 2);
    heading = GameText_Get(TEXT_STATUS);
    Text_DrawWithOutline(&gTextState, heading, G2_GetBG0CharPtr() + STATUS_TILE * TILE_SIZE, 2, 2, 12);
    tile = STATUS_TILE;
    map = G2_GetBG0ScrPtr() + MAP_AT(20, 0);
    for (j = 0; j < 2; j++) {
        for (k = 0; k < STATUS_COLUMNS; k++) {
            map[k] = tile++ | MAP_PALETTE(2);
        }
        map += MAP_COLUMNS;
    }
    Palette_MakeGradient(colours, 0, 0x7fff);
    MIi_CpuCopyFast(colours, BG_PALETTE(2), PALETTE_SIZE);

    /* The bars behind the name, the deck and the title. */
    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv017_PathNameBar, 4, 0);
    load.layer = LAYER_BG2;
    load.tileOffset = 0x6c00;
    load.useExtendedPalette = 1;
    load.paletteOffset = EXTENDED_PALETTE_SIZE;
    load.extendedSlot = 2;
    load.x = 13;
    load.y = 3;
    GraphicsLoad_Run(&load);
    load.keepTiles = 1;
    load.extendedSlot = 7;
    load.y = 8;
    GraphicsLoad_Run(&load);
    load.y = 13;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);

    /* "Name", "Deck", "Title". */
    for (i = 0; i < 3; i++) {
        switch (i) {
        case 0:
            offset = MAP_AT(15, 3);
            message = 10;
            labelTile = 2;
            break;
        case 1:
            offset = MAP_AT(15, 8);
            message = 11;
            labelTile = 14;
            break;
        case 2:
            offset = MAP_AT(15, 13);
            message = 12;
            labelTile = 26;
            break;
        }
        map = G2_GetBG1ScrPtr() + offset;
        Text_InitArea(&gTextState, 6, 2);
        text = GameText_Get(message + TEXT_LABELS);
        Text_DrawWithOutline(&gTextState, text, G2_GetBG1CharPtr() + labelTile * TILE_SIZE, 2, 3, 10);
        number = labelTile;
        for (k = 0; k < 2; k++) {
            for (j = 0; j < 6; j++) {
                map[j] = number++ | MAP_PALETTE(1);
            }
            map += MAP_COLUMNS;
        }
    }
    MIi_CpuCopyFast(gTextPalette, BG_PALETTE(0), PALETTE_SIZE);
    MIi_CpuCopyFast(gTextPalette, BG_PALETTE(3), PALETTE_SIZE);
    Palette_MakeGradient(colours, 0x3ff, 0);
    MIi_CpuCopyFast(colours, BG_PALETTE(1), PALETTE_SIZE);

    line = G2_GetBG1ScrPtr() + MAP_AT(16, 5);
    Text_SetWidthModeForLanguage(gSave.nameLanguage);
    Text_InitArea(&gTextState, NAME_COLUMNS, 2);
    Text_DrawWithOutline(&gTextState, gSave.name, G2_GetBG1CharPtr() + NAME_TILE * TILE_SIZE, 2,
        1, 12);
    tile = NAME_TILE;
    for (i = 0; i < 2; i++) {
        for (k = 0; k < NAME_COLUMNS; k++) {
            line[k] = tile++;
        }
        line += MAP_COLUMNS;
    }

    margin = 0;
    line = G2_GetBG1ScrPtr() + MAP_AT(13, 10);
    Text_SetWidthModeForLanguage(gSave.namedDeck.language);
    Text_InitArea(&gTextState, DECK_COLUMNS, 2);
    k = 144 - Text_GetWidth(gSave.namedDeck.name, 12);
    if (k >= 20) {
        margin += 20;
    } else {
        margin += k;
    }
    Text_DrawWithOutline(&gTextState, gSave.namedDeck.name,
        G2_GetBG1CharPtr() + DECK_TILE * TILE_SIZE, margin + 6, 1, 12);
    tile = DECK_TILE;
    for (i = 0; i < 2; i++) {
        for (k = 0; k < DECK_COLUMNS; k++) {
            line[k] = tile++;
        }
        line += MAP_COLUMNS;
    }

    /* Only the tiles of the window for the effect of a spirit. */
    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv017_PathMojiWaku2, 4, 0);
    load.tileOffset = 0x40;
    load.layer = LAYER_BG2;
    load.useExtendedPalette = 1;
    load.extendedSlot = 2;
    load.paletteOffset = 2 * EXTENDED_PALETTE_SIZE;
    load.map = -1;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);

    value = gSave.looks;
    gOv017_PlayerPalettes[2] = 0;
    gOv017_PlayerPalettes[1] = 0;
    gOv017_PlayerPalettes[0] = 0;
    player->hair = value & LOOKS_HAIR;
    player->face = (value & LOOKS_FACE) >> LOOKS_FACE_SHIFT;
    player->clothes = (value & LOOKS_CLOTHES) >> LOOKS_CLOTHES_SHIFT;
    player->disk = (value & LOOKS_DISK) >> LOOKS_DISK_SHIFT;
    player->title = (value & LOOKS_TITLE) >> LOOKS_TITLE_SHIFT;
    player->spirit = (value & LOOKS_SPIRIT) >> LOOKS_SPIRIT_SHIFT;

    line = G2_GetBG1ScrPtr() + MAP_AT(13, 15);
    Text_SetWidthModeForLanguage(gSave.language);
    Ov017_DrawTitle(player);
    tile = TITLE_TILE;
    for (i = 0; i < 2; i++) {
        for (k = 0; k < TITLE_COLUMNS; k++) {
            line[k] = tile++;
        }
        line += MAP_COLUMNS;
    }

    OS_SPrintf(gOv017_PathBuffers.ncer, gOv017_PathHairNcer, player->hair);
    OS_SPrintf(gOv017_PathBuffers.nanr, gOv017_PathHairNanr, player->hair);
    OS_SPrintf(gOv017_PathBuffers.ncgr, gOv017_PathHairNcgr, player->hair);
    OS_SPrintf(gOv017_PathBuffers.nclr, gOv017_PathHairNclr, player->hair);
    Sprite_DoNothing();
    Os_WaitForVBlank();
    SpriteSet_Load(&player->parts[PART_HAIR].animationBank, &player->parts[PART_HAIR].cellBank,
        player->parts[PART_HAIR].sprites, 0, 0, ENGINE_MAIN, &gOv017_PathBuffers, 1,
        EXTENDED_PALETTE_SIZE, player->parts[PART_HAIR].files);
    OS_SPrintf(gOv017_PathBuffers.ncer, gOv017_PathFaceNcer, player->face);
    OS_SPrintf(gOv017_PathBuffers.nanr, gOv017_PathFaceNanr, player->face);
    OS_SPrintf(gOv017_PathBuffers.ncgr, gOv017_PathFaceNcgr, player->face);
    OS_SPrintf(gOv017_PathBuffers.nclr, gOv017_PathFaceNclr, player->face);
    Sprite_DoNothing();
    Os_WaitForVBlank();
    SpriteSet_Load(&player->parts[PART_FACE].animationBank, &player->parts[PART_FACE].cellBank,
        player->parts[PART_FACE].sprites, FACE_PICTURE_OFFSET, PART_FACE * EXTENDED_PALETTE_SIZE,
        ENGINE_MAIN, &gOv017_PathBuffers, 1, EXTENDED_PALETTE_SIZE,
        player->parts[PART_FACE].files);
    Ov017_LoadClothes(player, &gOv017_PathBuffers);
    Ov017_LoadDisk(player, &gOv017_PathBuffers);
    Ov017_LoadSpirit(player, &gOv017_PathBuffers);

    player->x = player->targetX = PLAYER_X;
    player->y = 96;
    player->spiritX = player->spiritTargetX = SPIRIT_X;
    player->spiritY = 64;
    value = (REG_DISPCNT & PLANES_MASK) >> 8;
    REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK)
        | PLANES(value | PLANE_BG0 | PLANE_BG1 | PLANE_BG2 | PLANE_OBJ);
    VBlank_SetCallback(Ov017_SendPlayerPalettes);
    return 1;
}

/* Saves what the player wears now and frees the sprites. */
int Ov017_SaveLooksAndFreePlayerGraphics(ClosetPlayer *player) {
    u32 looks;
    FigureSprites *part;
    int i;

    looks = 0;
    looks |= player->hair & 31;
    looks |= (player->face & 31) << LOOKS_FACE_SHIFT;
    looks |= (player->clothes & 31) << LOOKS_CLOTHES_SHIFT;
    looks |= (player->disk & 31) << LOOKS_DISK_SHIFT;
    looks |= (player->spirit & 31) << LOOKS_SPIRIT_SHIFT;
    looks |= ((u32)player->title & 63) << LOOKS_TITLE_SHIFT;
    gSave.looks = looks;

    part = player->parts;
    for (i = 0; i < PARTS; i++, part++) {
        if (part->files[0]) {
            SpriteSet_Free(part->animationBank, part->sprites, part->files);
            part->files[1] = 0;
            part->files[0] = 0;
        }
    }
    VBlank_ClearCallback();
    for (i = 0; i < 3; i++) {
        if (gOv017_PlayerPalettes[i]) {
            Memory_FreeBlock(gOv017_PlayerPalettes[i]);
        }
    }
    return 1;
}

/* Moves the player and the spirit to their targets and adds their sprites. What has changed is
 * hidden for this frame, and Ov017_UpdatePlayer loads it in the next one. */
int Ov017_AddPlayerSprites(ClosetPlayer *player) {
    int position[2];
    int distance = 0;
    int x, y;

    if (player->x == player->targetX) {
        player->step = 0;
    } else {
        distance = player->targetX - player->x;
        player->step++;
    }
    x = player->x + distance * player->step / MOVE_STEPS;
    y = player->y;
    position[0] = FX(x);
    position[1] = FX(y);
    if (!(player->changed & CHANGED_CLOTHES)) {
        /* The hair has two cells, one in front of everything and one behind. */
        SpriteList_AddCell(ENGINE_MAIN, player->parts[PART_HAIR].sprites[0]->cell, position, 0, 0, 0, 0,
            3, 0, 0, 0, 0);
        SpriteList_AddCell(ENGINE_MAIN, player->parts[PART_HAIR].sprites[0]->cell + CELL_SIZE, position,
            0, 0, 0, 4, 3, 0, 0, 0, 0);
        SpriteList_AddCell(ENGINE_MAIN, player->parts[PART_FACE].sprites[0]->cell, position, 0, 0, 0, 1,
            3, FACE_PICTURE_OFFSET, PART_FACE * EXTENDED_PALETTE_SIZE, 0, 0);
        SpriteList_AddCell(ENGINE_MAIN, player->parts[PART_CLOTHES].sprites[0]->cell, position, 0, 0, 0,
            3, 3, CLOTHES_PICTURE_OFFSET, PART_CLOTHES * EXTENDED_PALETTE_SIZE, 0, 0);
        if (!(player->changed & CHANGED_DISK) && !HIDES_DISK(player->clothes)) {
            SpriteList_AddCell(ENGINE_MAIN, player->parts[PART_DISK].sprites[0]->cell, position, 0, 0,
                0, 2, 3, DISK_PICTURE_OFFSET, PART_DISK * EXTENDED_PALETTE_SIZE, 0, 0);
        }
    }
    if (x == player->targetX) {
        player->x = player->targetX;
    }

    distance = 0;
    if (player->spiritX == player->spiritTargetX) {
        player->spiritStep = 0;
    } else {
        distance = player->spiritTargetX - player->spiritX;
        player->spiritStep++;
    }
    x = player->spiritX + distance * player->spiritStep / MOVE_STEPS;
    y = player->spiritY;
    {
        int phase = (gSharedState.frame >> 3) & 7;
        PortraitOffsets offsets = *(const PortraitOffsets *)gOv017_FloatOffsets;

        y += offsets.y[phase];
        position[0] = FX(x);
        position[1] = FX(y);
        if (!(player->changed & CHANGED_SPIRIT) && player->spirit != 0) {
            SpriteList_AddCell(ENGINE_MAIN, player->parts[PART_SPIRIT].sprites[0]->cell, position, 0, 0,
                0, 5, 3, SPIRIT_PICTURE_OFFSET, PART_SPIRIT * EXTENDED_PALETTE_SIZE, 0, 0);
        }
    }
    if (x == player->spiritTargetX) {
        player->spiritX = player->spiritTargetX;
    }
    player->toLoad = player->changed;
    player->changed = 0;
    return 1;
}

/* Draws a new title, or loads what has changed in the last frame. */
int Ov017_UpdatePlayer(ClosetPlayer *player) {
    if (player->changed & CHANGED_TITLE) {
        Ov017_DrawTitle(player);
    } else {
        if (player->toLoad & CHANGED_CLOTHES) {
            Ov017_LoadClothes(player, &gOv017_PathBuffers);
        }
        if (player->toLoad & CHANGED_DISK) {
            Ov017_LoadDisk(player, &gOv017_PathBuffers);
        }
        if (player->toLoad & CHANGED_SPIRIT) {
            Ov017_LoadSpirit(player, &gOv017_PathBuffers);
        }
    }
    return 1;
}
