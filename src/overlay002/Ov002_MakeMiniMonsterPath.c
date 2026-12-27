#include "game/ov002_animation.h"
#include "game/ov002_display_cards.h"
#include <runtime/stdio.h>
#include <runtime/string.h>

typedef struct {
    short id;
    u8 opposingAttack, ownAttack, opposingDefence, ownDefence;
    u16 flags;
} MiniMonster;
extern int Ov002_GetMiniMonsterInfo(int unused, int cardId, int allowFallback, int player,
        int slot);
extern int data_ov002_022ccc1c[], data_ov002_022ccc28[], data_ov002_022ccc38[];
extern char data_ov002_022cd014[];
extern char data_ov002_022cd018[];
extern char data_ov002_022cd01c[];
extern char data_ov002_022cd024[];
extern char data_ov002_022cd028[];
extern char data_ov002_022cd02c[];
extern char data_ov002_022cd034[];
extern char data_ov002_022cd038[];
extern char data_ov002_022cd03c[];
extern char data_ov002_022cd044[];
extern char data_ov002_022cd048[];
extern char data_ov002_022cd050[];

int Ov002_MakeMiniMonsterPath(Ov002Animation *effects, int id, int attackPosition, int opposing,
        char *out, int player, int slotOrForced) {
    char suffix[8];
    MiniMonster *entry;
    int result = -1;
    int count;
    int frame;

    entry = (MiniMonster *)Ov002_GetMiniMonsterInfo((int)effects, id, 1, player, slotOrForced);
    if (attackPosition == 0 && (entry->flags & 1)) {
        slotOrForced = 1;
    } else {
        slotOrForced = 0;
    }
    if (attackPosition != 0 || slotOrForced != 0) {
        if (opposing != 0) {
            int flags = entry->flags;
            if (flags & 4) {
                if (effects->tick % 40 == 0) {
                    sprintf(suffix, data_ov002_022cd014);
                    result = 256;
                }
            } else if (flags & 16) {
                if (effects->tick % 40 == 0) {
                    sprintf(suffix, data_ov002_022cd018);
                    result = effects->tick / 40 % 2 + 256;
                }
            } else {
                count = entry->opposingAttack;
                if (count == 3) {
                    frame = -1;
                    switch (id) {
                    case SATELLITE_CANNON:
                        if (effects->tick % 30 == 0) {
                            frame = data_ov002_022ccc1c[effects->tick / 30 % 3];
                        }
                        break;
                    case TRIBE_INFECTING_VIRUS:
                        if (effects->tick % 10 == 0) {
                            frame = data_ov002_022ccc1c[effects->tick / 10 % 3];
                        }
                        break;
                    case KING_OF_THE_SWAMP:
                    case GYROID:
                    case UFOROID:
                        if (effects->tick % 20 == 0) {
                            frame = data_ov002_022ccc1c[effects->tick / 20 % 3];
                        }
                        break;
                    case MELCHID_THE_FOUR_FACE_BEAST:
                        if (effects->tick % 20 == 0) {
                            frame = data_ov002_022ccc28[effects->tick / 20 % 4];
                        }
                        break;
                    default:
                        if (effects->tick % 20 == 0) {
                            frame = data_ov002_022ccc38[effects->tick / 20 % 4];
                        }
                        break;
                    }
                    if (frame >= 0) {
                        if (slotOrForced != 0 && (flags & 2)) {
                            frame = 0;
                        }
                        sprintf(suffix, data_ov002_022cd01c, frame + 1);
                        if (frame == 0 && (entry->flags & 2)) {
                            strcat(suffix, data_ov002_022cd024);
                        }
                        result = 0;
                    }
                } else if (effects->tick % 40 == 0) {
                    frame = effects->tick / 40 % count;
                    if (slotOrForced != 0 && (flags & 2)) {
                        frame = 0;
                    }
                    sprintf(suffix, data_ov002_022cd01c, count == 1 ? frame : frame + 1);
                    if (frame == 0 && (entry->flags & 2)) {
                        strcat(suffix, data_ov002_022cd024);
                    }
                    result = 0;
                }
            }
        } else {
            int flags = entry->flags;
            if (flags & 4) {
                if (effects->tick % 40 == 0) {
                    sprintf(suffix, data_ov002_022cd014);
                    result = 257;
                }
            } else if (flags & 32) {
                if (effects->tick % 40 == 0) {
                    sprintf(suffix, data_ov002_022cd028);
                    result = effects->tick / 40 % 2 + 256;
                }
            } else {
                count = entry->ownAttack;
                if (count == 3) {
                    frame = -1;
                    switch (id) {
                    case SATELLITE_CANNON:
                        if (effects->tick % 30 == 0) {
                            frame = data_ov002_022ccc1c[effects->tick / 30 % 3];
                        }
                        break;
                    case TRIBE_INFECTING_VIRUS:
                        if (effects->tick % 10 == 0) {
                            frame = data_ov002_022ccc1c[effects->tick / 10 % 3];
                        }
                        break;
                    case KING_OF_THE_SWAMP:
                    case GYROID:
                    case UFOROID:
                        if (effects->tick % 20 == 0) {
                            frame = data_ov002_022ccc1c[effects->tick / 20 % 3];
                        }
                        break;
                    case MELCHID_THE_FOUR_FACE_BEAST:
                        if (effects->tick % 20 == 0) {
                            frame = data_ov002_022ccc28[effects->tick / 20 % 4];
                        }
                        break;
                    default:
                        if (effects->tick % 20 == 0) {
                            frame = data_ov002_022ccc38[effects->tick / 20 % 4];
                        }
                        break;
                    }
                    if (frame >= 0) {
                        if (slotOrForced != 0 && (flags & 2)) {
                            frame = 0;
                        }
                        sprintf(suffix, data_ov002_022cd02c, frame + 1);
                        if (frame == 0 && (entry->flags & 2)) {
                            strcat(suffix, data_ov002_022cd024);
                        }
                        result = 0;
                    }
                } else if (effects->tick % 40 == 0) {
                    frame = effects->tick / 40 % count;
                    if (slotOrForced != 0 && (flags & 2)) {
                        frame = 0;
                    }
                    sprintf(suffix, data_ov002_022cd02c, count == 1 ? frame : frame + 1);
                    if (frame == 0 && (entry->flags & 2)) {
                        strcat(suffix, data_ov002_022cd024);
                    }
                    result = 0;
                }
            }
        }
    } else {
        if (opposing != 0) {
            if (entry->flags & 8) {
                if (effects->tick % 40 == 0) {
                    sprintf(suffix, data_ov002_022cd034);
                    result = 256;
                }
            } else if (entry->flags & 64) {
                if (effects->tick % 40 == 0) {
                    sprintf(suffix, data_ov002_022cd038);
                    result = effects->tick / 40 % 2 + 256;
                }
            } else {
                count = entry->opposingDefence;
                if (count == 3) {
                    if (effects->tick % 20 == 0) {
                        sprintf(suffix, data_ov002_022cd03c, data_ov002_022ccc38[effects->tick /
                                20 % 4] + 1);
                        result = 0;
                    }
                } else if (effects->tick % 40 == 0) {
                    frame = effects->tick / 40 % count;
                    sprintf(suffix, data_ov002_022cd03c, count == 1 ? frame : frame + 1);
                    result = 0;
                }
            }
        } else {
            if (entry->flags & 8) {
                if (effects->tick % 40 == 0) {
                    sprintf(suffix, data_ov002_022cd034);
                    result = 257;
                }
            } else if (entry->flags & 128) {
                if (effects->tick % 40 == 0) {
                    sprintf(suffix, data_ov002_022cd044);
                    result = effects->tick / 40 % 2 + 256;
                }
            } else {
                count = entry->ownDefence;
                if (count == 3) {
                    if (effects->tick % 20 == 0) {
                        sprintf(suffix, data_ov002_022cd048, data_ov002_022ccc38[effects->tick /
                                20 % 4] + 1);
                        result = 0;
                    }
                } else if (effects->tick % 40 == 0) {
                    frame = effects->tick / 40 % count;
                    sprintf(suffix, data_ov002_022cd048, count == 1 ? frame : frame + 1);
                    result = 0;
                }
            }
        }
    }
    if (result >= 0) {
        sprintf(out, data_ov002_022cd050, entry->id, suffix);
    }
    return result;
}
