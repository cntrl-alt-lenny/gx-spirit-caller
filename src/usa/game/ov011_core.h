/* game/ov011_core.h: overlay 11, the map of the island.
 *
 * The lower screen has two views. VIEW_ISLAND shows Duel Academy Island with its five areas; the
 * player chooses one and walks there. VIEW_AREA shows one area, larger than the screen, with the
 * figure of the player, the buildings, the duelists and the events of the story. Duelists are
 * hidden until the player searches near them; a ring and an arrow (the radar) show how near.
 * Walking takes time of the day, which the bar on the upper screen shows.
 *
 * What happens when the player arrives is a script of overlay 0: a duelist talks, a story goes
 * on. Then the map goes on, or the next scene starts. The scene runs on top of overlay 0, which
 * has the window, the menus, the scripts and the fades.
 *
 * The files are in /map. The table of scenes in main (gSceneTable) has it twice: as "map" (in
 * Japanese) and as "script", which opens the map only for a script. */
#ifndef GAME_OV011_CORE_H_
#define GAME_OV011_CORE_H_

#include "../game/system_calls.h"
#include "../game/graphics_file.h"
#include "../game/duelist.h"
#include "../game/cell_animation.h"
#include "../game/card_files.h"
#include "ov000_route.h"
#include "ov000_story.h"
#include <nnsys/g2d.h>

/* Texts of the game. */
enum {
    TEXT_SPOT_NAMES = 0x4af,        /* + spotTexts + the number of the spot */
    TEXT_PLACE_NAMES,               /* + spotTexts + placeTexts + the place */
    TEXT_SELECT_AREA,
    TEXT_CURRENT_LOCATION,          /* not used here */
    TEXT_TOUCH_AN_AREA,             /* "Touch the area you want to move to." */
    TEXT_WHAT_WILL_YOU_DO,
    TEXT_ENTER_OR_NOT,              /* "Enter\nGo to another location" */
    TEXT_AREAS = 0x4b9,             /* + AREA_ */
    TEXT_DUELIST_MENU = 0x51e,
    TEXT_PDA_MENU
};
#define TEXT_MENU_CHOICES 4         /* from the heading of these two to the choices */

/* The areas; 0 is the whole island or none. */
enum { AREA_CENTRE = 1, AREA_WEST, AREA_SOUTH, AREA_EAST, AREA_NORTH };
#define AREAS 5

/* The places of the map: buildings that the player can enter. */
enum {
    PLACE_DUEL_ACADEMY = 1, PLACE_BLUE_DORM, PLACE_RED_DORM, PLACE_POWER_PLANT, PLACE_LIGHT_HOUSE,
    PLACE_GIRLS_DORM, PLACE_YELLOW_DORM, PLACE_OLD_CASTLE, PLACE_HOT_SPRINGS, PLACE_COLISEUM,
    PLACE_SPIRIT_GATES, PLACE_HAUNTED_DORM, PLACE_DRIED_WELL
};
#define AREA_PLACES 8               /* at most in an area */
/* Main counts the places together with others: a place of the map there is PLACE_ + this. */
#define PLACE_NUMBER 0x65

/* The people in an area. Slot 0 is the player; duelists come next, then the duelists who are inside
 * a place and the events. Slots from PLACE_SLOT on are not people but the places of the area. */
#define PEOPLE 10
#define PLACE_SLOT 0x11
#define FIRST_PLACE_SLOT 0x10       /* the code tests for this one */
enum { SLOT_DUELIST, SLOT_PLACE, SLOT_EVENT, SLOT_DUELIST_INSIDE };
#define DUELISTS 0x60
#define DUELIST_EVENT 0x65          /* MapPerson.duelist of an event */
#define DUELIST_INSIDE 0x10         /* DuelistState.area: from here on in a place */

enum { VIEW_ISLAND, VIEW_AREA };    /* MapWork.view */

/* MapWork.phase */
enum { PHASE_ARRIVAL, PHASE_CHOOSING };

/* MapWork.step. The steps 1 to 5 change the view, in both phases. */
enum {
    STEP_READY,                     /* PHASE_CHOOSING: the player chooses */
    STEP_WALK_TO_AREA,
    STEP_ZOOM_IN,
    STEP_SHOW_AREA,
    STEP_LEAVE_AREA,
    STEP_ZOOM_OUT,
    STEP_CONFIRMED,                 /* PHASE_CHOOSING: something was chosen */
    STEP_WALK,
    STEP_MENU,
    STEP_ENTER = 10,
    STEP_AFTER_SCRIPT,
    STEP_LEAVE_MAP,
    STEP_FADE_OUT,
    STEP_SCRIPT = 20,               /* PHASE_ARRIVAL: a script runs */
    STEP_SCRIPT_FADE_OUT,
    STEP_GO_TO_GOAL
};

/* MapWork.scriptStep */
enum {
    SCRIPT_STEP_NONE, SCRIPT_STEP_START, SCRIPT_STEP_RUN, SCRIPT_STEP_HIDE, SCRIPT_STEP_WAIT,
    SCRIPT_STEP_SHOW, SCRIPT_STEP_END
};
/* MapWork.scriptKind */
enum { SCRIPT_NONE, SCRIPT_STORY, SCRIPT_MEETING };

