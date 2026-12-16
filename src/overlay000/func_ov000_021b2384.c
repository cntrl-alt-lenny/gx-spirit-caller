struct Ov000Pair { char pad0[0x9c]; unsigned b0 : 8; unsigned b8 : 8; unsigned : 16; };

extern struct Ov000Pair data_ov000_021c9c18[];
extern int func_ov000_021ac890(struct Ov000Pair *p);

int func_ov000_021b2384(int *index) {
    return func_ov000_021ac890(&data_ov000_021c9c18[*index]) == 0;
}
