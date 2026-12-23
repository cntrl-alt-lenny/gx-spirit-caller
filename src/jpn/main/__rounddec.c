typedef struct { unsigned char sign,pad; short exponent; unsigned char count,digits[32]; } Decimal;
extern int __must_round(Decimal *,int); extern void __dorounddecup(Decimal *,int);
void __rounddec(Decimal *p,int count) {
 int round;
 if(count<=0) return;
 if(count>=p->count) return;
 round=__must_round(p,count); p->count=count;
 if(round<0) return;
 __dorounddecup(p,count);
}
