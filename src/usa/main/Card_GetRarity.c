/* Card_GetRarity: return entry.w1 bit-field [22:20] (3 bits). Sibling of
 * Card_GetKind; see that file for the full w1 bit-field layout.
 */

typedef struct card_entry {
    unsigned int w0;
    unsigned int attr_a : 4;
    unsigned int attr_b : 4;
    unsigned int attr_c : 4;
    unsigned int attr_d : 3;
    unsigned int attr_e : 5;
    unsigned int attr_f : 3;
    unsigned int attr_g : 5;
    unsigned int _pad   : 4;
} card_entry_t;

extern card_entry_t *Card_GetData(int id);

unsigned int Card_GetRarity(int id) {
    return Card_GetData(id)->attr_f;
}
