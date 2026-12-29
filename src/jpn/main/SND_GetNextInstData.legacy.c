#include "../game/sound_commands.h"
#include "../game/library_objects.h"

/* Gives the next entry of a bank's instruments and steps the cursor; 0 at the end. */
int SND_GetNextInstData(SndBank *bank, SndInstData *inst, SndInstCursor *cursor) {
    unsigned int value;

    while (cursor->instNo < bank->instCount) {
        value = bank->instOffset[cursor->instNo];
        inst->type = value;
        switch (inst->type) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            inst->param = *(SndInstParam *)((unsigned char *)bank + (value >> 8));
            cursor->instNo++;
            return 1;
            case 16: { /* an entry for each number from range[0] to range[1] */
                unsigned char *range = (unsigned char *)bank + (value >> 8);
                while (cursor->subNo < range[1] - range[0] + 1) {
                    *inst = ((SndInstData *)(range + 2))[cursor->subNo];
                    cursor->subNo++;
                    return 1;
                }
                break;
            }
            case 17: { /* up to 8 limits, 0 ending the list, and an entry for each */
                unsigned char *limits = (unsigned char *)bank + (value >> 8);
                while (cursor->subNo < 8) {
                    if (limits[cursor->subNo] == 0) {
                        break;
                    }
                    {
                        *inst = ((SndInstData *)(limits + 8))[cursor->subNo];
                        cursor->subNo++;
                        return 1;
                    }
                }
                break;
            }
        }
        cursor->instNo++;
        cursor->subNo = 0;
    }
    return 0;
}