/* MapWork.goalStep: the walk to a goal without the player */
enum {
    GOAL_NONE, GOAL_LEAVE_AREA, GOAL_WALK_TO_AREA, GOAL_WAIT_FOR_ISLAND, GOAL_CHOOSE_AREA,
    GOAL_CROSS_ISLAND, GOAL_WAIT_FOR_AREA, GOAL_WALK
};
/* A goal is a duelist, a place (from 0x66 on, as in main) or one of four points. */
#define GOAL_PLACES 102
#define GOAL_POINTS 125

/* MapWork.signal: what the radar shows; also the animation of its ring */
enum { SIGNAL_NONE, SIGNAL_WEAK, SIGNAL_STRONG, SIGNAL_FOUND };
/* the distances for them, in pixels */
#define WEAK_DISTANCE 100
#define STRONG_DISTANCE 50
#define FOUND_DISTANCE 25
#define SEARCH_FRAMES 30            /* until a duelist appears */

/* MapWork.highlightPhase: the chosen spot blinks */
enum { HIGHLIGHT_OFF, HIGHLIGHT_START, HIGHLIGHT_BLINK, HIGHLIGHT_END };

/* The buttons at the bottom, and the one that leads back to the island. The PDA and the disk open
 * a menu; the dorm takes the player home to the room. */
enum { BUTTON_WALK, BUTTON_PDA, BUTTON_DORM, BUTTON_DISK, BUTTON_BACK };
#define BUTTONS 5
/* The animations of SitaMapButton: 0 to 4 are the buttons, then two frames for a chosen one. */
#define ANIMATION_CHOSEN_BUTTON 5
/* What the menus of the PDA and the disk return as SharedState.result, and the other scenes. */
enum {
    RESULT_DUELIST_MENU = 2, RESULT_PDA_MENU = 5, RESULT_ACADEMY = 0x15, RESULT_ROOM = 0x17
};

/* The animations of HitoObj; the first two are MapPerson.figure. */
enum { FIGURE_PLAYER, FIGURE_DUELIST, FIGURE_SHADOW, FIGURE_APPEARS };
#define ANIMATION_ARROW 4           /* of Radar_Obj */
/* The animations of Nisi_Obj after those of the three places. */
enum { ANIMATION_SHIP_1 = 7, ANIMATION_SHIP_2 = 6 };
/* The animations of the objects of the Ov000 bar on the upper screen. */
enum { ANIMATION_BAR_START = 0, ANIMATION_BAR_END = 5, ANIMATION_BAR = 6 };
#define FRAME_RUNNING -1            /* the animation runs */

/* Pictures of the upper screen, /BustupBG/b_bg*; named after the spots that have them. */
enum {
    PICTURE_ROCKS = 0x15,
    PICTURE_COAST = 0x20,
    PICTURE_PATH,
    PICTURE_FOREST,
    PICTURE_VOLCANO = 0x2b,
    PICTURE_BEACH = 0x2f,
    PICTURE_LAKE,
    PICTURE_HARBOUR = 0x32,
    PICTURE_HARBOUR_SHIP_2 = 0x39,
    PICTURE_HARBOUR_SHIP_1 = 0x41,
    PICTURE_ISLAND,
    PICTURE_LIGHT_HOUSE = 0x44
};
enum { DAY, EVENING, NIGHT };   /* the parts of the day of SysWork_GetPartOfDay */
#define CURRENT_PART -1             /* for Ov011_ShowPictureAt */
#define TIME_END_OF_DAY 255

enum {
    SOUND_APPEAR = 0x47,            /* MAP_SEARCH in the sound data */
    SOUND_SEARCH = 0x86,
    SOUND_BEACH_WAVES = 0xa0,
    SOUND_WAVES = 0xb0,
    SOUND_FOREST = 0xcb,
    SOUND_VOLCANO = 0xcc
};

/* Layers of the lower screen. While the island is shown, BG3 has the highlight of the area; in an
 * area BG0 has that of the spot. */
#define HIGHLIGHT_PLANES (PLANE_BG0 | PLANE_BG3)

#define SCREEN_WIDTH 256
#define SCREEN_HEIGHT 192
#define HALF_WIDTH FX(SCREEN_WIDTH / 2)
#define HALF_HEIGHT FX(SCREEN_HEIGHT / 2)
#define NORTH_LIMIT 232             /* above this the North is closed at first */

/* The walk grid has 32 x 32 tiles of 16 pixels. */
#define GRID_TILES 32
#define TILE_CENTRE(n) (((n) << 4) + 8)

typedef struct {
    short x, y;
} MapPoint;                         /* pixels */
typedef struct {
    u16 x, y;
} PixelPoint;

