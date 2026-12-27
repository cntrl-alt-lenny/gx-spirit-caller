extern int Ov002_CanActivateWithFaceUpDragon(void *self);
int Ov002_CanActivateDragonsGunfire(void *arg0, int unused1) {
    return Ov002_CanActivateWithFaceUpDragon(arg0) ? 2 : 0;
}
