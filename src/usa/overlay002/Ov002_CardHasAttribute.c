/* Ov002_CardHasAttribute: `Card_GetAttribute(a) == b`. */

extern unsigned int Card_GetAttribute(int id);

int Ov002_CardHasAttribute(int a, int b) {
    return Card_GetAttribute(a) == b;
}
