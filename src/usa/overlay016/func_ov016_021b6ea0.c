#include "../game/ov016_core.h"

/* 0x3f4 behind this is FriendMenuData.friendsChanged. data->friendsChanged gives the same bytes,
 * but refers to another label than the original. */
extern char data_ov016_021ba5e0[];

/* Erases the chosen friend: the ones behind move up. Then the rows are drawn again; without
 * friends the roster closes. */
void Ov016_EraseFriend(Roster *roster) {
    FriendMenuData *data = &gOv016_SceneState;
    Friend *friend;
    int i;

    i = roster->top + roster->cursor;
    friend = &gOv016_Friends[i];
    *(int *)(data_ov016_021ba5e0 + 0x3f4) = 1;
    for (; i < roster->count; i++, friend++) {
        if (i == roster->count - 1) {
            MI_CpuFill8(friend, 0, sizeof(Friend));
        } else {
            func_02094688(friend + 1, friend, sizeof(Friend));
        }
    }
    if (--roster->count == 0) {
        u32 planes = (REG_DB_DISPCNT & PLANES_MASK) >> 8;

        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(planes & ~PLANE_OBJ);
        PLAY_SOUND(SOUND_RETURN);
        roster->state = ROSTER_GOING;
    } else {
        int count;

        roster->cursor = 0;
        roster->top = 0;
        Ov016_SetScrollBar(roster);
        count = roster->count;
        if (count > ROWS) {
            friend = data->friends;
            for (i = 0; i < SHOWN_ROWS(roster) + 1; friend++, i++) {
                Ov016_DrawRosterRow(roster, friend, i, gOv016_TextBuffer, gOv016_NameBuffer);
            }
        } else {
            if (count < ROWS) {
                /* The plate behind the last row. */
                MIi_CpuClearFast(0, G2S_GetBG2ScrPtr() + MAP_AT(0, count * 3 + 1),
                    3 * MAP_COLUMNS * sizeof(u16));
            }
            friend = data->friends;
            for (i = 0; i < SHOWN_ROWS(roster); friend++, i++) {
                Ov016_DrawRosterRow(roster, friend, i, gOv016_TextBuffer, gOv016_NameBuffer);
            }
        }
        SHOW_FRIEND(roster->top + roster->cursor);
    }
    roster->unk24 = roster->cursor;
}
