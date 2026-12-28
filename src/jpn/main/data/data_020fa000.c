/* Pack picture quad. */
#include "../../game/script_assets.h"

extern unsigned char data_020f9fb0[];
extern unsigned char data_020f9fd0[];
extern char data_020f9fe0[];

struct PackPictureMesh data_020fa000 = {
    {
        { MESH_QUADS, 1, (const u16 *)data_020f9fb0, (const short *)data_020f9fd0,
          data_020f9fe0, 5, 3, 4, 0, 0x0, 0x0,
          { 0, 0, 0 }, 0 },
    },
};
