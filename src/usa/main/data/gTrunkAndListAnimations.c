/* Cell animations for the trunk and list menus. */
#include "../../game/script_assets.h"

extern char gPath_trunk_bottan2_LZncer[];
extern char gPath_trunk_bottan2_LZnanr[];
extern char gPath_trunk_bottan2_LZncgr[];
extern char gPath_trunk_bottan2_LZnclr[];
extern char gPath_trunk_list_bottan_LZncer[];
extern char gPath_trunk_list_bottan_LZnanr[];
extern char gPath_trunk_list_bottan_LZncgr[];
extern char gPath_trunk_list_bottan_LZnclr[];

/* Packed strings. The descriptors below select the files for each asset. */
struct {
    char swapObjNcer[23];
    char swapObjNanr[23];
    char swapObjNcgr[23];
    char swapObjNclr[23];
    char dmenuBottanNcer[27];
    char dmenuBottanNanr[27];
    char dmenuBottanNcgr[27];
    char dmenuBottanNclr[27];
    char dfileBottanNcer[27];
    char dfileBottanNanr[27];
    char dfileBottanNcgr[27];
    char dfileBottanNclr[27];
    char dfileCursorNcer[27];
    char dfileCursorNanr[27];
    char dfileCursorNcgr[27];
    char dfileCursorNclr[27];
    char listObjNcer[23];
    char listObjNanr[23];
    char listObjNcgr[23];
    char listObjNclr[23];
    unsigned char pad1FC[4];
} gPath_trunk_swap_obj_LZncer = {
    "/trunk/swap_obj.LZncer",
    "/trunk/swap_obj.LZnanr",
    "/trunk/swap_obj.LZncgr",
    "/trunk/swap_obj.LZnclr",
    "/trunk/dmenu_bottan.LZncer",
    "/trunk/dmenu_bottan.LZnanr",
    "/trunk/dmenu_bottan.LZncgr",
    "/trunk/dmenu_bottan.LZnclr",
    "/trunk/dfile_bottan.LZncer",
    "/trunk/dfile_bottan.LZnanr",
    "/trunk/dfile_bottan.LZncgr",
    "/trunk/dfile_bottan.LZnclr",
    "/trunk/dfile_cursor.LZncer",
    "/trunk/dfile_cursor.LZnanr",
    "/trunk/dfile_cursor.LZncgr",
    "/trunk/dfile_cursor.LZnclr",
    "/trunk/list_obj.LZncer",
    "/trunk/list_obj.LZnanr",
    "/trunk/list_obj.LZncgr",
    "/trunk/list_obj.LZnclr",
};

struct TrunkAndListAnimations gTrunkAndListAnimations = {
    {
        { gPath_trunk_bottan2_LZncgr, gPath_trunk_bottan2_LZnclr, gPath_trunk_bottan2_LZncer, gPath_trunk_bottan2_LZnanr,
          1, 12, { 0, 0 }, 1280, 1024, { 0, 0, 0 }, 0x1 },
        { gPath_trunk_bottan2_LZncgr, gPath_trunk_bottan2_LZnclr, gPath_trunk_bottan2_LZncer, gPath_trunk_bottan2_LZnanr,
          1, 12, { 0, 0 }, 1280, 1024, { 0, 0, 0 }, 0x3 },
        { gPath_trunk_list_bottan_LZncgr, gPath_trunk_list_bottan_LZnclr, gPath_trunk_list_bottan_LZncer, gPath_trunk_list_bottan_LZnanr,
          1, 1, { 0, 0 }, 126976, 1024, { 0, 0, 0 }, 0x9 },
        { gPath_trunk_list_bottan_LZncgr, gPath_trunk_list_bottan_LZnclr, gPath_trunk_list_bottan_LZncer, gPath_trunk_list_bottan_LZnanr,
          1, 1, { 0, 0 }, 126976, 1024, { 0, 0, 0 }, 0x3 },
        { gPath_trunk_swap_obj_LZncer.swapObjNcgr, gPath_trunk_swap_obj_LZncer.swapObjNclr,
          gPath_trunk_swap_obj_LZncer.swapObjNcer, gPath_trunk_swap_obj_LZncer.swapObjNanr,
          0, 3, { 0, 0 }, 126976, 192, { 0, 0, 0 }, 0x0 },
        { gPath_trunk_swap_obj_LZncer.swapObjNcgr, gPath_trunk_swap_obj_LZncer.swapObjNclr,
          gPath_trunk_swap_obj_LZncer.swapObjNcer, gPath_trunk_swap_obj_LZncer.swapObjNanr,
          0, 3, { 0, 0 }, 126976, 192, { 0, 0, 0 }, 0x2 },
        { gPath_trunk_swap_obj_LZncer.dmenuBottanNcgr, gPath_trunk_swap_obj_LZncer.dmenuBottanNclr,
          gPath_trunk_swap_obj_LZncer.dmenuBottanNcer, gPath_trunk_swap_obj_LZncer.dmenuBottanNanr,
          1, 1, { 0, 0 }, 2304, 0, { 0, 0, 0 }, 0x1 },
        { gPath_trunk_swap_obj_LZncer.dmenuBottanNcgr, gPath_trunk_swap_obj_LZncer.dmenuBottanNclr,
          gPath_trunk_swap_obj_LZncer.dmenuBottanNcer, gPath_trunk_swap_obj_LZncer.dmenuBottanNanr,
          1, 1, { 0, 0 }, 2304, 0, { 0, 0, 0 }, 0x3 },
        { gPath_trunk_swap_obj_LZncer.dfileBottanNcgr, gPath_trunk_swap_obj_LZncer.dfileBottanNclr,
          gPath_trunk_swap_obj_LZncer.dfileBottanNcer, gPath_trunk_swap_obj_LZncer.dfileBottanNanr,
          1, 3, { 0, 0 }, 3072, 0, { 0, 0, 0 }, 0x1 },
        { gPath_trunk_swap_obj_LZncer.dfileBottanNcgr, gPath_trunk_swap_obj_LZncer.dfileBottanNclr,
          gPath_trunk_swap_obj_LZncer.dfileBottanNcer, gPath_trunk_swap_obj_LZncer.dfileBottanNanr,
          1, 3, { 0, 0 }, 3072, 0, { 0, 0, 0 }, 0x3 },
        { gPath_trunk_swap_obj_LZncer.listObjNcgr, gPath_trunk_swap_obj_LZncer.listObjNclr,
          gPath_trunk_swap_obj_LZncer.listObjNcer, gPath_trunk_swap_obj_LZncer.listObjNanr,
          1, 1, { 0, 0 }, 3072, 0, { 0, 0, 0 }, 0x1 },
        { gPath_trunk_swap_obj_LZncer.listObjNcgr, gPath_trunk_swap_obj_LZncer.listObjNclr,
          gPath_trunk_swap_obj_LZncer.listObjNcer, gPath_trunk_swap_obj_LZncer.listObjNanr,
          1, 1, { 0, 0 }, 3072, 0, { 0, 0, 0 }, 0x3 },
        { gPath_trunk_swap_obj_LZncer.dfileCursorNcgr, gPath_trunk_swap_obj_LZncer.dfileCursorNclr,
          gPath_trunk_swap_obj_LZncer.dfileCursorNcer, gPath_trunk_swap_obj_LZncer.dfileCursorNanr,
          0, 1, { 0, 0 }, 256, 0, { 0, 0, 0 }, 0x0 },
    },
};
