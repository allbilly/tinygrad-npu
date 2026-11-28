typedef int int4 __attribute__((aligned(4),ext_vector_type(4)));
void E_192_4(unsigned char* restrict args_16) {
  unsigned long val0 = (*(((unsigned long*)(args_16))+0));
  unsigned long val1 = (*(((unsigned long*)(args_16))+1));
  for (int Lidx0 = 0; Lidx0 < 192; Lidx0++) {
    int alu0 = (Lidx0<<2);
    int4 val2 = (*((int4*)((((int*)(val1))+alu0))));
    *((int4*)((((int*)(val0))+alu0))) = (int4){((val2[0]/6)-((int)((((val2[0]%6)!=0)&(val2[0]<0))))),((val2[1]/6)-((int)((((val2[1]%6)!=0)&(val2[1]<0))))),((val2[2]/6)-((int)((((val2[2]%6)!=0)&(val2[2]<0))))),((val2[3]/6)-((int)((((val2[3]%6)!=0)&(val2[3]<0)))))};
  }
}
