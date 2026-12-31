#include "../game/dwc_ap_scan.h"
#include <nitro/mi.h>

#include "../game/dwc_session.h"

void DwcAp_MoveFoundApUp(int idx, DwcApWork *g) {
    DwcApFoundState tempPlayer;
    DwcApFound tempEntry;
    int prev;
    DwcApFoundState *players = g->foundState;
    DwcApFound *entries = g->found;
    for (prev = idx - 1; prev >= 0; prev--) {
        if (players[idx].level < players[prev].level) {
            break;
        }
        Copy32(&players[prev], &tempPlayer, sizeof(DwcApFoundState));
        Copy32(&players[idx], &players[prev], sizeof(DwcApFoundState));
        Copy32(&tempPlayer, &players[idx], sizeof(DwcApFoundState));
        Copy32(&entries[prev], &tempEntry, sizeof(DwcApFound));
        Copy32(&entries[idx], &entries[prev], sizeof(DwcApFound));
        Copy32(&tempEntry, &entries[idx], sizeof(DwcApFound));
        idx = prev;
    }
    Fill32(0, &players[10], sizeof(DwcApFoundState));
    Fill32(0, &entries[10], sizeof(DwcApFound));
}


