typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void E_2_256_4(unsigned char* restrict args_48) {
  int val0 = (*(((int*)(args_48))+10));
  unsigned long val1 = (*(((unsigned long*)(args_48))+0));
  unsigned long val2 = (*(((unsigned long*)(args_48))+1));
  unsigned long val3 = (*(((unsigned long*)(args_48))+2));
  unsigned long val4 = (*(((unsigned long*)(args_48))+3));
  unsigned long val5 = (*(((unsigned long*)(args_48))+4));
  for (int Lidx0 = 0; Lidx0 < 2; Lidx0++) {
    float4 val6 = (*((float4*)((((float*)(val3))+(Lidx0<<2)))));
    for (int Lidx1 = 0; Lidx1 < 256; Lidx1++) {
      int alu0 = ((Lidx0<<11)+Lidx1);
      float val7 = (*(((float*)(val2))+(alu0+1024)));
      float val8 = (*(((float*)(val2))+(alu0+1280)));
      float val9 = (*(((float*)(val2))+(alu0+1536)));
      float val10 = (*(((float*)(val2))+(alu0+1792)));
      float val11 = (*(((float*)(val2))+(alu0+256)));
      float val12 = (*(((float*)(val2))+(alu0+512)));
      float val13 = (*(((float*)(val2))+(alu0+768)));
      float val14 = (*(((float*)(val2))+alu0));
      float val15 = (*(((float*)(val4))+(Lidx1+256)));
      float val16 = (*(((float*)(val4))+Lidx1));
      int alu1 = ((val0<<9)+Lidx1);
      float val17 = (*(((float*)(val5))+(alu1+256)));
      float val18 = (*(((float*)(val5))+alu1));
      int alu2 = ((Lidx0<<10)+Lidx1);
      *(((float*)(val1))+(alu2+256)) = (((val12/val6[1])*val16*val18)-((val13/val6[1])*val15*val17));
      *(((float*)(val1))+(alu2+512)) = (((val7/val6[2])*val16*val18)-((val8/val6[2])*val15*val17));
      *(((float*)(val1))+(alu2+768)) = (((val9/val6[3])*val16*val18)-((val10/val6[3])*val15*val17));
      *(((float*)(val1))+alu2) = (((val14/val6[0])*val16*val18)-((val11/val6[0])*val15*val17));
    }
  }
}
