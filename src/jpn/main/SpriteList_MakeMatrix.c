#include "../game/sprite_list.h"

extern const short gSinCosTable[];
extern int func_0208bea4(int scale);       /* converts a scale for the matrix */

void SpriteList_MakeMatrix(int scaleX, int scaleY, int angle, int *matrix) {
    int index = angle >> 4;
    int x = func_0208bea4(scaleX);
    int y = func_0208bea4(scaleY);
    int pair = index * 2;
    int sine = gSinCosTable[pair];
    int cosine = gSinCosTable[pair + 1];

    matrix[0] = (int)(((long long)cosine * x + 0x800) >> 12);
    matrix[1] = (int)(((long long)sine * x + 0x800) >> 12);
    matrix[2] = -(int)(((long long)sine * y + 0x800) >> 12);
    matrix[3] = (int)(((long long)cosine * y + 0x800) >> 12);
}
