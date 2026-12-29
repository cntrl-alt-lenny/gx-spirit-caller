#include "../game/ov002_animation.h"
#include "game/ov002_display_cards.h"
#include <runtime/stdio.h>
#include <runtime/string.h>

#include "../game/ov002_mini_monster.h"
extern char *Ov002_GetMiniMonsterInfo(int unused, int cardId, int allowFallback, int player,
        int slot);
extern int gOv002_MiniMonsterFrameOrder3[], gOv002_MelchidFrameSequence[], gOv002_MiniMonsterDefaultFrames[];
extern char gOv002_MiniMonsterFixedAttackSuffix[];
extern char gOv002_MiniMonsterOpposingAttackSuffix[];
extern char gOv002_MiniMonsterOpposingAttackFormat[];
extern char gOv002_MiniMonsterFirstFrameSuffix[];
extern char gOv002_MiniMonsterOwnAttackCycleSuffix[];
extern char gOv002_MiniMonsterOwnAttackFormat[];
extern char gOv002_MiniMonsterDefenceSuffix[];
extern char gOv002_MiniMonsterOpposingDefenceSuffix[];
extern char gOv002_MiniMonsterOpposingDefenceFormat[];
extern char gOv002_MiniMonsterOwnDefenceAlt[];
extern char gOv002_MiniMonsterOwnDefenceFormat[];
extern char gOv002_MiniMonsterPathFormat[];

