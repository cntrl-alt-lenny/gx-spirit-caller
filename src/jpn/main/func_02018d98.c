/* func_02018d98: SysWork stride-24 entry, bit 0 of f16. */
extern char *GetSystemWork(void);
extern int Duelist_GetPerson(int);
int func_02018d98(int a0)
{
  int new_var2;
  char *sys = GetSystemWork();
  int k = Duelist_GetPerson(a0);
  unsigned int new_var3;
  int new_var;
  unsigned v = *((unsigned *) ((sys + ((k - 1) * 24)) + 16));
  new_var2 = (new_var = 31);
  new_var3 = new_var;
  return (v << new_var2) >> new_var3;
}
