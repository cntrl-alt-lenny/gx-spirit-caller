extern int Story_GetChapter(void);
extern int Story_GetPart(void);
extern unsigned int SysWork_GetDuelResult(void);
extern void *Ov000_LoadScript(int a, int b, int c, int d);
struct State { void *result; int pad[4]; unsigned int flags : 8; unsigned int rest : 24; };
void Story_LoadResultScript(struct State *state) {
    unsigned int kind = state->flags;
    unsigned int mode = SysWork_GetDuelResult();
    int a = Story_GetChapter();
    int b = Story_GetPart();
    state->result = Ov000_LoadScript(a, b, kind, mode + 2);
}
