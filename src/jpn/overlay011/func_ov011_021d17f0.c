extern const signed char gOv011_PlaceList[][2];
extern const unsigned short gOv011_PlaceX[][57];
extern const unsigned short gOv011_PlaceY[][57];
void Ov011_GetPlaceCentre(int n, int *x, int *y) {
    int a, b;
    const signed char *p;
    int vx, vy;
    n--;
    p = gOv011_PlaceList[n];
    a = p[0] - 1;
    b = p[1] - 1;
    vx = gOv011_PlaceX[a][b * 2];
    vy = gOv011_PlaceY[a][b * 2];
    *x = vx << 12;
    *y = vy << 12;
}
