typedef int int4 __attribute__((aligned(16),ext_vector_type(4)));
void E_32_4(int* restrict data0_128, int* restrict data1_512, const int start_pos_, const int toks_) {
  for (int Lidx0 = 0; Lidx0 < 32; Lidx0++) {
    int alu0 = (Lidx0<<2);
    int alu1 = (start_pos_+alu0);
    int val0 = ((alu0<toks_)?*(data1_512+(alu1&511)):0);
    int val1 = (((alu0+1)<toks_)?*(data1_512+((alu1+1)&511)):0);
    int val2 = (((alu0+2)<toks_)?*(data1_512+((alu1+2)&511)):0);
    int val3 = (((alu0+3)<toks_)?*(data1_512+((alu1+3)&511)):0);
    *((int4*)((data0_128+alu0))) = (int4){val0,val1,val2,val3};
  }
}
