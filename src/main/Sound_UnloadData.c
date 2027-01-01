#include "game/sound_load.h"
#include "game/sound_state.h"

/* Drops one reference to the loaded data of one sound, or of each if `id` is negative. Kept data
 * is left alone unless `force`. */
int Sound_UnloadData(int id, int force) {
    SoundLoadRequest *load;

    if (id < 0) {
        load = 0;
        for (;;) {
            load = Sound_GetNextLoadRequest(load);
            if (load == 0) {
                break;
            }
            if (force != 0 || load->isKept == 0) {
                load->loadFlags = 0;
                Sound_ReleaseBlockReferences(load);
            }
        }
        return 1;
    }
    load = Sound_FindDataSlot(Sound_NormaliseSoundId(id));
    if (load == 0 || load->loadFlags == 0) {
        return 0;
    }
    if (force != 0 || load->isKept == 0) {
        load->loadFlags = 0;
        Sound_ReleaseBlockReferences(load);
        return 1;
    }
    return 0;
}
