/* Ov002_CanActivateDSpirit: C-39b tag-check skip + helper + tail-call.
 *
 *   if (self->f2.tag6 != 0x23) {
 *       if (helper1(bit0, TAG) != 0) return 0;
 *   }
 *   return helper2(self, arg1);
 */

struct F0220d174_F2 {
    unsigned short bit0 : 1;
    unsigned short pad  : 5;
    unsigned short tag6 : 6;
    unsigned short rest : 4;
};
struct F0220d174_Self { unsigned short f0; struct F0220d174_F2 f2; };

extern int Ov002_CountFaceUpMonstersWhere(int player, int (*fn)(int));
struct Ov002Effect;
extern int Ov002_CanActivateSummonFromHandList(struct F0220d174_Self *effect, struct Ov002Effect *context);
extern int Card_IsDestinyHero(int id);

int Ov002_CanActivateDSpirit(struct F0220d174_Self *self, struct Ov002Effect *arg1) {
    if (self->f2.tag6 != 0x23) {
        if (Ov002_CountFaceUpMonstersWhere(self->f2.bit0, Card_IsDestinyHero) != 0) return 0;
    }
    return Ov002_CanActivateSummonFromHandList(self, arg1);
}
