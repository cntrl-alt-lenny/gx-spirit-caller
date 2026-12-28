#include "../game/sound_state.h"

extern void func_02087c94(SndHandle *handle, unsigned int trackMask, int value);
extern void func_02087c6c(SndHandle *handle, unsigned int trackMask, int value);

int Sound_SetTrackParams26And25(int id, int a, int b) {
    SoundEntry *entry = Sound_FindEntry(id);

    if (entry == 0) {
        return 0;
    }
    if (SOUND_ID_KIND(entry->id) == SOUND_KIND_STREAM) {
        return 0;
    }
    if (a >= 0) {
        entry->unk29 = a;
        if (!(entry->state & (SOUND_WAITING | SOUND_STARTING))) {
            func_02087c94(&entry->sequence, 0xffff, a);
        }
    }
    if (b >= 0) {
        entry->unk2a = b;
        if (!(entry->state & (SOUND_WAITING | SOUND_STARTING))) {
            func_02087c6c(&entry->sequence, 0xffff, b);
        }
    }
    return 1;
}
