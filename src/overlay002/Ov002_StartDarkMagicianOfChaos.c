/* Return -1 if Ov002_CanActivateWithListableCard fails. */
extern int Ov002_CanActivateWithListableCard(void *effect, int arg1);
extern int Ov002_StartOptionalActivation(void *effect, int previous);

int Ov002_StartDarkMagicianOfChaos(void *arg0, int arg1) {
    if (Ov002_CanActivateWithListableCard(arg0, arg1) == 0)
        return -1;
    return Ov002_StartOptionalActivation(arg0, arg1);
}
