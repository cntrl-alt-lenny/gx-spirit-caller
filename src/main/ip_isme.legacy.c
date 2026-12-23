extern int data_0219ef1c;
extern int is_broadcast(int a);
extern int is_multicast(unsigned int a);
int ip_isme(int address)
{
    int result = 1;
    int third = 1;
    int second = 1;
    int first = 1;
    if (data_0219ef1c != 0 && address != data_0219ef1c) first = 0;
    if (first == 0 && address != 0x7f000001) second = 0;
    if (second == 0 && is_broadcast(address) == 0) third = 0;
    if (third == 0 && is_multicast(address) == 0) result = 0;
    return result;
}
