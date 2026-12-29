#include "../game/dwc_match.h"
#include "../game/dwc_peers.h"

int DwcMatch_IsWorkMissing(int x) {
    return DwcMatch_GetWork() == 0;
}
