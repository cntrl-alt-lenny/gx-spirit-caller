#include "game/card_ids.h"
#include "../game/card_tests.h"

int Card_IsCyberDragonOrProto(int id) {
    return id == CYBER_DRAGON || id == PROTO_CYBER_DRAGON;
}
