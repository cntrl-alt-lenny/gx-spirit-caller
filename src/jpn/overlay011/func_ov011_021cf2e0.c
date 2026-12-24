extern unsigned int Ov011_GetSlotKind(int arg0);
extern int Ov011_GetSlotPlace(int arg0);

int Ov011_IsPlaceWithScene(int arg0) {
    if (Ov011_GetSlotKind(arg0) == 1) {
        switch (Ov011_GetSlotPlace(arg0)) {
        case 1:
        case 3:
            return 1;
        }
    }
    return 0;
}
