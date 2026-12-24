/* Ov002_CountFaceUpMonstersOfAttribute: thunk — tail-call Ov002_CountFaceUpMonstersOfAttributeExcept with r2=~0x0.
 *
 *     ldr ip, =
 *     mvn r2, #0x0
 *     bx  ip
 */

extern int Ov002_CountFaceUpMonstersOfAttributeExcept(int player, int attr, int exclude);

int Ov002_CountFaceUpMonstersOfAttribute(int player, int attr) {
    return Ov002_CountFaceUpMonstersOfAttributeExcept(player, attr, -1);
}
