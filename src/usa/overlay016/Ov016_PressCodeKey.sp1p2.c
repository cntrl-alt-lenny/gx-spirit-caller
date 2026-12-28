#include "../game/ov016_core.h"

static inline u64 joinWords(u32 high, u32 low) {
    return ((u64)high << 32) | low;
}

/* Does what a button of the page for a friend code stands for. OK checks the code: every digit has
 * to be there, it must be valid, not the player's own one and not known already. */
int Ov016_PressCodeKey(CodeInput *input, int button) {
    switch (button) {
    case BUTTON_BACK: {
        u32 planes = (REG_DISPCNT & PLANES_MASK) >> 8;

        REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK) | PLANES(planes & ~PLANE_BG1);
        planes = (REG_DB_DISPCNT & PLANES_MASK) >> 8;
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(planes & ~PLANE_OBJ);
        PLAY_SOUND(SOUND_RETURN);
        input->state = INPUT_DONE;
        break;
    }
    case BUTTON_LEFT:
        if (input->position > 0) {
            input->position--;
            PLAY_SOUND(SOUND_CURSOR);
        }
        break;
    case BUTTON_RIGHT:
        if (input->position < CODE_DIGITS - 1) {
            input->position++;
            PLAY_SOUND(SOUND_CURSOR);
        }
        break;
    case BUTTON_ERASE_ALL:
        input->position = 0;
        input->low = input->high = -1;
        PLAY_SOUND(SOUND_DECIDE);
        break;
    case BUTTON_OK: {
        Friend *friend;
        u16 groups[3];
        u64 entered = joinWords(input->high, input->low);
        u64 rest = entered;
        u64 code = 0;
        u64 power = 1;
        u64 own;
        int i, index;
        FriendMenuData *data = &gOv016_SceneState;

        for (i = 0; i < CODE_DIGITS; i++) {
            u64 digit = rest & 0xf;

            if (digit == NO_DIGIT) {
                PLAY_SOUND(SOUND_UNABLE);
                return 0;
            }
            rest >>= 4;
            code += digit * power;
            power *= 10;
        }
        own = joinWords(input->ownHigh, input->ownLow);
        if (own == entered) {
            PLAY_SOUND(SOUND_UNABLE);
            Ov016_OpenDialog(&gOv016_Dialog, DIALOG_OK, GameText_Get(TEXT_INVALID_CODE));
            return 0;
        }
        if (DWC_CheckFriendKey(&gSave_DwcUserData, code) == 0) {
            PLAY_SOUND(SOUND_UNABLE);
            Ov016_OpenDialog(&gOv016_Dialog, DIALOG_OK, GameText_Get(TEXT_INVALID_CODE));
            return 0;
        }

        friend = data->friends;
        for (index = 0; index < MAX_FRIENDS; index++, friend++) {
            if (code == DWC_GetFriendKey(friend)) {
                PLAY_SOUND(SOUND_UNABLE);
                Ov016_OpenDialog(&gOv016_Dialog, DIALOG_OK, GameText_Get(TEXT_CODE_KNOWN));
                return 0;
            }
            if (friend->isUsed == 0) {
                MI_CpuFill8(friend, 0, sizeof(Friend));
                break;
            }
        }
        if (index < MAX_FRIENDS) {
            DWC_CreateFriendKeyToken(&friend->key, code);
            /* Without the masks the function is shorter than the original. */
            Ov016_SplitFriendCode(groups, code & 0xffffffff, (code & 0xffffffff00000000ULL) >> 32);
            friend->nameLanguage = LANGUAGE_ENGLISH;
            OS_SPrintf(friend->name, gOv016_FriendCodeFormat, groups[2], groups[1], groups[0]);
            friend->lastMet = Save_NextLastMetNumber();
            friend->isUsed = 1;
            PLAY_SOUND(SOUND_DECIDE);
            Ov016_OpenDialog(&gOv016_Dialog, DIALOG_OK, GameText_Get(TEXT_CODE_RECORDED));
            input->friendAdded = data->friendsChanged = 1;
            return 0;
        }
        PLAY_SOUND(SOUND_UNABLE);
        Ov016_OpenDialog(&gOv016_Dialog, DIALOG_OK, GameText_Get(TEXT_ROSTER_FULL));
        return 0;
    }
    default: {
        u32 *word;
        int shift;

        if (input->position < 4) {
            shift = 3 - input->position;
            word = &input->high;
        } else {
            shift = 7 - (input->position - 4);
            word = &input->low;
        }
        shift *= 4;
        *word = (*word & ~(0xfu << shift)) | ((u32)(button - BUTTON_DIGITS) << shift);
        if (input->position == CODE_DIGITS - 1) {
            input->column = 3;      /* on to OK */
            input->row = 2;
        }
        if (input->position < CODE_DIGITS - 1) {
            input->position++;
        }
        PLAY_SOUND(SOUND_DECIDE);
        break;
    }
    }
    return 0;
}
