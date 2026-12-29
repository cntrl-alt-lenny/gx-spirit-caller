#include "game/ov002_ai_cards.h"
#include "../game/card_tests.h"

int Card_IsCyberDragonOrProto(int id) {
    return id == CYBER_DRAGON || id == PROTO_CYBER_DRAGON;
}
