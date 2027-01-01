#include "game/sound_entry.h"
#include "game/sound_playback.h"
#include "game/angle_tables.h"

#include "game/sound_state.h"

extern int Div(int numerator, int denominator);
extern unsigned int Sqrt(unsigned int x);
extern unsigned short FX_Atan2Idx(int y, int x);

/* Sets the volume and pan of a sound from where its source is relative to the listener. */
void Sound_UpdateSpatialSound(SoundEntry *entry) {
    int x, y;
    unsigned int distance;
    unsigned int flags;
    int volume;
    int nx, ny;
    SoundListener *listener;
    int placed;
    SoundPosition *source;
    int pan;
    int spread;

    flags = entry->spatial;
    source = &entry->position;
    listener = &gSoundListener;
    if (flags & SOUND_SPATIAL_POINTER) {
        /* Reading entry->source directly changes the load from the position address. */
        source = *(SoundPosition **)source;
    }
    placed = flags & SOUND_SPATIAL_PLACED;
    if (!placed) {
        entry->spatial = flags | SOUND_SPATIAL_PLACED;
    }
    x = source->x;
    y = source->y;
    if (!(flags & SOUND_SPATIAL_RELATIVE)) {
        y -= listener->y;
        x -= listener->x;
    }
    nx = -x << 12;
    if (x < 0) {
        x = -x;
    }
    ny = -y << 12;
    if (y < 0) {
        y = -y;
    }
    distance = Sqrt(x * x + y * y);
    if (!(flags & SOUND_SPATIAL_FIXED_VOLUME) &&
        (!placed || (flags & SOUND_SPATIAL_FOLLOW_VOLUME))) {
        volume = listener->farVolume;
        if (distance < listener->farDistance) {
            volume = SOUND_VOLUME_MAX;
            if (distance > listener->nearDistance) {
                int span = listener->farDistance - listener->nearDistance;

                if (span > 0) {
                    volume -= Div((SOUND_VOLUME_MAX - listener->farVolume) *
                                  (distance - listener->nearDistance), span);
                }
            }
        }
        if (entry->volume != volume) {
            Sound_SetVolume((int)entry, volume, 0);
        }
    }
    if (flags & SOUND_SPATIAL_FIXED_PAN) {
        return;
    }
    if (placed && !(flags & SOUND_SPATIAL_FOLLOW_PAN)) {
        return;
    }
    pan = SOUND_PAN_CENTRE;
    if (distance > 1 && distance >= listener->nearDistance) {
        /* The angle gives 0 to 127; near the listener it is drawn towards the middle. */
        pan = FX_Atan2Idx(ny, nx);
        if (pan >= 0x8000) {
            pan = 0x10000 - pan;
        }
        pan >>= 8;
        if (pan > 127) {
            pan = 127;
        }
        spread = listener->farVolume;
        if (distance < listener->farDistance) {
            int slope = Div((0x80 - spread) << 8, listener->farDistance - listener->nearDistance);

            spread += (unsigned int)(slope * (listener->farDistance - distance)) >> 8;
        }
        pan += ((SOUND_PAN_CENTRE - pan) * gSinCosTable[((spread << 14) >> 11) * 2]) >> 12;
    }
    if (entry->pan != pan) {
        Sound_SetPan((int)entry, pan, 0);
    }
}
