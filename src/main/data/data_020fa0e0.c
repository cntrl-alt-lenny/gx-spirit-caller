/* Pack picture quad. */
#include "game/script_assets.h"

extern unsigned char data_020fa090[];
extern unsigned char data_020fa0b0[];
extern char data_020fa0c0[];

struct PackPictureMesh data_020fa0e0 = {
    {
        { MESH_QUADS, 1, (const u16 *)data_020fa090, (const short *)data_020fa0b0,
          data_020fa0c0, 5, 3, 4, 0, 0x0, 0x0,
          { 0, 0, 0 }, 0 },
    },
};
