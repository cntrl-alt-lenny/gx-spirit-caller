#include "game/types.h"

enum {
    WINDOW_SIZE = 4096,
    MIN_DISTANCE = 2,
    MIN_RUN = 3,
    MAX_RUN = 18
};

/* Searches the 4 KB before `pos` for the longest run of bytes that repeats the data at `pos`.
 * Returns its length (3 to 18) and stores how far back it starts, or returns 0 without storing.
 * Of equally long runs the farthest one wins. */
u32 Compression_FindLongestMatch(const u8 *begin, const u8 *pos, u32 left, u16 *outDistance) {
    const u8 *candidate;
    const u8 *ahead;
    const u8 *behind;
    u16 bestDistance;
    u8 best = MIN_RUN - 1;
    u8 run;

    if (left < MIN_RUN) {
        return 0;
    }
    candidate = pos - WINDOW_SIZE;
    if (candidate < begin) {
        candidate = begin;
    }
    while (pos - candidate >= MIN_DISTANCE) {
        ahead = pos;
        while (ahead[0] != candidate[0] || ahead[1] != candidate[1] || ahead[2] != candidate[2]) {
            candidate++;
            if (pos - candidate < MIN_DISTANCE) {
                goto finishSearch;
            }
        }
        behind = candidate + MIN_RUN;
        ahead += MIN_RUN;
        run = MIN_RUN;
        while (ahead - pos < left && *ahead == *behind) {
            run++;
            ahead++;
            behind++;
            if (run == MAX_RUN) {
                break;
            }
        }
        if (run > best) {
            best = run;
            bestDistance = pos - candidate;
            if (run == MAX_RUN) {
                break;
            }
        }
        candidate++;
    }
finishSearch:
    if (best < MIN_RUN) {
        return 0;
    }
    *outDistance = bestDistance;
    return best;
}
