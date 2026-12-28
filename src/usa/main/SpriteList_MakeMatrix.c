#include "../game/angle_tables.h"

#include "../game/sprite_list.h"

extern int Fx_GetReciprocal(unsigned int value);

/* The matrix for a sprite that is scaled and turned: it leads from the screen back to the picture, so
 * it holds the reciprocals of the scales. */
void SpriteList_MakeMatrix(int scaleX, int scaleY, int angle, int *matrix) {
    int index = angle >> 4;
    int x = Fx_GetReciprocal(scaleX);
    int y = Fx_GetReciprocal(scaleY);
    int pair = index * 2;
    int sine = gSinCosTable[pair];
    int cosine = gSinCosTable[pair + 1];

    matrix[0] = (int)(((long long)cosine * x + 0x800) >> 12);
    matrix[1] = (int)(((long long)sine * x + 0x800) >> 12);
    matrix[2] = -(int)(((long long)sine * y + 0x800) >> 12);
    matrix[3] = (int)(((long long)cosine * y + 0x800) >> 12);
}
