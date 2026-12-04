
void E(__fp16* restrict data0_1, unsigned char* restrict data1_4) {
  unsigned char val0 = (*(data1_4+0));
  unsigned char val1 = (*(data1_4+1));
  unsigned char val2 = (*(data1_4+2));
  unsigned char val3 = (*(data1_4+3));
  *(data0_1+0) = ((__fp16)(__builtin_bit_cast(float, (unsigned int)((((unsigned int)(val0))+(((unsigned int)(val1))<<8u)+(((unsigned int)(val2))<<16u)+(((unsigned int)(val3))<<24u))))));
}
