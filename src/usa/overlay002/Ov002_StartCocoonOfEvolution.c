/* ldr r0, [pc, #N]; ldr r0, [r0, #3440]; mov r1, #17; mov r2, #1
 *   bl Ov002_QueueSetPlayerFlag(*(data + 3440), 17, 1)
 *   mov r0, #1; pop
 */

extern char data_ov002_022d008c[];
extern void Ov002_QueueSetPlayerFlag(void *player, int bit, int enabled);

int Ov002_StartCocoonOfEvolution(void) {
    Ov002_QueueSetPlayerFlag(((void **)data_ov002_022d008c)[860], 17, 1);
    return 1;
}
