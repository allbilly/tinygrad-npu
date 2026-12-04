for(;row+8<=active_rows;row+=8) {
    int used[8];for(int i=0;i<8;i++)used[i]=total-active_rows+row+i+1;
    float p[8][512],maximum[8]={-__builtin_inff(),-__builtin_inff(),-__builtin_inff(),-__builtin_inff(),-__builtin_inff(),-__builtin_inff(),-__builtin_inff(),-__builtin_inff()};
    const float4 *q0=(const float4*)(query+(head*128+row+0)*256);
const float4 *q1=(const float4*)(query+(head*128+row+1)*256);
const float4 *q2=(const float4*)(query+(head*128+row+2)*256);
const float4 *q3=(const float4*)(query+(head*128+row+3)*256);
const float4 *q4=(const float4*)(query+(head*128+row+4)*256);
const float4 *q5=(const float4*)(query+(head*128+row+5)*256);
const float4 *q6=(const float4*)(query+(head*128+row+6)*256);
const float4 *q7=(const float4*)(query+(head*128+row+7)*256);
    for(int t=0;t<used[7];t++) {
      const half4 *source=(const half4*)(keys+t*256);float4 a0={0},a1={0},a2={0},a3={0},a4={0},a5={0},a6={0},a7={0};
      for(int c=0;c<64;c++) {float4 key=__builtin_convertvector(source[c],float4);a0=a0+q0[c]*key;
a1=a1+q1[c]*key;
a2=a2+q2[c]*key;
a3=a3+q3[c]*key;
a4=a4+q4[c]*key;
a5=a5+q5[c]*key;
a6=a6+q6[c]*key;
a7=a7+q7[c]*key;}
      if(t<used[0]) {float v=(((a0[0]+a0[1])+a0[2])+a0[3])*0x1.0000000000000p-4f;
    
    p[0][t]=v;if(v>maximum[0])maximum[0]=v;}
if(t<used[1]) {float v=(((a1[0]+a1[1])+a1[2])+a1[3])*0x1.0000000000000p-4f;
    
    p[1][t]=v;if(v>maximum[1])maximum[1]=v;}
if(t<used[2]) {float v=(((a2[0]+a2[1])+a2[2])+a2[3])*0x1.0000000000000p-4f;
    
    p[2][t]=v;if(v>maximum[2])maximum[2]=v;}
if(t<used[3]) {float v=(((a3[0]+a3[1])+a3[2])+a3[3])*0x1.0000000000000p-4f;
    
    p[3][t]=v;if(v>maximum[3])maximum[3]=v;}
if(t<used[4]) {float v=(((a4[0]+a4[1])+a4[2])+a4[3])*0x1.0000000000000p-4f;
    
    p[4][t]=v;if(v>maximum[4])maximum[4]=v;}
if(t<used[5]) {float v=(((a5[0]+a5[1])+a5[2])+a5[3])*0x1.0000000000000p-4f;
    
    p[5][t]=v;if(v>maximum[5])maximum[5]=v;}
if(t<used[6]) {float v=(((a6[0]+a6[1])+a6[2])+a6[3])*0x1.0000000000000p-4f;
    
    p[6][t]=v;if(v>maximum[6])maximum[6]=v;}
if(t<used[7]) {float v=(((a7[0]+a7[1])+a7[2])+a7[3])*0x1.0000000000000p-4f;
    
    p[7][t]=v;if(v>maximum[7])maximum[7]=v;}
    }
    
    for(int i=0;i<8;i++) {
      float sum=0;for(int t=0;t<used[i];t++) {p[i][t]=expf(p[i][t]-maximum[i]);sum+=p[i][t];}
      for(int t=0;t<used[i];t++)p[i][t]/=sum;
    }
    for(int i=0;i<8;i++) {
      for(int t=used[i];t<used[7];t++)p[i][t]=0;
    }
    for(int c=0;c<64;c+=2) {
      float4 a00={0},a01={0},a10={0},a11={0},a20={0},a21={0},a30={0},a31={0},a40={0},a41={0},a50={0},a51={0},a60={0},a61={0},a70={0},a71={0};
      for(int t=0;t<used[0];t++) {const half4 *value=(const half4*)(values+t*256);float4 v0=__builtin_convertvector(value[c+0],float4);
float4 v1=__builtin_convertvector(value[c+1],float4);a00=a00+v0*(float4)p[0][t];
a01=a01+v1*(float4)p[0][t];
a10=a10+v0*(float4)p[1][t];
a11=a11+v1*(float4)p[1][t];
a20=a20+v0*(float4)p[2][t];
a21=a21+v1*(float4)p[2][t];
a30=a30+v0*(float4)p[3][t];
a31=a31+v1*(float4)p[3][t];
a40=a40+v0*(float4)p[4][t];
a41=a41+v1*(float4)p[4][t];
a50=a50+v0*(float4)p[5][t];
a51=a51+v1*(float4)p[5][t];
a60=a60+v0*(float4)p[6][t];
a61=a61+v1*(float4)p[6][t];
a70=a70+v0*(float4)p[7][t];
a71=a71+v1*(float4)p[7][t];}
      for(int t=used[0];t<used[7];t++) {const half4 *value=(const half4*)(values+t*256);float4 v0=__builtin_convertvector(value[c+0],float4);
float4 v1=__builtin_convertvector(value[c+1],float4);if(t<used[0]) {a00=a00+v0*(float4)p[0][t];a01=a01+v1*(float4)p[0][t];}
if(t<used[1]) {a10=a10+v0*(float4)p[1][t];a11=a11+v1*(float4)p[1][t];}
if(t<used[2]) {a20=a20+v0*(float4)p[2][t];a21=a21+v1*(float4)p[2][t];}
if(t<used[3]) {a30=a30+v0*(float4)p[3][t];a31=a31+v1*(float4)p[3][t];}
if(t<used[4]) {a40=a40+v0*(float4)p[4][t];a41=a41+v1*(float4)p[4][t];}
if(t<used[5]) {a50=a50+v0*(float4)p[5][t];a51=a51+v1*(float4)p[5][t];}
if(t<used[6]) {a60=a60+v0*(float4)p[6][t];a61=a61+v1*(float4)p[6][t];}
if(t<used[7]) {a70=a70+v0*(float4)p[7][t];a71=a71+v1*(float4)p[7][t];}}
      ((float4*)(out+(head*128+row+0)*256))[c+0]=a00;
((float4*)(out+(head*128+row+0)*256))[c+1]=a01;
((float4*)(out+(head*128+row+1)*256))[c+0]=a10;
((float4*)(out+(head*128+row+1)*256))[c+1]=a11;
((float4*)(out+(head*128+row+2)*256))[c+0]=a20;
((float4*)(out+(head*128+row+2)*256))[c+1]=a21;
((float4*)(out+(head*128+row+3)*256))[c+0]=a30;
((float4*)(out+(head*128+row+3)*256))[c+1]=a31;
((float4*)(out+(head*128+row+4)*256))[c+0]=a40;
((float4*)(out+(head*128+row+4)*256))[c+1]=a41;
((float4*)(out+(head*128+row+5)*256))[c+0]=a50;
((float4*)(out+(head*128+row+5)*256))[c+1]=a51;
((float4*)(out+(head*128+row+6)*256))[c+0]=a60;
((float4*)(out+(head*128+row+6)*256))[c+1]=a61;
((float4*)(out+(head*128+row+7)*256))[c+0]=a70;
((float4*)(out+(head*128+row+7)*256))[c+1]=a71;
    }
  }