/* What kind of ground each tile of the area has, and which kinds the player cannot walk on. */
typedef struct {
    u32 colour : 4, : 28;
} GridTile;
typedef struct WalkGrid {
    GridTile *tiles;
    int count, capacity;
    u32 blocked : 16;               /* a bit for each colour */
    u32 width : 16;
    u32 height : 16, : 16;
#ifdef __cplusplus
    WalkGrid() : tiles(0) {}
    ~WalkGrid() {                   /* twice, as the original does */
        freeTiles();
        freeTiles();
    }
    void freeTiles() {
        if (tiles) {
            Memory_FreeBlock(tiles);
            tiles = 0;
        }
    }
#endif
} WalkGrid;                         /* 0x14 bytes */
extern WalkGrid gOv011_WalkGrid;

/* Somebody on the map. */
typedef void (*SpriteAdder)(int animation, int frame, int priority, int order, int *position,
    int mode, int affine, void *matrix);
typedef struct MapPerson {
    int x, y;
    u32 kind : 2;                   /* 0x08: SLOT_ */
    u32 place : 8;                  /* SLOT_DUELIST_INSIDE: PLACE_ */
    u32 blink : 1;                  /* the shadow is drawn in every other frame */
    u32 duelist : 8;
    u32 figure : 8, : 5;            /* FIGURE_ */
    u32 event : 8, : 24;            /* SLOT_EVENT: its number in main */
    u32 iconTiles, iconPalette;     /* 0x10: offsets in the memory for sprites */
    u32 order : 5;                  /* 0x18: of the sprites */
    u32 used : 1;
    u32 shown : 1;
    u32 present : 1;
    u32 found : 1;
    u32 newIcon : 1;                /* the picture has to be loaded */
    u32 appearing : 2;              /* 1: starts to appear, 2: appears, 0: is there */
    u32 : 20;
    SpriteAdder addFigure, addEvent;
    int unk24;
} MapPerson;                        /* 0x28 bytes */
typedef struct {
    MapPerson people[PEOPLE];
    char pad190[0xc];
    u32 count : 8;                  /* 0x19c */
    u32 paletteLoaded : 1, : 23;    /* of the icons */
} People;                           /* 0x1a0 bytes */
extern People gOv011_People;
/* Members of the first person that have addresses of their own; the next is PERSON_WORDS on. */
#define PERSON_WORDS (sizeof(MapPerson) / 4)
extern int gOv011_PeopleY[];
extern u32 gOv011_PeopleIconTiles[], gOv011_PeopleIconPalettes[];

/* ScriptWork.flags */
#define SCRIPT_FLAGS_NO_WINDOW 0x3e000      /* with one of these the window stays closed */

