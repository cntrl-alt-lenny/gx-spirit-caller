#include "../game/sound_state.h"

extern void func_02087c94(SndHandle *handle, unsigned int trackMask, int value);
extern void func_02087c6c(SndHandle *handle, unsigned int trackMask, int value);

int Sound_SetTrackParams26And25(int id, int param26, int param25) {
    SoundEntry *entry = Sound_FindEntry(id);

    if (entry == 0) {
        return 0;
    }
    if (SOUND_ID_KIND(entry->id) == SOUND_KIND_STREAM) {
        return 0;
    }
    if (param26 >= 0) {
        entry->trackParam26 = param26;
        if (!(entry->state & (SOUND_WAITING | SOUND_STARTING))) {
            func_02087c94(&entry->sequence, 0xffff, param26);
        }
    }
    if (param25 >= 0) {
        entry->trackParam25 = param25;
        if (!(entry->state & (SOUND_WAITING | SOUND_STARTING))) {
            func_02087c6c(&entry->sequence, 0xffff, param25);
        }
    }
    return 1;
}
