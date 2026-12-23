struct Ov000Pair { char pad0[0x9c]; unsigned b0 : 8; unsigned b8 : 8; unsigned : 16; };

extern struct Ov000Pair data_ov000_021c9b38[];
extern int func_ov000_021ac7b0(struct Ov000Pair *p);

int func_ov000_021b2298(int *index) {
    return func_ov000_021ac7b0(&data_ov000_021c9b38[*index]) == 0;
}