typedef struct {
    char pad000[0x70];
    Allocator allocator;            /* 0x070 */
    AnimationBank *weekdayAnimations;       /* 0x080 */
    CellBank *weekdayCells;
    CellAnimation *weekdaySprites[7];
    void *weekdayLoaded[2];         /* 0x0a4 */
    AnimationBank *personAnimations;        /* 0x0ac */
    AnimationBank *buttonAnimations;
    AnimationBank *radarAnimations;
    AnimationBank *eventAnimations;
    AnimationBank *placeAnimations;
    CellBank *personCells;          /* 0x0c0 */
    CellBank *buttonCells;
    CellBank *radarCells;
    CellBank *eventCells;
    CellBank *placeCells;
    CellAnimation *personSprites[4];        /* 0x0d4: FIGURE_ */
    CellAnimation *buttonSprites[8];
    CellAnimation *radarSprites[5];         /* 0x104: SIGNAL_, ANIMATION_ARROW */
    CellAnimation *placeSprites[8];         /* for each place the building and its outline */
    CellAnimation *eventSprites[1];
    void *personLoaded[2];          /* 0x13c */
    void *buttonLoaded[2];
    void *radarLoaded[2];
    void *eventLoaded[2];
    void *placeLoaded[2];
    Ov000Button buttons[BUTTONS];   /* 0x164 */
    Ov000Button *buttonList[BUTTONS];
    ScriptWork script;              /* 0x1dc: a copy */
    Vec3 scroll;                    /* 0x1fc: the point at the top left of the screen */
    Vec3 islandScroll;              /* 0x208: kept while an area is shown */
    CurvePath *path;               /* 0x214: where the player walks */
    int pathTime;                   /* 0x218: from 0 to 0x1000 */
    int playerX, playerY;
    int scrollDistanceX, scrollDistanceY;   /* 0x224: while the screen follows by itself */
    int pathLength;
    int targetX, targetY;           /* 0x230: what the player looks at or searches */
    int keyScrollX, keyScrollY;     /* 0x238: the speed of the target while a key is held */
    u32 signal : 3;                 /* 0x240: SIGNAL_ */
    u32 shownSignal : 3;
    u32 searchSound : 1, : 25;      /* it plays */
    int unk244;
    u32 targetAngle : 16, arrowAngle : 16;  /* 0x248 */
    int unk24c;
    int arrowSpeed;
    int unk254;
    u32 targetDistance : 10;        /* 0x258: pixels */
    u32 targetSlot : 8, shownSlot : 8;
    u32 keyTimerX : 6;              /* the target runs on after a key, for 10 frames */
    u32 keyTimerY : 6;              /* 0x25c */
    u32 targetMoved : 1;
    u32 searchTimer : 8;            /* up to SEARCH_FRAMES */
    u32 pathSlot : 8, : 9;          /* the player walks there */
    u32 : 16;                       /* 0x260 */
    u32 partOfDay : 4;              /* for the picture at the end of the walk */
    u32 confirmed : 1, : 11;        /* the player has chosen; no input */
    int view;                       /* 0x264: VIEW_ */
    u32 menuButton : 4;             /* 0x268: chosen with the keys, from 1; 0: the map has them */
    u32 busy : 1;
    u32 area : 4;                   /* AREA_: the chosen one */
    u32 playerArea : 4;             /* where the player is */
    u32 spot : 4, : 15;             /* the chosen one, from 1 */
    s32 fade : 16;                  /* 0x26c: of the highlight */
    u32 : 1;
    u32 openPlaces : 8, : 7;        /* a bit for each place of the area */
    u32 touchedPlace : 8;           /* 0x270: its colour; 0: none */
    u32 shownPlace : 8;
    u32 helpShown : 1;              /* the window has a text that has to go first */
    u32 hasPath : 1;
    u32 walking : 2;                /* WALK_ */
    u32 playerScrollTimer : 8;      /* the screen moves to the player */
    u32 freeScroll : 1, : 3;        /* the screen does not follow the target */
    u32 targetScrollTimer : 8;      /* 0x274: the screen moves to the target */
    u32 enterPlace : 1;             /* no script: the place has a scene of its own */
    u32 phase : 4;                  /* PHASE_ */
    u32 step : 8;                   /* STEP_ */
    u32 scriptStep : 8, : 3;        /* SCRIPT_STEP_ */
    u32 scriptKind : 4;             /* 0x278: SCRIPT_ */
    u32 storyFollows : 1, : 27;     /* another script of the story comes next */
    int unk27c;
    u32 highlight : 8;              /* 0x280: the shown area or spot */
    u32 newHighlight : 1;           /* it is fading in */
    u32 updateChoice : 1;           /* once, without the pen */
    u32 unk280 : 1, : 7;            /* only set to 0 */
    u32 highlightPhase : 4;         /* HIGHLIGHT_ */
    u32 scriptScene : 1;            /* Ov011_RunScriptScene */
    u32 leaveDelay : 8, : 1;
    s32 goalStep : 8;               /* 0x284: GOAL_ */
    u32 goalArea : 4;
    u32 goal : 8;
    u32 goalDuelist : 8;            /* from SharedState.goalDuelist */
    u32 goalStarted : 1, : 3;
    int viewTimer;                  /* 0x288: up to 512, while the view changes */
    u8 *hitMapTiles;                /* 0x28c */
    u8 *hitMap;
    void *hitMapFile;
    void *highlightFile;            /* 0x298: for the next vertical blank */
    u32 hitMapEntrySize : 3, : 29;  /* bytes */
    RouteFinder *pathFinder;        /* 0x2a0 */
    char pad2a4[0x380];
} MapWork;                          /* 0x624 bytes */
enum { WALK_NOT, WALK_NOW, WALK_ARRIVED };  /* MapWork.walking */
#define PATH_END 0x1000             /* MapWork.pathTime */

/* One object with two addresses: the code uses that of the whole and that of its second member, and
 * for some more members their own. They have to stay as they are to match. */
typedef struct {
    CardFiles gameText;               /* the loaded texts of the game */
    MapWork work;                   /* 0x3c */
} MapScene;
extern MapScene gOv011_MapScene;
extern MapWork gOv011_Map;
extern Allocator gOv011_Allocator;
extern AnimationBank *gOv011_WeekdayAnimations, *gOv011_PersonAnimations;
extern AnimationBank *gOv011_ButtonAnimations, *gOv011_RadarAnimations, *gOv011_EventAnimations;
extern CellBank *gOv011_WeekdayCells, *gOv011_PersonCells;
extern CellBank *gOv011_ButtonCells, *gOv011_RadarCells, *gOv011_EventCells;
extern CellAnimation *gOv011_WeekdaySprites[7], *gOv011_PersonSprites[4];
extern CellAnimation *gOv011_ButtonSprites[8], *gOv011_RadarSprites[5];
extern CellAnimation *gOv011_PlaceSprites[8], *gOv011_EventSprites[1];
extern void *gOv011_WeekdayLoaded[2], *gOv011_PersonLoaded[2];
extern void *gOv011_ButtonLoaded[2], *gOv011_RadarLoaded[2], *gOv011_EventLoaded[2];
extern Ov000Button gOv011_Buttons[];
extern ScriptWork gOv011_Script;
extern Point gOv011_Target;

/* The places of an area. */
typedef struct {
    u8 count;
    u8 places[AREA_PLACES + 1];     /* PLACE_ */
    PixelPoint positions[AREA_PLACES];      /* 0x0a: where the picture of the building goes */
    PixelPoint centres[AREA_PLACES];        /* 0x2a: where the radar points; near the first */
    u8 colours[AREA_PLACES];        /* 0x4a: in the hit map */
    PixelPoint entrances[AREA_PLACES];      /* 0x52 */
} MapArea;                          /* 0x72 bytes */
extern const MapArea gOv011_Areas[AREAS];
/* The same table, but counted from AREA_CENTRE = 1, and its members by themselves. The code uses
 * all these addresses. */
