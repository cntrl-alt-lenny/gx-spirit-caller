#include "../../game/ov007_strings.h"
#include "../../game/ov007_values.h"
#include "../../game/sprite_scripts.h"
#include "../../game/ov007_core.h"

/* The sound and its list of frames are indexed by size, from small to large. */
Attack gOv007_Attacks[ATTACKS] = {
    {
        &gEffectE1001Script.begin, gOv007_NameE1001, { 97, 97, 97 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        &gEffectE1002Script.begin, gOv007_NameE1002, { 100, 99, 98 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        &gEffectE1004Script.begin, gOv007_NameE1004, { 103, 102, 101 },
        {
            gOv007_SoundFramesE1004Small,
            gOv007_SoundFramesE1004Middle,
            gOv007_SoundFramesE1004Large
        }
    },
    {
        &gEffectE1005Script.begin, gOv007_NameE1005, { 104, 104, 104 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        &gEffectE1006Script.begin, gOv007_NameE1006, { 105, 105, 105 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        &gEffectE1007Script.begin, gOv007_NameE1007, { 106, 106, 106 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        &gEffectE1009Script.begin, gOv007_NameE1009, { 107, 107, 107 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        &gEffectE1011Script.begin, gOv007_NameE1011, { 108, 108, 108 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        &gEffectE1013Script.begin, gOv007_NameE1013, { 111, 110, 109 },
        {
            gOv007_SoundFramesE1013Small,
            gOv007_SoundFramesE1013Middle,
            gOv007_SoundFramesE1013Large
        }
    },
    {
        &gEffectE1014Script.begin, gOv007_NameE1014, { 114, 113, 112 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        &gEffectE1015Script.begin, gOv007_NameE1015, { 117, 116, 115 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        &gEffectE1016Script.begin, gOv007_NameE1016, { 120, 119, 118 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        &gEffectE1018Script.begin, gOv007_NameE1018, { 123, 122, 121 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        &gEffectE1019Script.begin, gOv007_NameE1019, { 126, 125, 124 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        &gEffectE1027Script.begin, gOv007_NameE1027, { 127, 127, 127 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        &gEffectE1028Script.begin, gOv007_NameE1028, { 128, 128, 128 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        &gEffectE1029Script.begin, gOv007_NameE1029, { 129, 129, 129 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
    {
        &gEffectE1030Script.begin, gOv007_NameE1030, { 130, 130, 130 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesE1030Middle,
            gOv007_SoundFramesE1030Large
        }
    },
    {
        &gEffectE0019Script.begin, gOv007_NameE0019, { 49, 49, 49 },
        {
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce,
            gOv007_SoundFramesOnce
        }
    },
};
