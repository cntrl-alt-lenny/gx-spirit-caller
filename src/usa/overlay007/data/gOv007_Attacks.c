#include "../../game/ov007_core.h"

extern u32 gEffectE1001Script[];
extern u32 gEffectE1002Script[];
extern u32 gEffectE1004Script[];
extern u32 gEffectE1005Script[];
extern u32 gEffectE1006Script[];
extern u32 gEffectE1007Script[];
extern u32 gEffectE1009Script[];
extern u32 gEffectE1011Script[];
extern u32 gEffectE1013Script[];
extern u32 gEffectE1014Script[];
extern u32 gEffectE1015Script[];
extern u32 gEffectE1016Script[];
extern u32 gEffectE1018Script[];
extern u32 gEffectE1019Script[];
extern u32 gEffectE1027Script[];
extern u32 gEffectE1028Script[];
extern u32 gEffectE1029Script[];
extern u32 gEffectE1030Script[];
extern u32 gEffectE0019Script[];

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
extern char data_ov007_021b3218[];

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
        gEffectE1001Script, gOv007_NameE1001, { 97, 97, 97 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        gEffectE1002Script, gOv007_NameE1002, { 100, 99, 98 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        gEffectE1004Script, gOv007_NameE1004, { 103, 102, 101 },
        {
            gOv007_SoundFramesE1004Small,
            gOv007_SoundFramesE1004Middle,
            gOv007_SoundFramesE1004Large
        }
    },
    {
        gEffectE1005Script, gOv007_NameE1005, { 104, 104, 104 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        gEffectE1006Script, gOv007_NameE1006, { 105, 105, 105 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        gEffectE1007Script, gOv007_NameE1007, { 106, 106, 106 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        gEffectE1009Script, gOv007_NameE1009, { 107, 107, 107 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        gEffectE1011Script, gOv007_NameE1011, { 108, 108, 108 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        gEffectE1013Script, gOv007_NameE1013, { 111, 110, 109 },
        {
            gOv007_SoundFramesE1013Small,
            gOv007_SoundFramesE1013Middle,
            gOv007_SoundFramesE1013Large
        }
    },
    {
        gEffectE1014Script, gOv007_NameE1014, { 114, 113, 112 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        gEffectE1015Script, gOv007_NameE1015, { 117, 116, 115 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        gEffectE1016Script, gOv007_NameE1016, { 120, 119, 118 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        gEffectE1018Script, gOv007_NameE1018, { 123, 122, 121 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        gEffectE1019Script, gOv007_NameE1019, { 126, 125, 124 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        gEffectE1027Script, gOv007_NameE1027, { 127, 127, 127 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        gEffectE1028Script, gOv007_NameE1028, { 128, 128, 128 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        gEffectE1029Script, gOv007_NameE1029, { 129, 129, 129 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        gEffectE1030Script, gOv007_NameE1030, { 130, 130, 130 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesE1030Middle,
            gOv007_SoundFramesE1030Large
        }
    },
    {
        gEffectE0019Script, data_ov007_021b3218, { 49, 49, 49 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
};
