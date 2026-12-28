/* Ov002_CountFaceUpMonstersOfType: thunk — tail-call Ov002_CountFaceUpMonstersOfTypeExcept with r2=~0x0.
 *
 *     ldr ip, =
 *     mvn r2, #0x0
 *     bx  ip
 */

extern int Ov002_CountFaceUpMonstersOfTypeExcept(int player, int type, int exceptSlot);

int Ov002_CountFaceUpMonstersOfType(int player, int attr) {
    return Ov002_CountFaceUpMonstersOfTypeExcept(player, attr, -1);
}
