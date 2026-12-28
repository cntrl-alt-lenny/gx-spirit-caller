#include "../game/library_objects.h"

int NNSi_G3dAnmBlendMat(G3dMatResult *arg, G3dAnmObj *list, int idx) {
    int result = 0;
    do {
        unsigned short f = list->map[idx];
        if (f & 0x100) {
            list->material(arg, list, f & 0xff);
            result = 1;
        }
        list = list->next;
    } while (list != 0);
    return result;
}