extern const MapArea gOv011_AreasFrom1[];
extern const u8 gOv011_AreaPlaces[][sizeof(MapArea)];               /* counted from 1 */
extern const u16 gOv011_PlaceX[], gOv011_PlaceY[];                  /* centres */
extern const u8 gOv011_PlaceColours[];
#define PLACE_X(area, index) \
    (((const u16 (*)[sizeof(MapArea) / 2])gOv011_PlaceX)[area][(index) * 2])
#define PLACE_Y(area, index) \
    (((const u16 (*)[sizeof(MapArea) / 2])gOv011_PlaceY)[area][(index) * 2])
#define PLACE_COLOUR(area, index) \
    (((const u8 (*)[sizeof(MapArea)])gOv011_PlaceColours)[area][index])
/* Not one object but three: the last four entries of gOv011_Areas and two tables of their own. They
 * share a struct only because the compiler sorts the constants of a file by size and would put the
 * two small tables first. */
typedef struct {
    MapArea areas[AREAS - 1];       /* West, South, East and North */
    u8 spotTexts[8];                /* where the names of the spots start in the texts, by area */
    u8 placeTexts[8];               /* what the names of the places add to spotTexts, by area */
} MapAreaTail;
extern const MapAreaTail gOv011_MapAreaTail;

/* More about the areas. Most tables start at AREA_CENTRE. */
/* {width, height} for the island and the areas, in tiles of 8 pixels. The code uses the addresses
 * of the first width and of the first height, so the table is cut between them. These are structs
 * because the compiler would align arrays to 4 bytes. */
typedef struct {
    u8 width;
} FirstWidth;
typedef struct {
    u8 height;
    u8 areas[AREAS][2];
} OtherSizes;
extern const FirstWidth gOv011_AreaWidths;
extern const OtherSizes gOv011_AreaHeights;
#define AREA_WIDTH(area) ((const u8 *)&gOv011_AreaWidths)[(area) * 2]
#define AREA_HEIGHT(area) ((const u8 *)&gOv011_AreaHeights)[(area) * 2]
typedef struct {
    u8 centres[AREAS][2];
} ZoomCentres;
extern const ZoomCentres gOv011_ZoomCentres;
extern const MapPoint gOv011_AreaEntrances[AREAS];      /* pixels: from the island */
extern const MapPoint gOv011_IslandPositions[AREAS];    /* pixels: of the areas */
typedef struct {
    u8 next[AREAS][4];              /* AREA_ */
} NextAreas;
enum { NEXT_UP, NEXT_DOWN, NEXT_RIGHT, NEXT_LEFT };
extern const NextAreas gOv011_NextAreas;
extern const int gOv011_AreaDistances[AREAS][AREAS];        /* 12 fraction bits, pixels */
#define ROUTE_SECTIONS 5
typedef struct {
    /* from, to: see gOv011_RouteSections */
    signed char sections[AREAS][AREAS][ROUTE_SECTIONS];
} AreaRoutes;
extern const AreaRoutes gOv011_AreaRoutes;
extern const MapPoint gOv011_RouteSections[][6];    /* pixels; x = -1 ends one */
extern const u8 gOv011_FirstPlaces[];       /* PLACE_ */

/* Pictures of places and spots for the upper screen. */
typedef struct {
    u8 pictures[1 + AREAS][AREA_PLACES];    /* by area; the first row is not used */
    Vec3 cameraPoints[4];           /* 0x30: a guess, not used here */
    char *unused[14];               /* 0x60: a 3D model with its animations, and an empty path */
} PlacePictures;                    /* 0x98 bytes */
extern const PlacePictures gOv011_PlacePictures;
extern const u8 gOv011_PlacePicturesFrom1[][AREA_PLACES];   /* map locations */
#define PLACE_PICTURE(area, index) gOv011_PlacePictures.pictures[area][index]
#define AREA_SPOTS 16
extern const u8 gOv011_SpotPictures[AREAS][AREA_SPOTS];
/* The same with the area and the spot counted from 1. Without the - 0x11 in one piece the code
 * differs. */
#define SPOT_PICTURE(area, spot) \
    ((const u8 (*)[AREA_SPOTS])((const u8 *)gOv011_SpotPictures - 0x11))[area][spot]

/* The places of the map: their area and the number there, both from 1. */
typedef struct {
    signed char area, number;
} PlaceEntry;
extern const PlaceEntry gOv011_PlaceList[];
typedef struct {
    signed char area, spot;
    short x, y;                       /* pixels */
} GoalPoint;
extern const GoalPoint gOv011_GoalPoints[4];
/* Duel fields; see Ov011_AddPartOfDay. */
#define AREA_FIELDS 10
extern const u8 gOv011_PlaceFields[], gOv011_SpotFields[][AREA_FIELDS];
#define FIELD_LIGHT_HOUSE 0x2d      /* also that of the second ship, while that is there */

