typedef int s32;

extern char data_ov002_022ce1a8[];
extern s32 Ov002_CanActivateWithDistinctChainIds(s32 a, s32 b);

s32 Ov002_CanActivateMysticalWindTyphoon(s32 a, s32 b)
{
    if (*(s32 *)(data_ov002_022ce1a8 + 0x484) + 1 < 3) {
        return 0;
    }
    return Ov002_CanActivateWithDistinctChainIds(a, b) != 0;
}
