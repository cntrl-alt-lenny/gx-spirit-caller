#include "../game/wireless_library.h"

extern int WmInitCore(unsigned char *memory, unsigned int dma, unsigned int size);

int WM_Init(int work, int dma) {
    int result = WmInitCore((unsigned char *)work, dma, 0xf00);
    if (result == 0) {
        gWmSystemWork->skipStatusInvalidate = 0;
    }
    return result;
}
