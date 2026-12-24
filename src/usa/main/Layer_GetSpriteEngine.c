/* Layer_GetSpriteEngine: 2-case lookup. x==4 → 1, x==9 → 2, else 3. */

int Layer_GetSpriteEngine(int x) {
    switch (x) {
    case 4: return 1;
    case 9: return 2;
    }
    return 3;
}
