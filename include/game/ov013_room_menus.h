/* The six room entries copied together before a choice. */
#ifndef GAME_OV013_ROOM_MENUS_H_
#define GAME_OV013_ROOM_MENUS_H_

typedef struct {
    signed int size : 8;            /* as for Ov000_OpenMenu; -1: no menu */
    signed int heading : 8;         /* TEXT_ROOM_HEADINGS + this */
    signed int choices : 8;         /* TEXT_ROOM_CHOICES + this */
    signed int unused : 8;
} RoomMenu;
typedef struct {
    RoomMenu menus[6];
} RoomMenus;

typedef struct {
    RoomMenus entries;              /* by AcademyWork.roomObject - 1 */
    const char *walkFiles[6];
    int unk30[24];
    const char *testFiles[4];
    int unka0[10];
    const char *mapFiles[5][8];
} RoomMenuData;
extern const RoomMenuData gOv013_RoomMenus;

#endif
