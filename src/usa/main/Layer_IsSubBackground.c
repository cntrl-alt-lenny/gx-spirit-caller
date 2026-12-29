#include "../game/graphics_file.h"

int Layer_IsSubBackground(int layer) {
    switch (layer) {
    case LAYER_DB_BG0:
    case LAYER_DB_BG1:
    case LAYER_DB_BG2:
    case LAYER_DB_BG3:
        return 1;
    }
    return 0;
}