/* The buttons */
typedef struct {
    u8 animation, frame;
} ButtonLook;
extern const ButtonLook gOv011_ButtonLooks[BUTTONS];
extern const PixelPoint gOv011_ButtonPositions[BUTTONS], gOv011_ButtonSizes[BUTTONS];

/* Files */
enum { FILES_PERSON, FILES_BUTTON, FILES_RADAR, FILES_EVENT };
typedef struct {
    SpriteFiles files[4];           /* FILES_ */
} MapFiles;
extern const MapFiles gOv011_MapFiles;
extern const SpriteFiles gOv011_WeekdayFiles;
extern const SpriteFiles gOv011_PlaceFiles[];       /* by area; the last is gOv011_NorthFiles */
extern const SpriteFiles gOv011_NorthFiles;
#define SPOT_PICTURES_AT_0 ((const u8 (*)[AREA_SPOTS])&gOv011_NorthFiles)   /* from area 1 */

/* The tables of paths lie one behind the other, and the code reaches some from others. */
extern char *gOv011_AreaPaths[];            /* the island with one area lighter */
extern SceneStep gOv011_MapSteps[];
extern char *gOv011_BackgroundPaths[];      /* the island, then the areas */
extern char *gOv011_HitMapPaths[];          /* the same */
extern char *gOv011_SpotPathsFrom1[];       /* an area with one spot lighter; both from 1 */
#define SPOT_PATH(area, spot) (((char *(*)[10])gOv011_SpotPathsFrom1)[area][(spot) - 1])
typedef struct {
    char *walkMaps[1 + AREAS];      /* the first is not used */
    char *spots[AREAS][10];
} WalkMapPaths;
extern WalkMapPaths gOv011_WalkMapPaths;
#define ISLAND_BACKGROUND_PATH gOv011_AreaPaths[10]     /* gOv011_BackgroundPaths[0] */
#define ISLAND_HIT_MAP_PATH gOv011_AreaPaths[16]        /* gOv011_HitMapPaths[0] */
extern char gOv011_PathFaceIcon[];          /* "FaceIcon/Face%03d.LZ5bg", by duelist */
extern char gOv011_PathNoPerson[];          /* a script: nobody is here */

/* The steps of the scene, in order. */
extern int Ov011_InitMap(void);
extern int Ov011_StartMap(void);
extern int Ov011_UpdateMap(void);
extern int Ov011_FinishMap(void);

/* The window, the pen and sounds */
extern void Ov011_ShowWindow(void);
extern void Ov011_HideWindow(void);
extern void Ov011_ResetWindow(void);
extern int Ov011_IsPenLifted(void);
extern int Ov011_IsPenDown(void);
extern void Ov011_StopAmbientLoop(void);
extern void Ov011_PlayAmbientLoop(int sound);
extern void Ov011_UpdateAmbience(int view);
extern void Ov011_StartMusic(void);
extern int Ov011_GetBarY(void);
extern void Ov011_OnVBlank(void);

/* The hit map and the highlight of the chosen area or spot */
extern void Ov011_LoadHitMap(void);
extern void Ov011_FreeHitMap(void);
extern int Ov011_GetHitMapColour(int x, int y);
extern int Ov011_GetTouchedSpot(void);
extern void Ov011_HideHighlight(void);
extern void Ov011_ZoomIntoArea(int viewTimer);
extern void Ov011_StartHighlight(void);
extern void Ov011_EndHighlight(void);
extern u32 Ov011_GetHighlightPhase(void);
extern void Ov011_StopHighlight(void);
extern u32 Ov011_GetSpot(void);
extern u32 Ov011_HasNewHighlight(void);
extern void Ov011_FadeHighlight(void);

/* The choice, its text and its pictures */
extern void Ov011_ShowChoiceText(void);
extern void Ov011_ShowPictureAt(int partOfDay, int atOnce);
extern void Ov011_FindPathToSlot(int slot);
extern void Ov011_ChooseSpot(int atTarget);
extern void Ov011_UpdateChoice(void);
extern void Ov011_LoadHighlight(void);
extern void Ov011_LoadBackground(int view);
extern void Ov011_ShowHelpText(void);

/* The radar */
extern void Ov011_AddRadarSprites(int animation, int frame, int priority, int order,
    int *position, int mode, int *matrix);
extern void Ov011_SetTarget(int x, int y);
extern void Ov011_UpdateRadar(void);
extern void Ov011_DrawRadar(void);

/* Sprites, buttons, the bar with the time and the weekday */
extern void Ov011_RestartPersonAnimation(int animation);
extern int Ov011_IsPersonAnimationOver(int animation);
extern void Ov011_AddPersonSprites(int animation, int frame, int priority, int order,
    int *position, int mode, int affine, void *matrix);
extern void Ov011_AnimatePeople(void);
extern void Ov011_AddEventSprites(int animation, int frame, int priority, int order,
    int *position, int mode, int affine, void *matrix);
