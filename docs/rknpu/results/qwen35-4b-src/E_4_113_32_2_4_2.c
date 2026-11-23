
void E_4_113_32_2_4_2(unsigned char* restrict args_48) {
  int val0 = (*(((int*)(args_48))+10));
  unsigned long val1 = (*(((unsigned long*)(args_48))+0));
  unsigned long val2 = (*(((unsigned long*)(args_48))+1));
  unsigned long val3 = (*(((unsigned long*)(args_48))+2));
  unsigned long val4 = (*(((unsigned long*)(args_48))+3));
  unsigned long val5 = (*(((unsigned long*)(args_48))+4));
  for (int Lidx1 = 0; Lidx1 < 4; Lidx1++) {
    for (int Lidx2 = 0; Lidx2 < 113; Lidx2++) {
      int alu0 = (Lidx2<<8);
      _Bool alu1 = (63<Lidx2);
      _Bool alu2 = (Lidx2<64);
      for (int Lidx3_1 = 0; Lidx3_1 < 32; Lidx3_1++) {
        int alu3 = (alu0+Lidx3_1+(Lidx1*28928));
        float val6 = (*(((float*)(val2))+(alu3+128)));
        float val7 = (*(((float*)(val2))+(alu3+160)));
        float val8 = (*(((float*)(val2))+(alu3+192)));
        float val9 = (*(((float*)(val2))+(alu3+224)));
        float val10 = (*(((float*)(val2))+(alu3+32)));
        float val11 = (*(((float*)(val2))+(alu3+64)));
        float val12 = (*(((float*)(val2))+(alu3+96)));
        float val13 = (*(((float*)(val2))+alu3));
        int alu4 = ((val0<<6)+(Lidx2<<6)+Lidx3_1);
        float val14 = (*(((float*)(val3))+(alu4+32)));
        float val15 = (*(((float*)(val3))+alu4));
        int alu5 = ((Lidx1<<8)+Lidx3_1+(Lidx2*10240));
        float val16 = (alu1?*(((float*)(val5))+(alu5+-646144)):0.0f);
        float val17 = (alu2?*(((float*)(val4))+(alu5+9216)):val16);
        float val18 = (alu1?*(((float*)(val5))+(alu5+-646112)):0.0f);
        float val19 = (alu2?*(((float*)(val4))+(alu5+9248)):val18);
        float val20 = (alu1?*(((float*)(val5))+(alu5+-646080)):0.0f);
        float val21 = (alu2?*(((float*)(val4))+(alu5+9280)):val20);
        float val22 = (alu1?*(((float*)(val5))+(alu5+-646048)):0.0f);
        float val23 = (alu2?*(((float*)(val4))+(alu5+9312)):val22);
        float val24 = (alu1?*(((float*)(val5))+(alu5+-646016)):0.0f);
        float val25 = (alu2?*(((float*)(val4))+(alu5+9344)):val24);
        float val26 = (alu1?*(((float*)(val5))+(alu5+-645984)):0.0f);
        float val27 = (alu2?*(((float*)(val4))+(alu5+9376)):val26);
        float val28 = (alu1?*(((float*)(val5))+(alu5+-645952)):0.0f);
        float val29 = (alu2?*(((float*)(val4))+(alu5+9408)):val28);
        float val30 = (alu1?*(((float*)(val5))+(alu5+-645920)):0.0f);
        float val31 = (alu2?*(((float*)(val4))+(alu5+9440)):val30);
        int alu6 = ((val0<<8)+alu0+(Lidx1<<17)+Lidx3_1);
        int alu7 = ((((val0+Lidx2+(Lidx1<<9)+2048)&4095)<<8)+Lidx3_1);
        *(((__fp16*)(val1))+(alu6+128)) = ((__fp16)(val6));
        *(((__fp16*)(val1))+(alu6+160)) = ((__fp16)(val7));
        *(((__fp16*)(val1))+(alu6+192)) = ((__fp16)(val8));
        *(((__fp16*)(val1))+(alu6+224)) = ((__fp16)(val9));
        *(((__fp16*)(val1))+(alu6+32)) = ((__fp16)(((val10*val15)+(val13*val14))));
        *(((__fp16*)(val1))+(alu6+64)) = ((__fp16)(val11));
        *(((__fp16*)(val1))+(alu6+96)) = ((__fp16)(val12));
        *(((__fp16*)(val1))+alu6) = ((__fp16)(((val13*val15)-(val10*val14))));
        *(((__fp16*)(val1))+(alu7+128)) = ((__fp16)(val25));
        *(((__fp16*)(val1))+(alu7+160)) = ((__fp16)(val27));
        *(((__fp16*)(val1))+(alu7+192)) = ((__fp16)(val29));
        *(((__fp16*)(val1))+(alu7+224)) = ((__fp16)(val31));
        *(((__fp16*)(val1))+(alu7+32)) = ((__fp16)(val19));
        *(((__fp16*)(val1))+(alu7+64)) = ((__fp16)(val21));
        *(((__fp16*)(val1))+(alu7+96)) = ((__fp16)(val23));
        *(((__fp16*)(val1))+alu7) = ((__fp16)(val17));
      }
    }
  }
}
