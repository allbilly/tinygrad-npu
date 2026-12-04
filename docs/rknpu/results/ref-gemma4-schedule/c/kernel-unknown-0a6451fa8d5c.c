typedef unsigned long long U64;
    int gpt2_decode_loop(int *out,int token,int position,int count,U64 *stats,U64 *done) {
      for(int j=0;j<2656;j++)stats[j]=0;
      *done=0;
      for(int i=0;i<count;i++) {
        U64 current[2656]={0};
        int error=((int(*)(long long,long long,U64*))545319981056ULL)(position+i,token,current);
        for(int j=0;j<2656;j++)stats[j]+=current[j];
        if(error)return error;
        token=*((volatile int*)546486984704ULL);
        if(token<0 || token>=262144)return 3000000;
        out[i]=token;(*done)++;
        if(token==1 || token==106)break;
      }
      return 0;
    }