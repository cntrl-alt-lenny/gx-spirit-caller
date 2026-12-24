/* Ov002_AddPlayerEffect: C-42 — sibling of Ov002_DestroyHandCard (different helper target). */

extern void Ov002_QueueAddSlotEffect(int player, int k, int a, int b, int c);

void Ov002_AddPlayerEffect(int player, int a, int b, int c) {
    Ov002_QueueAddSlotEffect(player, 11, a, b, c);
}
