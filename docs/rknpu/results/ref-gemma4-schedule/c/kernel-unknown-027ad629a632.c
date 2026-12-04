
void E_280_48_32_8_4(signed char* restrict data0_13762560, unsigned char* restrict data1_13798400) {
  for (int Lidx0 = 0; Lidx0 < 280; Lidx0++) {
    int alu0 = (Lidx0*49152);
    for (int Lidx1 = 0; Lidx1 < 48; Lidx1++) {
      for (int Lidx2 = 0; Lidx2 < 32; Lidx2++) {
        for (int Lidx3 = 0; Lidx3 < 8; Lidx3++) {
          int alu1 = (Lidx3<<2);
          int alu2 = ((Lidx1<<5)+alu1+(Lidx2*1536)+alu0);
          unsigned char val0 = (*(data1_13798400+(alu2+35840)));
          unsigned char val1 = (*(data1_13798400+(alu2+35841)));
          unsigned char val2 = (*(data1_13798400+(alu2+35842)));
          unsigned char val3 = (*(data1_13798400+(alu2+35843)));
          int alu3 = ((Lidx2<<5)+alu1+(Lidx1<<10)+alu0);
          *(data0_13762560+(alu3+1)) = __builtin_bit_cast(signed char, (unsigned char)(val1));
          *(data0_13762560+(alu3+2)) = __builtin_bit_cast(signed char, (unsigned char)(val2));
          *(data0_13762560+(alu3+3)) = __builtin_bit_cast(signed char, (unsigned char)(val3));
          *(data0_13762560+alu3) = __builtin_bit_cast(signed char, (unsigned char)(val0));
        }
      }
    }
  }
}
