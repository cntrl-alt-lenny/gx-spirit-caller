#include "game/ov007_core.h"

extern u32 data_020d2120[];
extern u32 data_020d21d0[];
extern u32 data_020d2280[];
extern u32 data_020d2340[];
extern u32 data_020d23f0[];
extern u32 data_020d24a0[];
extern u32 data_020d2550[];
extern u32 data_020d2610[];
extern u32 data_020d26c0[];
extern u32 data_020d2780[];
extern u32 data_020d28d0[];
extern u32 data_020d2a60[];
extern u32 data_020d2b80[];
extern u32 data_020d2c30[];
extern u32 data_020d2ce0[];
extern u32 data_020d2d90[];
extern u32 data_020d2e40[];
extern u32 data_020d2ef0[];
extern u32 data_020d0f60[];

extern char gOv007_NameE1001[];
extern char gOv007_NameE1002[];
extern char gOv007_NameE1004[];
extern char gOv007_NameE1005[];
extern char gOv007_NameE1006[];
extern char gOv007_NameE1007[];
extern char gOv007_NameE1009[];
extern char gOv007_NameE1011[];
extern char gOv007_NameE1013[];
extern char gOv007_NameE1014[];
extern char gOv007_NameE1015[];
extern char gOv007_NameE1016[];
extern char gOv007_NameE1018[];
extern char gOv007_NameE1019[];
extern char gOv007_NameE1027[];
extern char gOv007_NameE1028[];
extern char gOv007_NameE1029[];
extern char gOv007_NameE1030[];
extern char data_ov007_021b3318[];

extern short gOv007_SoundFramesOnce[];
extern short gOv007_SoundFramesE1004Small[];
extern short gOv007_SoundFramesE1004Middle[];
extern short gOv007_SoundFramesE1004Large[];
extern short gOv007_SoundFramesE1013Small[];
extern short gOv007_SoundFramesE1013Middle[];
extern short gOv007_SoundFramesE1013Large[];
extern short gOv007_SoundFramesE1030Middle[];
extern short gOv007_SoundFramesE1030Large[];

/* The sound and its list of frames are indexed by size, from small to large. */
Attack gOv007_Attacks[ATTACKS] = {
    {
        data_020d2120, gOv007_NameE1001, { 97, 97, 97 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        data_020d21d0, gOv007_NameE1002, { 100, 99, 98 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        data_020d2280, gOv007_NameE1004, { 103, 102, 101 },
        {
            gOv007_SoundFramesE1004Small,
            gOv007_SoundFramesE1004Middle,
            gOv007_SoundFramesE1004Large
        }
    },
    {
        data_020d2340, gOv007_NameE1005, { 104, 104, 104 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        data_020d23f0, gOv007_NameE1006, { 105, 105, 105 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        data_020d24a0, gOv007_NameE1007, { 106, 106, 106 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        data_020d2550, gOv007_NameE1009, { 107, 107, 107 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        data_020d2610, gOv007_NameE1011, { 108, 108, 108 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        data_020d26c0, gOv007_NameE1013, { 111, 110, 109 },
        {
            gOv007_SoundFramesE1013Small,
            gOv007_SoundFramesE1013Middle,
            gOv007_SoundFramesE1013Large
        }
    },
    {
        data_020d2780, gOv007_NameE1014, { 114, 113, 112 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        data_020d28d0, gOv007_NameE1015, { 117, 116, 115 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        data_020d2a60, gOv007_NameE1016, { 120, 119, 118 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        data_020d2b80, gOv007_NameE1018, { 123, 122, 121 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        data_020d2c30, gOv007_NameE1019, { 126, 125, 124 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        data_020d2ce0, gOv007_NameE1027, { 127, 127, 127 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        data_020d2d90, gOv007_NameE1028, { 128, 128, 128 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        data_020d2e40, gOv007_NameE1029, { 129, 129, 129 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        data_020d2ef0, gOv007_NameE1030, { 130, 130, 130 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesE1030Middle,
            gOv007_SoundFramesE1030Large
        }
    },
    {
        data_020d0f60, data_ov007_021b3318, { 49, 49, 49 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
};
