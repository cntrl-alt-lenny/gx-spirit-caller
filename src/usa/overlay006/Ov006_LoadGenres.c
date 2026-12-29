#include "../game/ov006_strings.h"
#include "../game/ov006_core.h"

int Ov006_LoadGenres(CardStore *store) {
    if (gOv006_Order.genres == 0) {
        gOv006_Order.genres = File_Load(gOv006_PathGenres, 4, 0);
    }
    return 1;
}
