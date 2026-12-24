/* The highlight: a second picture of the island or the area on a layer of its own, in which the
 * chosen area or spot is lighter. */
#include "../game/ov011_core.h"

extern void G2x_SetBGyAffine_(u32 reg, const int *matrix, int centreX, int centreY, int x,
    int y);
#define BG3_AFFINE 0x04000030

void Ov011_HideHighlight(void) {
    Ov000_HidePlanes(0, HIGHLIGHT_PLANES);
}

/* The picture of the island for a moment of the change to an area: it grows around the chosen area.
 * value: 0 to 512. */
void Ov011_ZoomIntoArea(int value) {
    ZoomCentres centres = gOv011_ZoomCentres;
    int matrix[4];
    int scale, index;

    scale = 0x1000 + 10 * (value + (int)(((long long)value * value + 0x800) >> 12));
    index = data_ov011_021d3f20.work.highlight - 1;
    SpriteList_MakeMatrix(scale, scale, 0, matrix);
    G2x_SetBGyAffine_(BG3_AFFINE, matrix, centres.centres[index][0], centres.centres[index][1],
        data_ov011_021d3f20.work.scroll.x >> 12, data_ov011_021d3f20.work.scroll.y >> 12);
}

/* The chosen spot starts to blink. */
void Ov011_StartHighlight(void) {
    data_ov011_021d3f20.work.highlightPhase = HIGHLIGHT_START;
    data_ov011_021d3f20.work.fade = 0;
}

/* The chosen spot blinks to its end and then no more. */
void Ov011_EndHighlight(void) {
    MapWork *work = &data_ov011_021d3f20.work;
    MapWork *map = &gOv011_Map;

    if (work->spot) {
        map->highlightPhase = HIGHLIGHT_END;
    }
}

u32 Ov011_GetHighlightPhase(void) {
    return data_ov011_021d3f20.work.highlightPhase;
}

void Ov011_StopHighlight(void) {
    data_ov011_021d3f20.work.highlightPhase = HIGHLIGHT_OFF;
}

/* The chosen spot of the area, from 1; 0: none. */
u32 Ov011_GetSpot(void) {
    return data_ov011_021d3f20.work.spot;
}

/* The picture of another area or spot is loading or fading in. */
u32 Ov011_HasNewHighlight(void) {
    return data_ov011_021d3f20.work.newHighlight;
}

/* One frame of the highlight: that of an area fades in and stays, that of a spot blinks. */
void Ov011_FadeHighlight(void) {
    MapWork *map = &gOv011_Map;
    int value;

    if (data_ov011_021d3f20.work.newHighlight) {
        if (map->view == VIEW_ISLAND && map->area) {
            map->fade += 42;
            if (map->fade > 0) {
                if (map->fade >= 255) {
                    map->fade = 255;
                    map->newHighlight = 0;
                }
                value = (SINE((map->fade << 14) / 255) * 16) >> 12;
                Ov000_RemoveBlendPlanes(0, PLANES_AND_BACKDROP, PLANES_AND_BACKDROP);
                Ov000_AddBlendPlanes(0, PLANE_BG3, PLANE_BG1);
                Ov000_SetBlendWeights(0, value, 16 - value);
            }
        } else {
            map->newHighlight = 0;
        }
        Ov000_ShowPlanes(0, map->view == VIEW_AREA ? PLANE_BG0 : PLANE_BG3);
    }
    if (map->view != VIEW_AREA) {
        return;
    }
    if (map->spot) {
        switch (map->highlightPhase) {
        case HIGHLIGHT_START:
            Ov000_RemoveBlendPlanes(0, PLANES_AND_BACKDROP, PLANES_AND_BACKDROP);
            Ov000_AddBlendPlanes(0, PLANE_BG0, PLANE_BG1);
            Ov000_ShowPlanes(0, PLANE_BG0);
            map->highlightPhase++;
            /* fall through */
        case HIGHLIGHT_BLINK:
            map->fade += 2;
            if (map->fade > 255) {
                map->fade = 0;
            }
            value = map->fade;
            if (value >= 0) {
                value = (SINE((value << 15) / 255) * 10) >> 12;
                Ov000_SetBlendWeights(0, value, 16 - value);
            }
            break;
        case HIGHLIGHT_END:
            value = map->fade - 32;
            if (value < 0) {
                value = 0;
                map->highlightPhase = HIGHLIGHT_OFF;
                Ov000_HidePlanes(0, PLANE_BG0);
            }
            {
                int weight;

                map->fade = value;
                weight = SINE((value << 15) / 255);
                weight = (weight * 10) >> 12;
                Ov000_SetBlendWeights(0, weight, 16 - weight);
            }
            break;
        }
    } else {
        Ov000_HidePlanes(0, PLANE_BG0);
        if (map->highlightPhase == HIGHLIGHT_BLINK) {
            map->highlightPhase = HIGHLIGHT_START;
            map->fade = 0;
        }
    }
}
