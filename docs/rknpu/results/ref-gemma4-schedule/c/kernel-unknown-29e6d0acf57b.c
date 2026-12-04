typedef float F4 __attribute__((ext_vector_type(4),aligned(1)));
 typedef signed char C4 __attribute__((ext_vector_type(4),aligned(1)));
 typedef __fp16 H4 __attribute__((ext_vector_type(4),aligned(1)));
 void cpu_packed_q8_embedding(__fp16 *out,const unsigned char *table,const int *ids,const int *count) {
  int active=*count;
  if(active<1 || active>128){for(int j=0;j<1146880;j++)out[j]=0;return;}
  for(int row=0;row<128;row++){
   int token=row<active?ids[row]:-1;
   if(token<0 || token>=262144){for(int j=0;j<8960;j++)out[row*8960+j]=0;continue;}
   const unsigned char *p=table+(unsigned long)token*9520;
   for(int block=0;block<280;block++){
    float scale=(float)*(const __fp16*)(p+block*34);
    for(int j=0;j<32;j+=4){
     F4 value=__builtin_convertvector(*(const C4*)(p+block*34+2+j),F4)*(F4){scale,scale,scale,scale};
     *(H4*)(out+row*8960+block*32+j)=__builtin_convertvector(value,H4);
    }
   }
  }
 }