extern void Ov011_AnimateEvents(void);
extern Ov000Button *Ov011_GetTouchedButton(void);
extern void Ov011_ResetButtons(void);
extern int Ov011_DrawButton(Ov000Button *button);
extern void Ov011_SetButtonActiveAndShown(int button, int activeAndShown);
extern void Ov011_UpdateButtons(void);
extern int Ov011_GetWalkingTime(int distance, int view);
extern int Ov011_GetPathTime(void);
extern void Ov011_SpendPathTime(void);
extern void Ov011_UpdateTimeBar(void);
extern void Ov011_DrawWeekday(void);

/* Scrolling */
extern void Ov011_ScrollBackgrounds(void);
extern void Ov011_KeepIslandScroll(void);
extern void Ov011_LimitScroll(void);
extern int Ov011_SnapTargetToSlot(void);
extern void Ov011_UpdateScroll(void);
extern void Ov011_ScrollToTarget(void);
extern void Ov011_CentreOnTarget(void);
extern void Ov011_ScrollToPlayer(void);
extern void Ov011_CentreOnPlayer(void);

/* The places */
extern void Ov011_LoadPlaceSprites(int area);
extern void Ov011_AddPlaceSprites(int animation, int frame, int priority, int order,
    int *position, int mode, int affine, void *matrix);
extern void Ov011_FindOpenPlaces(int area);
extern int Ov011_FindPlaceByColour(int colour);
extern int Ov011_FindPlaceByNumber(int number);
extern int Ov011_GetPlaceTarget(int number, int *x, int *y);
extern void Ov011_UpdatePlaces(void);

/* The path */
extern void Ov011_PrepareWalkGrid(void);
extern int Ov011_GetPathLength(void);
extern int Ov011_GetAreaDistance(int from, int to);
extern int Ov011_MeasurePath(void);
extern void Ov011_FindPathToArea(int area);
extern void Ov011_FindPathToPoint(int *point);
extern u32 Ov011_HasPath(void);
extern void Ov011_ClearPath(void);

/* Who is where */
extern int Ov011_FindDuelistToTalkToInPlace(int place);
extern void Ov011_SetDuelistTalkedHere(int duelist, int talkedHere);

/* The view, the input and the walk */
extern void Ov011_ChangeView(int view, int keepPlayer, int keepPlace);
extern void Ov011_OpenView(int view);
extern void Ov011_OpenViewWithPlayer(int view, int keepPlayer);
extern void Ov011_GoToArea(void);
extern void Ov011_LeaveArea(void);
extern void Ov011_ReadInput(void);
extern void Ov011_PlacePlayer(void);
extern void Ov011_PutPlayerAtRedDorm(void);
extern void Ov011_StartWalking(void);
extern void Ov011_EndWalking(void);
extern int Ov011_HasArrived(void);
extern int Ov011_IsNotWalking(void);
extern void Ov011_MovePlayer(void);

/* Scripts and the phases of the scene */
extern void Ov011_RequestMapScript(void);
extern int Ov011_IsMapScriptIdle(void);
extern int Ov011_IsPlaceWithScene(int slot);
extern void Ov011_UpdateScript(void);
extern void Ov011_SetPhase(int phase);
extern void Ov011_LeaveMap(void);
extern void Ov011_UpdateViewChange(void);
extern int Ov011_UpdateArrival(void);
extern int Ov011_UpdateChoosing(void);

/* The people */
extern void Ov011_ClearPeople(void);
extern int Ov011_AddPerson(void);
extern int Ov011_FindNearestSlot(Point point, int *slot);
extern void Ov011_SetPersonAnimation(int slot, u32 figure);
extern int Ov011_FindDuelist(int duelist);
extern void Ov011_SetPersonDuelist(int slot, int duelist);
extern u32 Ov011_GetPersonDuelist(int slot);
extern void Ov011_SetPersonEvent(int slot, int event);
extern u32 Ov011_GetPersonEvent(int slot);
extern void Ov011_SetPersonIcon(int slot, int tiles, int palette);
extern void Ov011_SetPersonPosition(int slot, int x, int y);
extern void Ov011_SetPersonKind(int slot, u32 kind);
extern u32 Ov011_GetSlotKind(int slot);
extern int Ov011_GetSlotPlace(int slot);
extern void Ov011_SetPersonPlace(int slot, u32 place);
extern void Ov011_GetSlotPosition(int slot, int *x, int *y);
extern void Ov011_GetSlotEntrance(int slot, int *x, int *y);
extern void Ov011_SetPersonPresent(int slot, u32 present);
extern void Ov011_SetPersonShown(int slot, u32 shown);
extern u32 Ov011_IsPersonPresent(int slot);
extern u32 Ov011_IsPersonUsed(int slot);
extern void Ov011_SetPersonFound(int slot, int found);
extern u32 Ov011_IsPersonFound(int slot);
extern void Ov011_SortPeople(void);
extern void Ov011_LoadPersonIcon(MapPerson *person, int onlyPalette);
extern void Ov011_DrawPeople(void);
extern void Ov011_DoNothing(MapPerson *person);         /* empty */
extern void Ov011_RunVBlankStub(void);                      /* empty */