int Ov002_MakeMiniMonsterPath(Ov002Animation *effects, int id, int attackPosition, int opposing,
        char *out, int player, int slotOrForced) {
    char suffix[8];
    MiniMonster *entry;
    int result = -1;
    int count;
    int frame;

    entry = (MiniMonster *)Ov002_GetMiniMonsterInfo((int)effects, id, 1, player, slotOrForced);
    if (attackPosition == 0 && (entry->flags & MINI_USE_ATTACK)) {
        slotOrForced = 1;
    } else {
        slotOrForced = 0;
    }
    if (attackPosition != 0 || slotOrForced != 0) {
        if (opposing != 0) {
            int flags = entry->flags;
            if (flags & MINI_FIXED_ATTACK) {
                if (effects->tick % 40 == 0) {
                    sprintf(suffix, gOv002_MiniMonsterFixedAttackSuffix);
                    result = 256;
                }
            } else if (flags & MINI_OPPOSING_ATTACK_CYCLE) {
                if (effects->tick % 40 == 0) {
                    sprintf(suffix, gOv002_MiniMonsterOpposingAttackSuffix);
                    result = effects->tick / 40 % 2 + 256;
                }
            } else {
                count = entry->opposingAttack;
                if (count == 3) {
                    frame = -1;
                    switch (id) {
                    case SATELLITE_CANNON:
                        if (effects->tick % 30 == 0) {
                            frame = gOv002_MiniMonsterFrameOrder3[effects->tick / 30 % 3];
                        }
                        break;
                    case TRIBE_INFECTING_VIRUS:
                        if (effects->tick % 10 == 0) {
                            frame = gOv002_MiniMonsterFrameOrder3[effects->tick / 10 % 3];
                        }
                        break;
                    case KING_OF_THE_SWAMP:
                    case GYROID:
                    case UFOROID:
                        if (effects->tick % 20 == 0) {
                            frame = gOv002_MiniMonsterFrameOrder3[effects->tick / 20 % 3];
                        }
                        break;
                    case MELCHID_THE_FOUR_FACE_BEAST:
                        if (effects->tick % 20 == 0) {
                            frame = gOv002_MelchidFrameSequence[effects->tick / 20 % 4];
                        }
                        break;
                    default:
                        if (effects->tick % 20 == 0) {
                            frame = gOv002_MiniMonsterDefaultFrames[effects->tick / 20 % 4];
                        }
                        break;
                    }
                    if (frame >= 0) {
                        if (slotOrForced != 0 && (flags & MINI_FIRST_FRAME)) {
                            frame = 0;
                        }
                        sprintf(suffix, gOv002_MiniMonsterOpposingAttackFormat, frame + 1);
                        if (frame == 0 && (entry->flags & MINI_FIRST_FRAME)) {
                            strcat(suffix, gOv002_MiniMonsterFirstFrameSuffix);
                        }
                        result = 0;
                    }
                } else if (effects->tick % 40 == 0) {
                    frame = effects->tick / 40 % count;
                    if (slotOrForced != 0 && (flags & MINI_FIRST_FRAME)) {
                        frame = 0;
                    }
                    sprintf(suffix, gOv002_MiniMonsterOpposingAttackFormat, count == 1 ? frame : frame + 1);
                    if (frame == 0 && (entry->flags & MINI_FIRST_FRAME)) {
                        strcat(suffix, gOv002_MiniMonsterFirstFrameSuffix);
                    }
                    result = 0;
                }
            }
        } else {
            int flags = entry->flags;
            if (flags & MINI_FIXED_ATTACK) {
                if (effects->tick % 40 == 0) {
                    sprintf(suffix, gOv002_MiniMonsterFixedAttackSuffix);
                    result = 257;
                }
            } else if (flags & MINI_OWN_ATTACK_CYCLE) {
                if (effects->tick % 40 == 0) {
                    sprintf(suffix, gOv002_MiniMonsterOwnAttackCycleSuffix);
                    result = effects->tick / 40 % 2 + 256;
                }
            } else {
                count = entry->ownAttack;
                if (count == 3) {
                    frame = -1;
                    switch (id) {
                    case SATELLITE_CANNON:
                        if (effects->tick % 30 == 0) {
                            frame = gOv002_MiniMonsterFrameOrder3[effects->tick / 30 % 3];
                        }
                        break;
                    case TRIBE_INFECTING_VIRUS:
                        if (effects->tick % 10 == 0) {
                            frame = gOv002_MiniMonsterFrameOrder3[effects->tick / 10 % 3];
                        }
                        break;
                    case KING_OF_THE_SWAMP:
                    case GYROID:
                    case UFOROID:
                        if (effects->tick % 20 == 0) {
                            frame = gOv002_MiniMonsterFrameOrder3[effects->tick / 20 % 3];
                        }
                        break;
                    case MELCHID_THE_FOUR_FACE_BEAST:
                        if (effects->tick % 20 == 0) {
                            frame = gOv002_MelchidFrameSequence[effects->tick / 20 % 4];
                        }
                        break;
                    default:
                        if (effects->tick % 20 == 0) {
                            frame = gOv002_MiniMonsterDefaultFrames[effects->tick / 20 % 4];
                        }
                        break;
                    }
                    if (frame >= 0) {
                        if (slotOrForced != 0 && (flags & MINI_FIRST_FRAME)) {
                            frame = 0;
                        }
                        sprintf(suffix, gOv002_MiniMonsterOwnAttackFormat, frame + 1);
                        if (frame == 0 && (entry->flags & MINI_FIRST_FRAME)) {
                            strcat(suffix, gOv002_MiniMonsterFirstFrameSuffix);
                        }
                        result = 0;
                    }
                } else if (effects->tick % 40 == 0) {
                    frame = effects->tick / 40 % count;
                    if (slotOrForced != 0 && (flags & MINI_FIRST_FRAME)) {
                        frame = 0;
                    }
                    sprintf(suffix, gOv002_MiniMonsterOwnAttackFormat, count == 1 ? frame : frame + 1);
                    if (frame == 0 && (entry->flags & MINI_FIRST_FRAME)) {
                        strcat(suffix, gOv002_MiniMonsterFirstFrameSuffix);
                    }
                    result = 0;
                }
            }
        }
    } else {
        if (opposing != 0) {
            if (entry->flags & MINI_FIXED_DEFENCE) {
                if (effects->tick % 40 == 0) {
                    sprintf(suffix, gOv002_MiniMonsterDefenceSuffix);
                    result = 256;
                }
            } else if (entry->flags & MINI_OPPOSING_DEFENCE_CYCLE) {
                if (effects->tick % 40 == 0) {
                    sprintf(suffix, gOv002_MiniMonsterOpposingDefenceSuffix);
                    result = effects->tick / 40 % 2 + 256;
                }
            } else {
                count = entry->opposingDefence;
                if (count == 3) {
                    if (effects->tick % 20 == 0) {
                        sprintf(suffix, gOv002_MiniMonsterOpposingDefenceFormat, gOv002_MiniMonsterDefaultFrames[effects->tick /
                                20 % 4] + 1);
                        result = 0;
                    }
                } else if (effects->tick % 40 == 0) {
                    frame = effects->tick / 40 % count;
                    sprintf(suffix, gOv002_MiniMonsterOpposingDefenceFormat, count == 1 ? frame : frame + 1);
                    result = 0;
                }
            }
        } else {
            if (entry->flags & MINI_FIXED_DEFENCE) {
                if (effects->tick % 40 == 0) {
                    sprintf(suffix, gOv002_MiniMonsterDefenceSuffix);
                    result = 257;
                }
            } else if (entry->flags & MINI_OWN_DEFENCE_CYCLE) {
                if (effects->tick % 40 == 0) {
                    sprintf(suffix, gOv002_MiniMonsterOwnDefenceAlt);
                    result = effects->tick / 40 % 2 + 256;
                }
            } else {
                count = entry->ownDefence;
                if (count == 3) {
                    if (effects->tick % 20 == 0) {
                        sprintf(suffix, gOv002_MiniMonsterOwnDefenceFormat, gOv002_MiniMonsterDefaultFrames[effects->tick /
                                20 % 4] + 1);
                        result = 0;
                    }
                } else if (effects->tick % 40 == 0) {
                    frame = effects->tick / 40 % count;
                    sprintf(suffix, gOv002_MiniMonsterOwnDefenceFormat, count == 1 ? frame : frame + 1);
                    result = 0;
                }
            }
        }
    }
    if (result >= 0) {
        sprintf(out, gOv002_MiniMonsterPathFormat, entry->id, suffix);
    }
    return result;
}
