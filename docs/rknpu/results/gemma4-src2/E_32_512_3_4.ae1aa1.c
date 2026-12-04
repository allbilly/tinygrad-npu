typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void E_32_512_3_4(unsigned char* restrict args_32) {
  unsigned long val0 = (*(((unsigned long*)(args_32))+0));
  unsigned long val1 = (*(((unsigned long*)(args_32))+1));
  unsigned long val2 = (*(((unsigned long*)(args_32))+2));
  unsigned long val3 = (*(((unsigned long*)(args_32))+3));
  for (int Lidx0 = 0; Lidx0 < 32; Lidx0++) {
    float4 val4 = (*((float4*)((((float*)(val2))+(Lidx0<<2)))));
    for (int Lidx1 = 0; Lidx1 < 512; Lidx1++) {
      int alu0 = (Lidx1*3);
      int alu1 = ((Lidx0*6144)+alu0);
      int alu2 = (alu1+1);
      float val5 = (*(((float*)(val1))+alu2));
      int alu3 = (alu1+1536);
      float val6 = (*(((float*)(val1))+alu3));
      int alu4 = (alu1+1537);
      float val7 = (*(((float*)(val1))+alu4));
      int alu5 = (alu1+1538);
      float val8 = (*(((float*)(val1))+alu5));
      int alu6 = (alu1+2);
      float val9 = (*(((float*)(val1))+alu6));
      int alu7 = (alu1+3072);
      float val10 = (*(((float*)(val1))+alu7));
      int alu8 = (alu1+3073);
      float val11 = (*(((float*)(val1))+alu8));
      int alu9 = (alu1+3074);
      float val12 = (*(((float*)(val1))+alu9));
      int alu10 = (alu1+4608);
      float val13 = (*(((float*)(val1))+alu10));
      int alu11 = (alu1+4609);
      float val14 = (*(((float*)(val1))+alu11));
      int alu12 = (alu1+4610);
      float val15 = (*(((float*)(val1))+alu12));
      float val16 = (*(((float*)(val1))+alu1));
      float val17 = (*(((float*)(val3))+(alu0+1)));
      float val18 = (*(((float*)(val3))+(alu0+2)));
      float val19 = (*(((float*)(val3))+alu0));
      *(((float*)(val0))+alu2) = ((val5/val4[0])*val17);
      *(((float*)(val0))+alu3) = ((val6/val4[1])*val19);
      *(((float*)(val0))+alu4) = ((val7/val4[1])*val17);
      *(((float*)(val0))+alu5) = ((val8/val4[1])*val18);
      *(((float*)(val0))+alu6) = ((val9/val4[0])*val18);
      *(((float*)(val0))+alu7) = ((val10/val4[2])*val19);
      *(((float*)(val0))+alu8) = ((val11/val4[2])*val17);
      *(((float*)(val0))+alu9) = ((val12/val4[2])*val18);
      *(((float*)(val0))+alu10) = ((val13/val4[3])*val19);
      *(((float*)(val0))+alu11) = ((val14/val4[3])*val17);
      *(((float*)(val0))+alu12) = ((val15/val4[3])*val18);
      *(((float*)(val0))+alu1) = ((val16/val4[0])*val19);
    }
  }
}