/* The walk to a goal */
extern void Ov011_GoToGoalArea(int area);
extern void Ov011_LeaveAreaForGoal(void);
extern void Ov011_UpdateGoal(void);
extern int Ov011_GetSpotField(int area, int spot, int time);
extern int Ov011_GetPlaceField(int number, int time);

/* The walk grid and the path finder */
extern u32 Ov011_IsTileBlocked(WalkGrid *grid, u32 x, u32 y);
extern void Ov011_GetGridSize(WalkGrid *grid, u32 *width, u32 *height);
extern void Ov011_CreatePathFinder(RouteFinder **finder);
extern void Ov011_SetPathStart(RouteFinder *finder, int x, int y);
extern void Ov011_GetPathStart(RouteFinder *finder, int *x, int *y);
extern void Ov011_SetPathGoal(RouteFinder *finder, int x, int y);
extern void Ov011_GetPathGoal(RouteFinder *finder, int *x, int *y);
extern u32 Ov011_IsPathFound(RouteFinder *finder);
extern void Ov011_FindPath(RouteFinder *finder);
extern int Ov011_GetPathTileCount(RouteFinder *finder);
extern void Ov011_GetPathTile(RouteFinder *finder, int index, int *x, int *y);
extern void Ov011_LoadWalkGrid(int width, int height, char *path);
extern void Ov011_SetWalkGridBlockedColours(int blocked);
extern void Ov011_FreeWalkGrid(void);
extern void Ov011_GetRandomFreeTile(int *x, int *y);

/* Of main */
#include "map_marks.h"
extern int SysWork_GetNextMapMark(int start); /* the next event from this one on; 0: none */
extern const MapMark *MapMark_GetEntry(int idx);
typedef struct {
    u32 : 20;
    u32 spot : 4, : 8;              /* the duelist is only there; 0: anywhere */
} DuelistSpot;
extern DuelistSpot *DuelistSpot_Find(int duelist);     /* 0: none for this part of the story */
extern int MapPlace_GetOpenNow(void);                 /* the open places: a bit for each */
#define OPEN_SHIP_1 0x2000
#define OPEN_SHIP_2 0x4000
enum { NUMBER_SHIP_1 = 0x73, NUMBER_SHIP_2 };   /* the same for MapPlace_IsOpen */
extern u32 MapPlace_IsOpen(int number);           /* the place is open */
extern int SysWork_CheckFirstShip(void), SysWork_CheckSecondShip(void);        /* two events of the story */
extern int Duelist_GetRecordedArea(int duelist);          /* DuelistState.area */
extern void Area_ClearAllDuelists(void);                /* clears areas and talk flags */
extern void Area_PlaceAllDuelists(void);                /* deals the duelists out over the areas */
/* SysWork_SetVisitEventSeen  the event of this visit was seen */
extern u32 SysWork_IsVisitEventSeen(void);
/* prepares the script of the story; a copy */
struct StoryRequest;
extern int StoryEvent_PreviewScript(struct StoryRequest *event);
/* SysWork_GetTime  the time of the day, up to TIME_END_OF_DAY */
extern int Time_GetPartOfDay(int time);             /* its part: 0 to 2 */
extern int SysWork_GetWeekday(void);                 /* the day of the week */
/* Duelist_SetPosition  sets the position; 0: the player */
extern void Duelist_GetPosition(int duelist, int *x, int *y);     /* gets it */
#define NO_POSITION -1              /* on the island */
/* SysWork_SetArea  sets the player's area */
/* Duelist_GetArea  gets an area; 0: the player's */
extern void SysWork_SetPlace(u32 place);          /* the place where the player is now */
extern void SysWork_SetDuelist(int duelist);         /* the one whom the player meets */
#define NUMBER_EVENT 0x65           /* for SysWork_SetPlace */
extern int Touch_IsDoubleTapped(void);                 /* touched twice */
extern int Sound_GetStatus(int id);            /* it plays */
extern int Sound_SetPitch(int id, int target, unsigned short frames, int relative);
struct GraphicsFile;
/* GraphicsFile_GetBackgroundTiles  the tiles of a background file */
extern void *GraphicsFile_GetMap(struct GraphicsFile *file);         /* its map */
extern int GraphicsFile_GetMapEntrySize(struct GraphicsFile *file);           /* the size of an entry of the map */
extern u32 CellAnimation_GetFrame(CellAnimation *sprite);            /* its frame */
/* CellAnimation_GetFrameCount  the number of frames */
extern void SpriteList_MakeMatrix(int scaleX, int scaleY, int angle, int *matrix);
extern Sprite *SpriteList_SetAffine(int engine, int index, int scaleX, int scaleY, int angle,
        int *matrix);

/* <nitro/fx.h> has its own integer types and cannot be included here. */
extern unsigned short FX_Atan2Idx(int y, int x);        /* an angle; 0x10000 is a full turn */

#include "scene.h"

/* The length of a line, from its two sides. */
static inline int Ov011_GetLength(int dx, int dy) {
    return FX_Sqrt((int)(((long long)dx * dx + 0x800) >> 12)
        + (int)(((long long)dy * dy + 0x800) >> 12));
}

#endif /* GAME_OV011_CORE_H_ */
