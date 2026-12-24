/* func_0201b650: SysWork stride-24 entry, low byte of f8. */
extern char *GetSystemWork(void);
extern int Duelist_GetPerson(int);
int func_0201b650(int a0)
{
  char *sys = GetSystemWork();
  int k = Duelist_GetPerson(a0);
  unsigned new_var;
  unsigned v = *((unsigned *) ((sys + ((k - 1) * 24)) + 8));
  k = v << 24;
  new_var = k;
  return new_var >> 24;
}
