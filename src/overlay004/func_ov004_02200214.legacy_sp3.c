#include "ov004_wifi.h"

typedef struct Node {
    struct Node *next;
    struct Node *prev;
} Node;

typedef struct {
    char unk0[8];
    Node list;
} Owner;

void func_ov004_02200214(Owner *owner, Node *node) {
    func_ov004_02200224(&owner->list, node);
}
