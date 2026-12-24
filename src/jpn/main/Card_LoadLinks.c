/* Card_LoadLinks: helper(&data, 4, 0) + pool struct field write.
 *
 *     push {r3, lr}
 *     ldr r0, [pool0]    ; r0 = &data_020c6994 (array-decay address)
 *     mov r1, #4; mov r2, #0
 *     bl File_Load(&data, 4, 0)
 *     ldr r1, [pool1]    ; r1 = address of gCardData
 *     ldr r1, [r1, #0]   ; r1 = *pool (the actual ptr value)
 *     str r0, [r1, #0x38] ; *ptr->f38 = helper_ret
 *     pop
 */
struct F0202b410 {
    char pad[0x38];
    int f38;
};

extern char data_020c6994[];
extern struct F0202b410 *gCardData;
extern int File_Load(char *p, int n, int m);

void Card_LoadLinks(void) {
    gCardData->f38 = File_Load(data_020c6994, 4, 0);
}
