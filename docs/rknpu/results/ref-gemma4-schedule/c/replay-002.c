typedef unsigned int U32;typedef unsigned long long U64;
    struct Sync {U32 flags,reserved;U64 object,offset,size;} __attribute__((packed));
    struct Submit {U32 flags,timeout,start,number,counter;int priority;U64 object,regcfg,base,user;
                   U32 mask;int fence;U32 subcores[10];} __attribute__((packed));
    typedef unsigned short Half8 __attribute__((aligned(1),ext_vector_type(8)));
static __attribute__((always_inline)) int all_finite_half(const unsigned short *src,unsigned long count) {
  unsigned long i=0;
  Half8 invalid=(Half8)0;
  for(;i+8<=count;i+=8) {
    Half8 bits=*(const Half8*)(src+i);
    invalid|=(bits&(Half8)0x7c00)==(Half8)0x7c00;
  }
  if(__builtin_reduce_or(invalid))return 0;
  for(;i<count;i++)if((src[i]&0x7c00)==0x7c00)return 0;
  return 1;
}static inline U64 now(void){long ts[2];((int(*)(int,void*))548221634704ULL)(1,ts);return (U64)ts[0]*1000000000ULL+ts[1];}int replay(void *input0,long long value0,long long value1,unsigned long long *stats) { stats[0]=stats[1]=0;
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122136064ULL),value1);
stats[2]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122136320ULL),value1);
stats[3]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122136576ULL),value1);
stats[4]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122136832ULL),value1);
stats[5]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122137088ULL),value1);
stats[6]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122137344ULL),value1);
stats[7]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122137600ULL),value1);
stats[8]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122137856ULL),value1);
stats[9]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122138112ULL),value1);
stats[10]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122138368ULL),value1);
stats[11]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122138624ULL),value1);
stats[12]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122138880ULL),value1);
stats[13]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122139136ULL),value1);
stats[14]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122139392ULL),value1);
stats[15]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122139648ULL),value1);
stats[16]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122139904ULL),value1);
stats[17]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122140160ULL),value1);
stats[18]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122140416ULL),value1);
stats[19]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122140672ULL),value1);
stats[20]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122140928ULL),value1);
stats[21]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122141184ULL),value1);
stats[22]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122141440ULL),value1);
stats[23]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122141696ULL),value1);
stats[24]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122141952ULL),value1);
stats[25]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122142208ULL),value1);
stats[26]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122142464ULL),value1);
stats[27]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122142720ULL),value1);
stats[28]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122142976ULL),value1);
stats[29]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122143232ULL),value1);
stats[30]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122143488ULL),value1);
stats[31]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122143744ULL),value1);
stats[32]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122144000ULL),value1);
stats[33]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122144256ULL),value1);
stats[34]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122144512ULL),value1);
stats[35]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122144768ULL),value1);
stats[36]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122145024ULL),value1);
stats[37]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122145280ULL),value1);
stats[38]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122145536ULL),value1);
stats[39]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122145792ULL),value1);
stats[40]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122146048ULL),value1);
stats[41]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122146304ULL),value1);
stats[42]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122146560ULL),value1);
stats[43]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122146816ULL),value1);
stats[44]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122147072ULL),value1);
stats[45]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122147328ULL),value1);
stats[46]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122147584ULL),value1);
stats[47]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122147840ULL),value1);
stats[48]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122148096ULL),value1);
stats[49]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122148352ULL),value1);
stats[50]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122148608ULL),value1);
stats[51]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122148864ULL),value1);
stats[52]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122149120ULL),value1);
stats[53]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122149376ULL),value1);
stats[54]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122149632ULL),value1);
stats[55]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122149888ULL),value1);
stats[56]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122150144ULL),value1);
stats[57]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122150400ULL),value1);
stats[58]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122150656ULL),value1);
stats[59]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122150912ULL),value1);
stats[60]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122151168ULL),value1);
stats[61]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122151424ULL),value1);
stats[62]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122151680ULL),value1);
stats[63]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122151936ULL),value1);
stats[64]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122152192ULL),value1);
stats[65]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122152448ULL),value1);
stats[66]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122152704ULL),value1);
stats[67]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122152960ULL),value1);
stats[68]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122153216ULL),value1);
stats[69]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122153472ULL),value1);
stats[70]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122153728ULL),value1);
stats[71]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122153984ULL),value1);
stats[72]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122154240ULL),value1);
stats[73]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long,long long))545168388096ULL)(((void*)545122154496ULL),((char*)input0+0),value0,value1);
stats[74]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122155008ULL),((void*)541508294432ULL));
stats[75]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122158080ULL),((void*)541535458080ULL));
stats[76]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122161152ULL),((void*)541545909056ULL));
stats[77]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122164224ULL),((void*)541545915200ULL));
stats[78]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545122167296ULL),((void*)541514985248ULL));
stats[79]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545122167808ULL),((void*)541508293408ULL));
stats[80]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545122168320ULL),((void*)541545909024ULL));
stats[81]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122168576ULL),((void*)541545921344ULL));
stats[82]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122171648ULL),((void*)541469824768ULL));
stats[83]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122174720ULL),((void*)541496988416ULL));
stats[84]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122177792ULL),((void*)541507439392ULL));
stats[85]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122180864ULL),((void*)541507445536ULL));
stats[86]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545122183936ULL),((void*)541476515584ULL));
stats[87]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545122184448ULL),((void*)541469823744ULL));
stats[88]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545122184960ULL),((void*)541507439360ULL));
stats[89]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122185216ULL),((void*)541507451680ULL));
stats[90]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122188288ULL),((void*)541431355104ULL));
stats[91]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122191360ULL),((void*)541458518752ULL));
stats[92]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122194432ULL),((void*)541468969728ULL));
stats[93]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122197504ULL),((void*)541468975872ULL));
stats[94]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545122200576ULL),((void*)541438045920ULL));
stats[95]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545122201088ULL),((void*)541431354080ULL));
stats[96]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545122201600ULL),((void*)541468969696ULL));
stats[97]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122201856ULL),((void*)541468982016ULL));
stats[98]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122204928ULL),((void*)541392885440ULL));
stats[99]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122208000ULL),((void*)541420049088ULL));
stats[100]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122211072ULL),((void*)541430500064ULL));
stats[101]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122214144ULL),((void*)541430506208ULL));
stats[102]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545122217216ULL),((void*)541399576256ULL));
stats[103]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545122217728ULL),((void*)541392884416ULL));
stats[104]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545122218240ULL),((void*)541430500032ULL));
stats[105]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122218496ULL),((void*)541430512352ULL));
stats[106]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122221568ULL),((void*)541347312288ULL));
stats[107]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122224640ULL),((void*)541381579424ULL));
stats[108]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122227712ULL),((void*)541392030400ULL));
stats[109]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122230784ULL),((void*)541392036544ULL));
stats[110]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545122233856ULL),((void*)541360687776ULL));
stats[111]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545122234880ULL),((void*)541347310240ULL));
stats[112]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545122235904ULL),((void*)541392030368ULL));
stats[113]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122236160ULL),((void*)541392042688ULL));
stats[114]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122239232ULL),((void*)541308423808ULL));
stats[115]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122242304ULL),((void*)541335587456ULL));
stats[116]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122245376ULL),((void*)541346038432ULL));
stats[117]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122248448ULL),((void*)541346044576ULL));
stats[118]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545122251520ULL),((void*)541315114624ULL));
stats[119]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545122252032ULL),((void*)541308422784ULL));
stats[120]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545122252544ULL),((void*)541346038400ULL));
stats[121]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122252800ULL),((void*)541346050720ULL));
stats[122]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122255872ULL),((void*)541269954144ULL));
stats[123]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122258944ULL),((void*)541297117792ULL));
stats[124]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122262016ULL),((void*)541307568768ULL));
stats[125]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122265088ULL),((void*)541307574912ULL));
stats[126]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545122268160ULL),((void*)541276644960ULL));
stats[127]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545122268672ULL),((void*)541269953120ULL));
stats[128]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545122269184ULL),((void*)541307568736ULL));
stats[129]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122269440ULL),((void*)541307581056ULL));
stats[130]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122272512ULL),((void*)541231484480ULL));
stats[131]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122275584ULL),((void*)541258648128ULL));
stats[132]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122278656ULL),((void*)541269099104ULL));
stats[133]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122281728ULL),((void*)541269105248ULL));
stats[134]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545122284800ULL),((void*)541238175296ULL));
stats[135]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545122285312ULL),((void*)541231483456ULL));
stats[136]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545122285824ULL),((void*)541269099072ULL));
stats[137]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122286080ULL),((void*)541269111392ULL));
stats[138]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122289152ULL),((void*)541193014816ULL));
stats[139]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122292224ULL),((void*)541220178464ULL));
stats[140]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122295296ULL),((void*)541230629440ULL));
stats[141]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122298368ULL),((void*)541230635584ULL));
stats[142]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545122301440ULL),((void*)541199705632ULL));
stats[143]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545122301952ULL),((void*)541193013792ULL));
stats[144]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545122302464ULL),((void*)541230629408ULL));
stats[145]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122302720ULL),((void*)541230641728ULL));
stats[146]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122305792ULL),((void*)541147441664ULL));
stats[147]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122308864ULL),((void*)541181708800ULL));
stats[148]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122311936ULL),((void*)541192159776ULL));
stats[149]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122315008ULL),((void*)541192165920ULL));
stats[150]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545122318080ULL),((void*)541160817152ULL));
stats[151]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545122319104ULL),((void*)541147439616ULL));
stats[152]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545122320128ULL),((void*)541192159744ULL));
stats[153]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122320384ULL),((void*)541192172064ULL));
stats[154]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122323456ULL),((void*)541108553184ULL));
stats[155]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122326528ULL),((void*)541135716832ULL));
stats[156]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122329600ULL),((void*)541146167808ULL));
stats[157]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122332672ULL),((void*)541146173952ULL));
stats[158]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545122335744ULL),((void*)541115244000ULL));
stats[159]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545122336256ULL),((void*)541108552160ULL));
stats[160]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545122336768ULL),((void*)541146167776ULL));
stats[161]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122337024ULL),((void*)541146180096ULL));
stats[162]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122340096ULL),((void*)541070083520ULL));
stats[163]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122343168ULL),((void*)541097247168ULL));
stats[164]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122346240ULL),((void*)541107698144ULL));
stats[165]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122349312ULL),((void*)541107704288ULL));
stats[166]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545122352384ULL),((void*)541076774336ULL));
stats[167]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545122352896ULL),((void*)541070082496ULL));
stats[168]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545122353408ULL),((void*)541107698112ULL));
stats[169]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122353664ULL),((void*)541107710432ULL));
stats[170]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122356736ULL),((void*)541031613856ULL));
stats[171]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122359808ULL),((void*)541058777504ULL));
stats[172]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122362880ULL),((void*)541069228480ULL));
stats[173]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122365952ULL),((void*)541069234624ULL));
stats[174]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545122369024ULL),((void*)541038304672ULL));
stats[175]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545122369536ULL),((void*)541031612832ULL));
stats[176]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545122370048ULL),((void*)541069228448ULL));
stats[177]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122370304ULL),((void*)541069240768ULL));
stats[178]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122373376ULL),((void*)540993144192ULL));
stats[179]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122376448ULL),((void*)541020307840ULL));
stats[180]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122379520ULL),((void*)541030758816ULL));
stats[181]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122382592ULL),((void*)541030764960ULL));
stats[182]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545122385664ULL),((void*)540999835008ULL));
stats[183]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545122386176ULL),((void*)540993143168ULL));
stats[184]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545122386688ULL),((void*)541030758784ULL));
stats[185]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122386944ULL),((void*)541030771104ULL));
stats[186]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122390016ULL),((void*)541547182912ULL));
stats[187]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122393088ULL),((void*)541581450048ULL));
stats[188]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122396160ULL),((void*)541591901024ULL));
stats[189]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122399232ULL),((void*)541591907168ULL));
stats[190]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545122402304ULL),((void*)541560558400ULL));
stats[191]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545122403328ULL),((void*)541547180864ULL));
stats[192]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545122404352ULL),((void*)541591900992ULL));
stats[193]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122404608ULL),((void*)541591913312ULL));
stats[194]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122407680ULL),((void*)542918204864ULL));
stats[195]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122410752ULL),((void*)542972526016ULL));
stats[196]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122413824ULL),((void*)542993004000ULL));
stats[197]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122416896ULL),((void*)542993010144ULL));
stats[198]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545122419968ULL),((void*)542931580352ULL));
stats[199]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545122420992ULL),((void*)542993003968ULL));
stats[200]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122421248ULL),((void*)542993016288ULL));
stats[201]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122424320ULL),((void*)542849235360ULL));
stats[202]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122427392ULL),((void*)542896453024ULL));
stats[203]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122430464ULL),((void*)542916931008ULL));
stats[204]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122433536ULL),((void*)542916937152ULL));
stats[205]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545122436608ULL),((void*)542855926176ULL));
stats[206]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545122437120ULL),((void*)542916930976ULL));
stats[207]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122437376ULL),((void*)542916943296ULL));
stats[208]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122440448ULL),((void*)542780684672ULL));
stats[209]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122443520ULL),((void*)542827902336ULL));
stats[210]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122446592ULL),((void*)542848380320ULL));
stats[211]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122449664ULL),((void*)542848386464ULL));
stats[212]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545122452736ULL),((void*)542787375488ULL));
stats[213]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545122453248ULL),((void*)542848380288ULL));
stats[214]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122453504ULL),((void*)542848392608ULL));
stats[215]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122456576ULL),((void*)542712133984ULL));
stats[216]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122459648ULL),((void*)542759351648ULL));
stats[217]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122462720ULL),((void*)542779829632ULL));
stats[218]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122465792ULL),((void*)542779835776ULL));
stats[219]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545122468864ULL),((void*)542718824800ULL));
stats[220]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545122469376ULL),((void*)542779829600ULL));
stats[221]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122469632ULL),((void*)542779841920ULL));
stats[222]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122472704ULL),((void*)542643583296ULL));
stats[223]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122475776ULL),((void*)542690800960ULL));
stats[224]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122478848ULL),((void*)542711278944ULL));
stats[225]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122481920ULL),((void*)542711285088ULL));
stats[226]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545122484992ULL),((void*)542650274112ULL));
stats[227]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545122485504ULL),((void*)542711278912ULL));
stats[228]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122485760ULL),((void*)542711291232ULL));
stats[229]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122488832ULL),((void*)542567929120ULL));
stats[230]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122491904ULL),((void*)542622250272ULL));
stats[231]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122494976ULL),((void*)542642728256ULL));
stats[232]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122498048ULL),((void*)542642734400ULL));
stats[233]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545122501120ULL),((void*)542581304608ULL));
stats[234]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545122502144ULL),((void*)542642728224ULL));
stats[235]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122502400ULL),((void*)542642740544ULL));
stats[236]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122505472ULL),((void*)542498959616ULL));
stats[237]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122508544ULL),((void*)542546177280ULL));
stats[238]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122511616ULL),((void*)542566655264ULL));
stats[239]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122514688ULL),((void*)542566661408ULL));
stats[240]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545122517760ULL),((void*)542505650432ULL));
stats[241]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545122518272ULL),((void*)542566655232ULL));
stats[242]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122518528ULL),((void*)542566667552ULL));
stats[243]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122521600ULL),((void*)542430408928ULL));
stats[244]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122524672ULL),((void*)542477626592ULL));
stats[245]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122527744ULL),((void*)542498104576ULL));
stats[246]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122530816ULL),((void*)542498110720ULL));
stats[247]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545122533888ULL),((void*)542437099744ULL));
stats[248]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545122534400ULL),((void*)542498104544ULL));
stats[249]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122534656ULL),((void*)542498116864ULL));
stats[250]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122537728ULL),((void*)542361858240ULL));
stats[251]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122540800ULL),((void*)542409075904ULL));
stats[252]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122543872ULL),((void*)542429553888ULL));
stats[253]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122546944ULL),((void*)542429560032ULL));
stats[254]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545122550016ULL),((void*)542368549056ULL));
stats[255]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545122550528ULL),((void*)542429553856ULL));
stats[256]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122550784ULL),((void*)542429566176ULL));
stats[257]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122553856ULL),((void*)542293307552ULL));
stats[258]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122556928ULL),((void*)542340525216ULL));
stats[259]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122560000ULL),((void*)542361003200ULL));
stats[260]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122563072ULL),((void*)542361009344ULL));
stats[261]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545122566144ULL),((void*)542299998368ULL));
stats[262]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545122566656ULL),((void*)542361003168ULL));
stats[263]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122566912ULL),((void*)542361015488ULL));
stats[264]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122569984ULL),((void*)542217653376ULL));
stats[265]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122573056ULL),((void*)542271974528ULL));
stats[266]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122576128ULL),((void*)542292452512ULL));
stats[267]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122579200ULL),((void*)542292458656ULL));
stats[268]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545122582272ULL),((void*)542231028864ULL));
stats[269]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545122583296ULL),((void*)542292452480ULL));
stats[270]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122583552ULL),((void*)542292464800ULL));
stats[271]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122586624ULL),((void*)542148683872ULL));
stats[272]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122589696ULL),((void*)542195901536ULL));
stats[273]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122592768ULL),((void*)542216379520ULL));
stats[274]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122595840ULL),((void*)542216385664ULL));
stats[275]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545122598912ULL),((void*)542155374688ULL));
stats[276]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545122599424ULL),((void*)542216379488ULL));
stats[277]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122599680ULL),((void*)542216391808ULL));
stats[278]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122602752ULL),((void*)542080133184ULL));
stats[279]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122605824ULL),((void*)542127350848ULL));
stats[280]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122608896ULL),((void*)542147828832ULL));
stats[281]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122611968ULL),((void*)542147834976ULL));
stats[282]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545122615040ULL),((void*)542086824000ULL));
stats[283]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545122615552ULL),((void*)542147828800ULL));
stats[284]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122615808ULL),((void*)542147841120ULL));
stats[285]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122618880ULL),((void*)542011582496ULL));
stats[286]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122621952ULL),((void*)542058800160ULL));
stats[287]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122625024ULL),((void*)542079278144ULL));
stats[288]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122628096ULL),((void*)542079284288ULL));
stats[289]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545122631168ULL),((void*)542018273312ULL));
stats[290]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545122631680ULL),((void*)542079278112ULL));
stats[291]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122631936ULL),((void*)542079290432ULL));
stats[292]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122635008ULL),((void*)541943031808ULL));
stats[293]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122638080ULL),((void*)541990249472ULL));
stats[294]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122641152ULL),((void*)542010727456ULL));
stats[295]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122644224ULL),((void*)542010733600ULL));
stats[296]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545122647296ULL),((void*)541949722624ULL));
stats[297]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545122647808ULL),((void*)542010727424ULL));
stats[298]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122648064ULL),((void*)542010739744ULL));
stats[299]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122651136ULL),((void*)541867377632ULL));
stats[300]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122654208ULL),((void*)541921698784ULL));
stats[301]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122657280ULL),((void*)541942176768ULL));
stats[302]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122660352ULL),((void*)541942182912ULL));
stats[303]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545122663424ULL),((void*)541880753120ULL));
stats[304]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545122664448ULL),((void*)541942176736ULL));
stats[305]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122664704ULL),((void*)541942189056ULL));
stats[306]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122667776ULL),((void*)541798408128ULL));
stats[307]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122670848ULL),((void*)541845625792ULL));
stats[308]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122673920ULL),((void*)541866103776ULL));
stats[309]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122676992ULL),((void*)541866109920ULL));
stats[310]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545122680064ULL),((void*)541805098944ULL));
stats[311]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545122680576ULL),((void*)541866103744ULL));
stats[312]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122680832ULL),((void*)541866116064ULL));
stats[313]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122683904ULL),((void*)541729857440ULL));
stats[314]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122686976ULL),((void*)541777075104ULL));
stats[315]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122690048ULL),((void*)541797553088ULL));
stats[316]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122693120ULL),((void*)541797559232ULL));
stats[317]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545122696192ULL),((void*)541736548256ULL));
stats[318]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545122696704ULL),((void*)541797553056ULL));
stats[319]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122696960ULL),((void*)541797565376ULL));
stats[320]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122700032ULL),((void*)541661306752ULL));
stats[321]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122703104ULL),((void*)541708524416ULL));
stats[322]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122706176ULL),((void*)541729002400ULL));
stats[323]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122709248ULL),((void*)541729008544ULL));
stats[324]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545122712320ULL),((void*)541667997568ULL));
stats[325]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545122712832ULL),((void*)541729002368ULL));
stats[326]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122713088ULL),((void*)541729014688ULL));
stats[327]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122716160ULL),((void*)541592756064ULL));
stats[328]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122719232ULL),((void*)541639973728ULL));
stats[329]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122722304ULL),((void*)541660451712ULL));
stats[330]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122725376ULL),((void*)541660457856ULL));
stats[331]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545122728448ULL),((void*)541599446880ULL));
stats[332]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545122728960ULL),((void*)541660451680ULL));
stats[333]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545122729216ULL),((void*)541660464000ULL));
stats[334]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545272078336ULL)(((void*)545122732288ULL),((void*)523148709248ULL),((void*)545122154496ULL),((void*)545122136320ULL));
stats[335]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545274376192ULL)(((void*)545125026048ULL),((void*)530611818880ULL),((void*)545122154496ULL),((void*)545122136064ULL));
stats[336]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545168384000ULL)(((void*)545125419264ULL),((void*)545125026048ULL),value1);
stats[337]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545168379904ULL)(((void*)545126205696ULL),((void*)545125026048ULL),value1);
stats[338]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545125419264ULL),((void*)545122136064ULL));
stats[339]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000338;}
stats[340]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000339;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373771776ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000339;stats[0]++;stats[1]+=3;}
stats[341]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,4587520UL))return 2000340;
stats[342]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545234161664ULL)(((void*)545126992128ULL),((void*)545154220544ULL),((void*)545122136064ULL),((void*)548065439744ULL));
stats[343]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139851264ULL)(((void*)545125026048ULL),((void*)545126992128ULL),value1);
stats[344]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139847168ULL)(((void*)545131579648ULL),((void*)545126992128ULL),((void*)545125026048ULL),((void*)538069293440ULL),((void*)545122732288ULL),value1);
stats[345]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139843072ULL)(((void*)545122732288ULL),((void*)545131579648ULL),value1);
stats[346]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139838976ULL)(((void*)545122863360ULL),((void*)545131579648ULL),value1);
stats[347]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139834880ULL)(((void*)545122994432ULL),((void*)545131579648ULL),value1);
stats[348]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139830784ULL)(((void*)545123125504ULL),((void*)545131579648ULL),value1);
stats[349]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139826688ULL)(((void*)545123256576ULL),((void*)545131579648ULL),value1);
stats[350]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139822592ULL)(((void*)545123387648ULL),((void*)545131579648ULL),value1);
stats[351]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139818496ULL)(((void*)545123518720ULL),((void*)545131579648ULL),value1);
stats[352]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139814400ULL)(((void*)545123649792ULL),((void*)545131579648ULL),value1);
stats[353]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139810304ULL)(((void*)545123780864ULL),((void*)545131579648ULL),value1);
stats[354]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139806208ULL)(((void*)545123911936ULL),((void*)545131579648ULL),value1);
stats[355]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139802112ULL)(((void*)545124043008ULL),((void*)545131579648ULL),value1);
stats[356]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139798016ULL)(((void*)545124174080ULL),((void*)545131579648ULL),value1);
stats[357]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139793920ULL)(((void*)545124305152ULL),((void*)545131579648ULL),value1);
stats[358]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139789824ULL)(((void*)545124436224ULL),((void*)545131579648ULL),value1);
stats[359]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139785728ULL)(((void*)545124567296ULL),((void*)545131579648ULL),value1);
stats[360]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139781632ULL)(((void*)545124698368ULL),((void*)545131579648ULL),value1);
stats[361]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139777536ULL)(((void*)545124829440ULL),((void*)545131579648ULL),value1);
stats[362]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139773440ULL)(((void*)545124960512ULL),((void*)545131579648ULL),value1);
stats[363]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139769344ULL)(((void*)545125091584ULL),((void*)545131579648ULL),value1);
stats[364]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139765248ULL)(((void*)545125222656ULL),((void*)545131579648ULL),value1);
stats[365]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139761152ULL)(((void*)545125353728ULL),((void*)545131579648ULL),value1);
stats[366]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139757056ULL)(((void*)545125484800ULL),((void*)545131579648ULL),value1);
stats[367]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139752960ULL)(((void*)545125615872ULL),((void*)545131579648ULL),value1);
stats[368]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139748864ULL)(((void*)545125746944ULL),((void*)545131579648ULL),value1);
stats[369]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139744768ULL)(((void*)545125878016ULL),((void*)545131579648ULL),value1);
stats[370]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139740672ULL)(((void*)545126009088ULL),((void*)545131579648ULL),value1);
stats[371]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139736576ULL)(((void*)545126992128ULL),((void*)545131579648ULL),value1);
stats[372]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139732480ULL)(((void*)545127123200ULL),((void*)545131579648ULL),value1);
stats[373]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139728384ULL)(((void*)545127254272ULL),((void*)545131579648ULL),value1);
stats[374]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139724288ULL)(((void*)545127385344ULL),((void*)545131579648ULL),value1);
stats[375]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139720192ULL)(((void*)545127516416ULL),((void*)545131579648ULL),value1);
stats[376]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139716096ULL)(((void*)545127647488ULL),((void*)545131579648ULL),value1);
stats[377]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139712000ULL)(((void*)545127778560ULL),((void*)545131579648ULL),value1);
stats[378]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139707904ULL)(((void*)545127909632ULL),((void*)545131579648ULL),value1);
stats[379]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139703808ULL)(((void*)545128040704ULL),((void*)545131579648ULL),value1);
stats[380]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545128171776ULL),((void*)545126205696ULL),value1);
stats[381]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122154496ULL),value1);
stats[382]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545122154752ULL),value0,value1);
stats[383]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545128958208ULL),((void*)545122732288ULL),value1);
stats[384]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545129089280ULL),((void*)545128171776ULL),((void*)545122373376ULL),((void*)545122154496ULL));
stats[385]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545129089280ULL),((void*)545122136064ULL));
stats[386]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000385;}
stats[387]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000386;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344486400ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000386;stats[0]++;stats[1]+=3;}
stats[388]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,1310720UL))return 2000387;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140052480ULL),((void*)545154220544ULL),1310720UL);
stats[389]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233993728ULL)(((void*)545129089280ULL),((void*)545140052480ULL),((void*)545122136064ULL),((void*)548223934464ULL));
stats[390]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139675136ULL)(((void*)545126140160ULL),((void*)545129089280ULL),value1);
stats[391]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139671040ULL)(((void*)545122136064ULL),((void*)545129089280ULL),value1);
stats[392]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139666944ULL)(((void*)545122373376ULL),((void*)545129089280ULL),value1);
stats[393]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139662848ULL)(((void*)545130400000ULL),((void*)545129089280ULL),((void*)545126140160ULL),((void*)545122385664ULL),value1);
stats[394]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139658752ULL)(((void*)545122732288ULL),((void*)545129089280ULL),((void*)545122136064ULL),((void*)545122386176ULL),value1);
stats[395]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545131448576ULL),((void*)545130400000ULL),((void*)545930379264ULL),value1,value0);
stats[396]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long,long long))545139650560ULL)(((void*)547496861696ULL),((void*)545122732288ULL),((void*)545930379264ULL),((void*)545129089280ULL),((void*)545122373376ULL),value0,value1);
stats[397]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545129089280ULL),((void*)545131448576ULL),((void*)547496861696ULL),((void*)545122154752ULL),((void*)545122154496ULL));
stats[398]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545130137856ULL),((void*)545129089280ULL),value1);
stats[399]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545154023424ULL),((void*)545130137856ULL),((void*)545122136064ULL));
stats[400]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000399;}
stats[401]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000400;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344488448ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000400;stats[0]++;stats[1]+=3;}
stats[402]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154286080ULL,786432UL))return 2000401;
stats[403]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545128171776ULL),((void*)545154286080ULL),((void*)545122136064ULL),((void*)548208164864ULL));
stats[404]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122136064ULL),((void*)545128171776ULL),value1);
stats[405]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545129089280ULL),((void*)545126205696ULL),((void*)545128171776ULL),((void*)545122136064ULL),((void*)545122379520ULL),value1);
stats[406]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545128171776ULL),((void*)545129089280ULL),value1);
stats[407]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545126140160ULL),((void*)545128171776ULL),((void*)545122376448ULL),((void*)545122154496ULL));
stats[408]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545154023424ULL),((void*)545126140160ULL),((void*)545122136064ULL));
stats[409]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000408;}
stats[410]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000409;}
{struct Submit submit={5,6000,0,6,0,0,18446743527344490496ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000409;stats[0]++;stats[1]+=6;}
stats[411]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,6291456UL))return 2000410;
stats[412]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545160512000ULL),((void*)545154220544ULL),((void*)545122136064ULL),((void*)548223664128ULL),((void*)545122136576ULL),((void*)545122385664ULL));
stats[413]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000412;}
stats[414]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545122154496ULL),((void*)545122385664ULL));
stats[415]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545122136064ULL),((void*)545122385664ULL));
stats[416]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545160512000ULL)[r];unsigned b=((const unsigned*)545160512000ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000415;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344492544ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000415;stats[0]++;stats[1]+=3;}
stats[417]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545160774400ULL)[r];unsigned b=((const unsigned*)545160774400ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000416;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344494592ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000416;stats[0]++;stats[1]+=3;}
stats[418]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545161036800ULL)[r];unsigned b=((const unsigned*)545161036800ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000417;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344496640ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000417;stats[0]++;stats[1]+=3;}
stats[419]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154023424ULL,393216UL))return 2000418;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154023424ULL),393216UL);
stats[420]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154416640ULL,393216UL))return 2000419;
stats[421]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154809856ULL,786432UL))return 2000420;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140641792ULL),((void*)545154809856ULL),786432UL);
stats[422]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545128171776ULL),((void*)545139855360ULL),((void*)545154416640ULL),((void*)545122385664ULL),((void*)545122154496ULL),((void*)548208558080ULL));
stats[423]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545126140160ULL),((void*)545140641792ULL),((void*)545122136064ULL),((void*)548208336896ULL));
stats[424]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long))545139576832ULL)(((void*)545122154496ULL),((void*)545128171776ULL),((void*)545126140160ULL),value1);
stats[425]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139572736ULL)(((void*)545129875712ULL),((void*)545129089280ULL),((void*)545128171776ULL),((void*)545126140160ULL),((void*)545122154496ULL),((void*)545122382592ULL),value1);
stats[426]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545129089280ULL),((void*)545129875712ULL),value1);
stats[427]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545129089280ULL),((void*)545122154496ULL));
stats[428]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000427;}
stats[429]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000428;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344498688ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000428;stats[0]++;stats[1]+=3;}
stats[430]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,131072UL))return 2000429;
stats[431]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545122732288ULL),((void*)545154220544ULL),((void*)545122154496ULL),((void*)548208156672ULL));
stats[432]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545128171776ULL),((void*)545122732288ULL),value1);
stats[433]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545122732288ULL),((void*)545128171776ULL),((void*)545128958208ULL),((void*)545122136832ULL));
stats[434]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545126140160ULL),((void*)545122732288ULL),value1);
stats[435]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545154023424ULL),((void*)545126140160ULL),((void*)545122154496ULL));
stats[436]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000435;}
stats[437]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000436;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344500736ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000436;stats[0]++;stats[1]+=3;}
stats[438]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154089472ULL,786432UL))return 2000437;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139921408ULL),((void*)545154089472ULL),786432UL);
stats[439]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545126140160ULL),((void*)545139921408ULL),((void*)545122154496ULL),((void*)548113764352ULL));
stats[440]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122154496ULL),((void*)545126140160ULL),value1);
stats[441]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545128171776ULL),((void*)545129875712ULL),((void*)545126140160ULL),((void*)545122154496ULL),((void*)545122386944ULL),((void*)545122386688ULL),value1);
stats[442]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545126140160ULL),((void*)545128171776ULL),value1);
stats[443]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545128171776ULL),((void*)545126140160ULL),value1);
stats[444]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122154496ULL),value1);
stats[445]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545122154752ULL),value0,value1);
stats[446]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122732288ULL),((void*)545122863360ULL),value1);
stats[447]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545128958208ULL),((void*)545128171776ULL),((void*)545122356736ULL),((void*)545122154496ULL));
stats[448]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545128958208ULL),((void*)545122136064ULL));
stats[449]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000448;}
stats[450]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000449;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344502784ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000449;stats[0]++;stats[1]+=3;}
stats[451]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,1310720UL))return 2000450;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140052480ULL),((void*)545154220544ULL),1310720UL);
stats[452]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233993728ULL)(((void*)545128171776ULL),((void*)545140052480ULL),((void*)545122136064ULL),((void*)548223791104ULL));
stats[453]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139675136ULL)(((void*)545122373376ULL),((void*)545128171776ULL),value1);
stats[454]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139671040ULL)(((void*)545122136064ULL),((void*)545128171776ULL),value1);
stats[455]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139666944ULL)(((void*)545122136576ULL),((void*)545128171776ULL),value1);
stats[456]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139662848ULL)(((void*)545129482496ULL),((void*)545128171776ULL),((void*)545122373376ULL),((void*)545122369024ULL),value1);
stats[457]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139658752ULL)(((void*)545122863360ULL),((void*)545128171776ULL),((void*)545122136064ULL),((void*)545122369536ULL),value1);
stats[458]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545130531072ULL),((void*)545129482496ULL),((void*)545930379264ULL),value1,value0);
stats[459]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long,long long))545139650560ULL)(((void*)547400916992ULL),((void*)545122863360ULL),((void*)545930379264ULL),((void*)545128171776ULL),((void*)545122136576ULL),value0,value1);
stats[460]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545128171776ULL),((void*)545130531072ULL),((void*)547400916992ULL),((void*)545122154752ULL),((void*)545122154496ULL));
stats[461]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545129220352ULL),((void*)545128171776ULL),value1);
stats[462]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545154023424ULL),((void*)545129220352ULL),((void*)545122369024ULL));
stats[463]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000462;}
stats[464]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000463;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344480256ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000463;stats[0]++;stats[1]+=3;}
stats[465]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154286080ULL,786432UL))return 2000464;
stats[466]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545128171776ULL),((void*)545154286080ULL),((void*)545122369024ULL),((void*)548112867328ULL));
stats[467]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122136064ULL),((void*)545128171776ULL),value1);
stats[468]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545128958208ULL),((void*)545126140160ULL),((void*)545128171776ULL),((void*)545122136064ULL),((void*)545122362880ULL),value1);
stats[469]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545128171776ULL),((void*)545128958208ULL),value1);
stats[470]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545126140160ULL),((void*)545128171776ULL),((void*)545122359808ULL),((void*)545122154496ULL));
stats[471]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545154023424ULL),((void*)545126140160ULL),((void*)545122154496ULL));
stats[472]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000471;}
stats[473]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000472;}
{struct Submit submit={5,6000,0,6,0,0,18446743532692897792ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000472;stats[0]++;stats[1]+=6;}
stats[474]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,6291456UL))return 2000473;
stats[475]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545160512000ULL),((void*)545154220544ULL),((void*)545122154496ULL),((void*)548223533056ULL),((void*)545122137088ULL),((void*)545122369024ULL));
stats[476]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000475;}
stats[477]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545122154496ULL),((void*)545122369024ULL));
stats[478]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545122136064ULL),((void*)545122369024ULL));
stats[479]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545160512000ULL)[r];unsigned b=((const unsigned*)545160512000ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000478;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692899840ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000478;stats[0]++;stats[1]+=3;}
stats[480]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545160774400ULL)[r];unsigned b=((const unsigned*)545160774400ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000479;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692901888ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000479;stats[0]++;stats[1]+=3;}
stats[481]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545161036800ULL)[r];unsigned b=((const unsigned*)545161036800ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000480;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692903936ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000480;stats[0]++;stats[1]+=3;}
stats[482]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154023424ULL,393216UL))return 2000481;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154023424ULL),393216UL);
stats[483]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154416640ULL,393216UL))return 2000482;
stats[484]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154809856ULL,786432UL))return 2000483;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140641792ULL),((void*)545154809856ULL),786432UL);
stats[485]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545128171776ULL),((void*)545139855360ULL),((void*)545154416640ULL),((void*)545122369024ULL),((void*)545122154496ULL),((void*)548112883712ULL));
stats[486]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545126140160ULL),((void*)545140641792ULL),((void*)545122136064ULL),((void*)548112875520ULL));
stats[487]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long))545139576832ULL)(((void*)545122154496ULL),((void*)545128171776ULL),((void*)545126140160ULL),value1);
stats[488]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139572736ULL)(((void*)545129744640ULL),((void*)545128958208ULL),((void*)545128171776ULL),((void*)545126140160ULL),((void*)545122154496ULL),((void*)545122365952ULL),value1);
stats[489]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545126140160ULL),((void*)545129744640ULL),value1);
stats[490]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545126140160ULL),((void*)545122154496ULL));
stats[491]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000490;}
stats[492]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000491;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692905984ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000491;stats[0]++;stats[1]+=3;}
stats[493]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,131072UL))return 2000492;
stats[494]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545122863360ULL),((void*)545154220544ULL),((void*)545122154496ULL),((void*)548112863232ULL));
stats[495]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545126140160ULL),((void*)545122863360ULL),value1);
stats[496]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545122863360ULL),((void*)545126140160ULL),((void*)545122732288ULL),((void*)545122137344ULL));
stats[497]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122732288ULL),((void*)545122863360ULL),value1);
stats[498]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545154023424ULL),((void*)545122732288ULL),((void*)545122154496ULL));
stats[499]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000498;}
stats[500]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000499;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692908032ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000499;stats[0]++;stats[1]+=3;}
stats[501]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154089472ULL,786432UL))return 2000500;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139921408ULL),((void*)545154089472ULL),786432UL);
stats[502]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545126140160ULL),((void*)545139921408ULL),((void*)545122154496ULL),((void*)548112855040ULL));
stats[503]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122154496ULL),((void*)545126140160ULL),value1);
stats[504]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545128171776ULL),((void*)545129744640ULL),((void*)545126140160ULL),((void*)545122154496ULL),((void*)545122370304ULL),((void*)545122370048ULL),value1);
stats[505]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545126140160ULL),((void*)545128171776ULL),value1);
stats[506]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545128171776ULL),((void*)545126140160ULL),value1);
stats[507]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122154496ULL),value1);
stats[508]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545122154752ULL),value0,value1);
stats[509]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122732288ULL),((void*)545122994432ULL),value1);
stats[510]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545128958208ULL),((void*)545128171776ULL),((void*)545122340096ULL),((void*)545122154496ULL));
stats[511]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545128958208ULL),((void*)545122136064ULL));
stats[512]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000511;}
stats[513]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000512;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692910080ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000512;stats[0]++;stats[1]+=3;}
stats[514]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,1310720UL))return 2000513;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140052480ULL),((void*)545154220544ULL),1310720UL);
stats[515]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233993728ULL)(((void*)545128171776ULL),((void*)545140052480ULL),((void*)545122136064ULL),((void*)548223438848ULL));
stats[516]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139675136ULL)(((void*)545122356736ULL),((void*)545128171776ULL),value1);
stats[517]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139671040ULL)(((void*)545122136064ULL),((void*)545128171776ULL),value1);
stats[518]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139666944ULL)(((void*)545122136576ULL),((void*)545128171776ULL),value1);
stats[519]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139662848ULL)(((void*)545129482496ULL),((void*)545128171776ULL),((void*)545122356736ULL),((void*)545122352384ULL),value1);
stats[520]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139658752ULL)(((void*)545122863360ULL),((void*)545128171776ULL),((void*)545122136064ULL),((void*)545122352896ULL),value1);
stats[521]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545130531072ULL),((void*)545129482496ULL),((void*)545930379264ULL),value1,value0);
stats[522]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long,long long))545139650560ULL)(((void*)546498789376ULL),((void*)545122863360ULL),((void*)545930379264ULL),((void*)545128171776ULL),((void*)545122136576ULL),value0,value1);
stats[523]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545128171776ULL),((void*)545130531072ULL),((void*)546498789376ULL),((void*)545122154752ULL),((void*)545122154496ULL));
stats[524]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545129220352ULL),((void*)545128171776ULL),value1);
stats[525]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545154023424ULL),((void*)545129220352ULL),((void*)545122352384ULL));
stats[526]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000525;}
stats[527]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000526;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692912128ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000526;stats[0]++;stats[1]+=3;}
stats[528]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154286080ULL,786432UL))return 2000527;
stats[529]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545128171776ULL),((void*)545154286080ULL),((void*)545122352384ULL),((void*)548112830464ULL));
stats[530]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122352384ULL),((void*)545128171776ULL),value1);
stats[531]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545128958208ULL),((void*)545126140160ULL),((void*)545128171776ULL),((void*)545122352384ULL),((void*)545122346240ULL),value1);
stats[532]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545128171776ULL),((void*)545128958208ULL),value1);
stats[533]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545126140160ULL),((void*)545128171776ULL),((void*)545122343168ULL),((void*)545122154496ULL));
stats[534]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545154023424ULL),((void*)545126140160ULL),((void*)545122154496ULL));
stats[535]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000534;}
stats[536]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000535;}
{struct Submit submit={5,6000,0,6,0,0,18446743532692914176ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000535;stats[0]++;stats[1]+=6;}
stats[537]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,6291456UL))return 2000536;
stats[538]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545160512000ULL),((void*)545154220544ULL),((void*)545122154496ULL),((void*)548214247424ULL),((void*)545122137600ULL),((void*)545122352384ULL));
stats[539]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000538;}
stats[540]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545122154496ULL),((void*)545122352384ULL));
stats[541]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545122136064ULL),((void*)545122352384ULL));
stats[542]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545160512000ULL)[r];unsigned b=((const unsigned*)545160512000ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000541;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692916224ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000541;stats[0]++;stats[1]+=3;}
stats[543]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545160774400ULL)[r];unsigned b=((const unsigned*)545160774400ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000542;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692918272ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000542;stats[0]++;stats[1]+=3;}
stats[544]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545161036800ULL)[r];unsigned b=((const unsigned*)545161036800ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000543;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692920320ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000543;stats[0]++;stats[1]+=3;}
stats[545]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154023424ULL,393216UL))return 2000544;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154023424ULL),393216UL);
stats[546]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154416640ULL,393216UL))return 2000545;
stats[547]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154809856ULL,786432UL))return 2000546;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140641792ULL),((void*)545154809856ULL),786432UL);
stats[548]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545128171776ULL),((void*)545139855360ULL),((void*)545154416640ULL),((void*)545122352384ULL),((void*)545122154496ULL),((void*)548112846848ULL));
stats[549]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545126140160ULL),((void*)545140641792ULL),((void*)545122136064ULL),((void*)548112838656ULL));
stats[550]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long))545139576832ULL)(((void*)545122154496ULL),((void*)545128171776ULL),((void*)545126140160ULL),value1);
stats[551]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139572736ULL)(((void*)545129744640ULL),((void*)545128958208ULL),((void*)545128171776ULL),((void*)545126140160ULL),((void*)545122154496ULL),((void*)545122349312ULL),value1);
stats[552]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545126140160ULL),((void*)545129744640ULL),value1);
stats[553]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545126140160ULL),((void*)545122154496ULL));
stats[554]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000553;}
stats[555]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000554;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692922368ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000554;stats[0]++;stats[1]+=3;}
stats[556]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,131072UL))return 2000555;
stats[557]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545122863360ULL),((void*)545154220544ULL),((void*)545122154496ULL),((void*)548112826368ULL));
stats[558]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122994432ULL),((void*)545122863360ULL),value1);
stats[559]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545122863360ULL),((void*)545122994432ULL),((void*)545122732288ULL),((void*)545122137856ULL));
stats[560]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122732288ULL),((void*)545122863360ULL),value1);
stats[561]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545154023424ULL),((void*)545122732288ULL),((void*)545122154496ULL));
stats[562]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000561;}
stats[563]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000562;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692924416ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000562;stats[0]++;stats[1]+=3;}
stats[564]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154089472ULL,786432UL))return 2000563;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139921408ULL),((void*)545154089472ULL),786432UL);
stats[565]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545126140160ULL),((void*)545139921408ULL),((void*)545122154496ULL),((void*)548112818176ULL));
stats[566]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122154496ULL),((void*)545126140160ULL),value1);
stats[567]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545128171776ULL),((void*)545129744640ULL),((void*)545126140160ULL),((void*)545122154496ULL),((void*)545122353664ULL),((void*)545122353408ULL),value1);
stats[568]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545126140160ULL),((void*)545128171776ULL),value1);
stats[569]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545128171776ULL),((void*)545126140160ULL),value1);
stats[570]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122154496ULL),value1);
stats[571]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545122154752ULL),value0,value1);
stats[572]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122732288ULL),((void*)545123125504ULL),value1);
stats[573]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545128958208ULL),((void*)545128171776ULL),((void*)545122323456ULL),((void*)545122154496ULL));
stats[574]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545128958208ULL),((void*)545122136064ULL));
stats[575]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000574;}
stats[576]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000575;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692926464ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000575;stats[0]++;stats[1]+=3;}
stats[577]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,1310720UL))return 2000576;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140052480ULL),((void*)545154220544ULL),1310720UL);
stats[578]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233993728ULL)(((void*)545128171776ULL),((void*)545140052480ULL),((void*)545122136064ULL),((void*)548223426560ULL));
stats[579]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139675136ULL)(((void*)545122340096ULL),((void*)545128171776ULL),value1);
stats[580]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139671040ULL)(((void*)545122136064ULL),((void*)545128171776ULL),value1);
stats[581]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139666944ULL)(((void*)545122136576ULL),((void*)545128171776ULL),value1);
stats[582]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139662848ULL)(((void*)545129482496ULL),((void*)545128171776ULL),((void*)545122340096ULL),((void*)545122335744ULL),value1);
stats[583]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139658752ULL)(((void*)545122863360ULL),((void*)545128171776ULL),((void*)545122136064ULL),((void*)545122336256ULL),value1);
stats[584]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545130531072ULL),((void*)545129482496ULL),((void*)545930379264ULL),value1,value0);
stats[585]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long,long long))545139650560ULL)(((void*)546486992896ULL),((void*)545122863360ULL),((void*)545930379264ULL),((void*)545128171776ULL),((void*)545122136576ULL),value0,value1);
stats[586]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545128171776ULL),((void*)545130531072ULL),((void*)546486992896ULL),((void*)545122154752ULL),((void*)545122154496ULL));
stats[587]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545129220352ULL),((void*)545128171776ULL),value1);
stats[588]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545154023424ULL),((void*)545129220352ULL),((void*)545122335744ULL));
stats[589]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000588;}
stats[590]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000589;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692928512ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000589;stats[0]++;stats[1]+=3;}
stats[591]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154286080ULL,786432UL))return 2000590;
stats[592]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545128171776ULL),((void*)545154286080ULL),((void*)545122335744ULL),((void*)548111745024ULL));
stats[593]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122335744ULL),((void*)545128171776ULL),value1);
stats[594]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545128958208ULL),((void*)545126140160ULL),((void*)545128171776ULL),((void*)545122335744ULL),((void*)545122329600ULL),value1);
stats[595]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545128171776ULL),((void*)545128958208ULL),value1);
stats[596]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545126140160ULL),((void*)545128171776ULL),((void*)545122326528ULL),((void*)545122154496ULL));
stats[597]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545154023424ULL),((void*)545126140160ULL),((void*)545122154496ULL));
stats[598]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000597;}
stats[599]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000598;}
{struct Submit submit={5,6000,0,6,0,0,18446743532692930560ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000598;stats[0]++;stats[1]+=6;}
stats[600]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,6291456UL))return 2000599;
stats[601]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545160512000ULL),((void*)545154220544ULL),((void*)545122154496ULL),((void*)548214198272ULL),((void*)545122138112ULL),((void*)545122335744ULL));
stats[602]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000601;}
stats[603]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545122154496ULL),((void*)545122335744ULL));
stats[604]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545122136064ULL),((void*)545122335744ULL));
stats[605]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545160512000ULL)[r];unsigned b=((const unsigned*)545160512000ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000604;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692932608ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000604;stats[0]++;stats[1]+=3;}
stats[606]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545160774400ULL)[r];unsigned b=((const unsigned*)545160774400ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000605;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692934656ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000605;stats[0]++;stats[1]+=3;}
stats[607]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545161036800ULL)[r];unsigned b=((const unsigned*)545161036800ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000606;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692936704ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000606;stats[0]++;stats[1]+=3;}
stats[608]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154023424ULL,393216UL))return 2000607;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154023424ULL),393216UL);
stats[609]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154416640ULL,393216UL))return 2000608;
stats[610]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154809856ULL,786432UL))return 2000609;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140641792ULL),((void*)545154809856ULL),786432UL);
stats[611]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545128171776ULL),((void*)545139855360ULL),((void*)545154416640ULL),((void*)545122335744ULL),((void*)545122154496ULL),((void*)548112809984ULL));
stats[612]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545126140160ULL),((void*)545140641792ULL),((void*)545122136064ULL),((void*)548111753216ULL));
stats[613]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long))545139576832ULL)(((void*)545122154496ULL),((void*)545128171776ULL),((void*)545126140160ULL),value1);
stats[614]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139572736ULL)(((void*)545129744640ULL),((void*)545128958208ULL),((void*)545128171776ULL),((void*)545126140160ULL),((void*)545122154496ULL),((void*)545122332672ULL),value1);
stats[615]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545126140160ULL),((void*)545129744640ULL),value1);
stats[616]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545126140160ULL),((void*)545122154496ULL));
stats[617]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000616;}
stats[618]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000617;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692938752ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000617;stats[0]++;stats[1]+=3;}
stats[619]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,131072UL))return 2000618;
stats[620]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545122863360ULL),((void*)545154220544ULL),((void*)545122154496ULL),((void*)548111740928ULL));
stats[621]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122994432ULL),((void*)545122863360ULL),value1);
stats[622]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545123125504ULL),((void*)545122994432ULL),((void*)545122732288ULL),((void*)545122138368ULL));
stats[623]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122732288ULL),((void*)545123125504ULL),value1);
stats[624]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545154023424ULL),((void*)545122732288ULL),((void*)545122154496ULL));
stats[625]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000624;}
stats[626]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000625;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692940800ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000625;stats[0]++;stats[1]+=3;}
stats[627]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154089472ULL,786432UL))return 2000626;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139921408ULL),((void*)545154089472ULL),786432UL);
stats[628]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545126140160ULL),((void*)545139921408ULL),((void*)545122154496ULL),((void*)548111732736ULL));
stats[629]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122154496ULL),((void*)545126140160ULL),value1);
stats[630]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545128171776ULL),((void*)545129744640ULL),((void*)545126140160ULL),((void*)545122154496ULL),((void*)545122337024ULL),((void*)545122336768ULL),value1);
stats[631]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545126140160ULL),((void*)545128171776ULL),value1);
stats[632]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545128171776ULL),((void*)545126140160ULL),value1);
stats[633]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122154496ULL),value1);
stats[634]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545122154752ULL),value0,value1);
stats[635]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122732288ULL),((void*)545123256576ULL),value1);
stats[636]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545128958208ULL),((void*)545128171776ULL),((void*)545122305792ULL),((void*)545122154496ULL));
stats[637]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545128958208ULL),((void*)545122136064ULL));
stats[638]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000637;}
stats[639]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000638;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692942848ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000638;stats[0]++;stats[1]+=3;}
stats[640]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,2621440UL))return 2000639;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140052480ULL),((void*)545154220544ULL),2621440UL);
stats[641]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233596416ULL)(((void*)545128171776ULL),((void*)545140052480ULL),((void*)545122136064ULL),((void*)548223406080ULL));
stats[642]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139326976ULL)(((void*)545122323456ULL),((void*)545128171776ULL),value1);
stats[643]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139322880ULL)(((void*)545122136064ULL),((void*)545128171776ULL),value1);
stats[644]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139318784ULL)(((void*)545122136576ULL),((void*)545128171776ULL),value1);
stats[645]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139314688ULL)(((void*)545130793216ULL),((void*)545128171776ULL),((void*)545122323456ULL),((void*)545122318080ULL),value1);
stats[646]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139310592ULL)(((void*)545122863360ULL),((void*)545128171776ULL),((void*)545122136064ULL),((void*)545122319104ULL),value1);
stats[647]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139306496ULL)(((void*)545132890368ULL),((void*)545130793216ULL),((void*)545546043392ULL),value1,value0);
stats[648]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long,long long))545139302400ULL)(((void*)545997291520ULL),((void*)545122863360ULL),((void*)545546043392ULL),((void*)545128171776ULL),((void*)545122136576ULL),value0,value1);
stats[649]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139290112ULL)(((void*)545128171776ULL),((void*)545132890368ULL),((void*)545997291520ULL),((void*)545122154752ULL),((void*)545122154496ULL));
stats[650]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139286016ULL)(((void*)545130268928ULL),((void*)545128171776ULL),value1);
stats[651]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139281920ULL)(((void*)545131317504ULL),((void*)545128171776ULL),value1);
stats[652]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545154023424ULL),((void*)545130268928ULL),((void*)545122154752ULL));
stats[653]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545154285824ULL),((void*)545131317504ULL),((void*)545122318080ULL));
stats[654]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000653;}
stats[655]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,262400ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000654;}
stats[656]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000655;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692944896ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000655;stats[0]++;stats[1]+=3;}
stats[657]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545154285824ULL)[r];unsigned b=((const unsigned*)545154285824ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000656;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692946944ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000656;stats[0]++;stats[1]+=3;}
stats[658]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154548224ULL,393216UL))return 2000657;
stats[659]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154941440ULL,393216UL))return 2000658;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154941440ULL),393216UL);
stats[660]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545128171776ULL),((void*)545154548224ULL),((void*)545139855360ULL),((void*)545122154752ULL),((void*)545122318080ULL),((void*)548074041344ULL));
stats[661]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122318080ULL),((void*)545128171776ULL),value1);
stats[662]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545128958208ULL),((void*)545126140160ULL),((void*)545128171776ULL),((void*)545122318080ULL),((void*)545122311936ULL),value1);
stats[663]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545128171776ULL),((void*)545128958208ULL),value1);
stats[664]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545126140160ULL),((void*)545128171776ULL),((void*)545122308864ULL),((void*)545122154496ULL));
stats[665]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545154023424ULL),((void*)545126140160ULL),((void*)545122154496ULL));
stats[666]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000665;}
stats[667]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000666;}
{struct Submit submit={5,6000,0,6,0,0,18446743532692948992ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000666;stats[0]++;stats[1]+=6;}
stats[668]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,6291456UL))return 2000667;
stats[669]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545160512000ULL),((void*)545154220544ULL),((void*)545122154496ULL),((void*)548212785152ULL),((void*)545122138624ULL),((void*)545122318080ULL));
stats[670]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000669;}
stats[671]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545122154496ULL),((void*)545122318080ULL));
stats[672]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545122319104ULL),((void*)545122318080ULL));
stats[673]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545160512000ULL)[r];unsigned b=((const unsigned*)545160512000ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000672;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692951040ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000672;stats[0]++;stats[1]+=3;}
stats[674]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545160774400ULL)[r];unsigned b=((const unsigned*)545160774400ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000673;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692953088ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000673;stats[0]++;stats[1]+=3;}
stats[675]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545161036800ULL)[r];unsigned b=((const unsigned*)545161036800ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000674;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692955136ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000674;stats[0]++;stats[1]+=3;}
stats[676]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154023424ULL,393216UL))return 2000675;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154023424ULL),393216UL);
stats[677]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154416640ULL,393216UL))return 2000676;
stats[678]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154809856ULL,786432UL))return 2000677;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140641792ULL),((void*)545154809856ULL),786432UL);
stats[679]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545128171776ULL),((void*)545139855360ULL),((void*)545154416640ULL),((void*)545122318080ULL),((void*)545122154496ULL),((void*)548111724544ULL));
stats[680]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545126140160ULL),((void*)545140641792ULL),((void*)545122319104ULL),((void*)548074049536ULL));
stats[681]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long))545139576832ULL)(((void*)545122154496ULL),((void*)545128171776ULL),((void*)545126140160ULL),value1);
stats[682]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139572736ULL)(((void*)545129744640ULL),((void*)545128958208ULL),((void*)545128171776ULL),((void*)545126140160ULL),((void*)545122154496ULL),((void*)545122315008ULL),value1);
stats[683]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545126140160ULL),((void*)545129744640ULL),value1);
stats[684]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545126140160ULL),((void*)545122154496ULL));
stats[685]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000684;}
stats[686]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000685;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692957184ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000685;stats[0]++;stats[1]+=3;}
stats[687]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,131072UL))return 2000686;
stats[688]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545122863360ULL),((void*)545154220544ULL),((void*)545122154496ULL),((void*)548072067072ULL));
stats[689]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122994432ULL),((void*)545122863360ULL),value1);
stats[690]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545122863360ULL),((void*)545122994432ULL),((void*)545122732288ULL),((void*)545122138880ULL));
stats[691]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122732288ULL),((void*)545122863360ULL),value1);
stats[692]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545154023424ULL),((void*)545122732288ULL),((void*)545122154496ULL));
stats[693]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000692;}
stats[694]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000693;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692959232ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000693;stats[0]++;stats[1]+=3;}
stats[695]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154089472ULL,786432UL))return 2000694;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139921408ULL),((void*)545154089472ULL),786432UL);
stats[696]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545126140160ULL),((void*)545139921408ULL),((void*)545122154496ULL),((void*)548072460288ULL));
stats[697]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122154496ULL),((void*)545126140160ULL),value1);
stats[698]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545128171776ULL),((void*)545129744640ULL),((void*)545126140160ULL),((void*)545122154496ULL),((void*)545122320384ULL),((void*)545122320128ULL),value1);
stats[699]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545126140160ULL),((void*)545128171776ULL),value1);
stats[700]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545128171776ULL),((void*)545126140160ULL),value1);
stats[701]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122154496ULL),value1);
stats[702]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545122154752ULL),value0,value1);
stats[703]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122732288ULL),((void*)545123387648ULL),value1);
stats[704]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545128958208ULL),((void*)545128171776ULL),((void*)545122289152ULL),((void*)545122154496ULL));
stats[705]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545128958208ULL),((void*)545122136064ULL));
stats[706]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000705;}
stats[707]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000706;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692961280ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000706;stats[0]++;stats[1]+=3;}
stats[708]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,1310720UL))return 2000707;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140052480ULL),((void*)545154220544ULL),1310720UL);
stats[709]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233993728ULL)(((void*)545128171776ULL),((void*)545140052480ULL),((void*)545122136064ULL),((void*)548223393792ULL));
stats[710]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139675136ULL)(((void*)545126926592ULL),((void*)545128171776ULL),value1);
stats[711]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139671040ULL)(((void*)545122289152ULL),((void*)545128171776ULL),value1);
stats[712]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139666944ULL)(((void*)545122289664ULL),((void*)545128171776ULL),value1);
stats[713]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139662848ULL)(((void*)545129482496ULL),((void*)545128171776ULL),((void*)545126926592ULL),((void*)545122301440ULL),value1);
stats[714]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139658752ULL)(((void*)545122863360ULL),((void*)545128171776ULL),((void*)545122289152ULL),((void*)545122301952ULL),value1);
stats[715]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545130531072ULL),((void*)545129482496ULL),((void*)545930379264ULL),value1,value0);
stats[716]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long,long long))545139650560ULL)(((void*)545996767232ULL),((void*)545122863360ULL),((void*)545930379264ULL),((void*)545128171776ULL),((void*)545122289664ULL),value0,value1);
stats[717]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545128171776ULL),((void*)545130531072ULL),((void*)545996767232ULL),((void*)545122154752ULL),((void*)545122154496ULL));
stats[718]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545129220352ULL),((void*)545128171776ULL),value1);
stats[719]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545154023424ULL),((void*)545129220352ULL),((void*)545122301440ULL));
stats[720]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000719;}
stats[721]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000720;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692963328ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000720;stats[0]++;stats[1]+=3;}
stats[722]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154286080ULL,786432UL))return 2000721;
stats[723]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545128171776ULL),((void*)545154286080ULL),((void*)545122301440ULL),((void*)548074016768ULL));
stats[724]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122301440ULL),((void*)545128171776ULL),value1);
stats[725]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545128958208ULL),((void*)545126140160ULL),((void*)545128171776ULL),((void*)545122301440ULL),((void*)545122295296ULL),value1);
stats[726]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545128171776ULL),((void*)545128958208ULL),value1);
stats[727]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545126140160ULL),((void*)545128171776ULL),((void*)545122292224ULL),((void*)545122154496ULL));
stats[728]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545154023424ULL),((void*)545126140160ULL),((void*)545122154496ULL));
stats[729]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000728;}
stats[730]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000729;}
{struct Submit submit={5,6000,0,6,0,0,18446743532692965376ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000729;stats[0]++;stats[1]+=6;}
stats[731]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,6291456UL))return 2000730;
stats[732]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545160512000ULL),((void*)545154220544ULL),((void*)545122154496ULL),((void*)548113629184ULL),((void*)545122139136ULL),((void*)545122301440ULL));
stats[733]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000732;}
stats[734]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545122154496ULL),((void*)545122301440ULL));
stats[735]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545122136064ULL),((void*)545122301440ULL));
stats[736]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545160512000ULL)[r];unsigned b=((const unsigned*)545160512000ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000735;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692967424ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000735;stats[0]++;stats[1]+=3;}
stats[737]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545160774400ULL)[r];unsigned b=((const unsigned*)545160774400ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000736;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692969472ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000736;stats[0]++;stats[1]+=3;}
stats[738]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545161036800ULL)[r];unsigned b=((const unsigned*)545161036800ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000737;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692971520ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000737;stats[0]++;stats[1]+=3;}
stats[739]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154023424ULL,393216UL))return 2000738;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154023424ULL),393216UL);
stats[740]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154416640ULL,393216UL))return 2000739;
stats[741]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154809856ULL,786432UL))return 2000740;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140641792ULL),((void*)545154809856ULL),786432UL);
stats[742]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545128171776ULL),((void*)545139855360ULL),((void*)545154416640ULL),((void*)545122301440ULL),((void*)545122154496ULL),((void*)548074033152ULL));
stats[743]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545126140160ULL),((void*)545140641792ULL),((void*)545122136064ULL),((void*)548074024960ULL));
stats[744]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long))545139576832ULL)(((void*)545122154496ULL),((void*)545128171776ULL),((void*)545126140160ULL),value1);
stats[745]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139572736ULL)(((void*)545129744640ULL),((void*)545128958208ULL),((void*)545128171776ULL),((void*)545126140160ULL),((void*)545122154496ULL),((void*)545122298368ULL),value1);
stats[746]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545126140160ULL),((void*)545129744640ULL),value1);
stats[747]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545126140160ULL),((void*)545122154496ULL));
stats[748]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000747;}
stats[749]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000748;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692973568ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000748;stats[0]++;stats[1]+=3;}
stats[750]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,131072UL))return 2000749;
stats[751]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545122863360ULL),((void*)545154220544ULL),((void*)545122154496ULL),((void*)548073615360ULL));
stats[752]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122994432ULL),((void*)545122863360ULL),value1);
stats[753]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545122863360ULL),((void*)545122994432ULL),((void*)545122732288ULL),((void*)545122139392ULL));
stats[754]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122732288ULL),((void*)545122863360ULL),value1);
stats[755]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545154023424ULL),((void*)545122732288ULL),((void*)545122154496ULL));
stats[756]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000755;}
stats[757]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000756;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692975616ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000756;stats[0]++;stats[1]+=3;}
stats[758]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154089472ULL,786432UL))return 2000757;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139921408ULL),((void*)545154089472ULL),786432UL);
stats[759]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545122732288ULL),((void*)545139921408ULL),((void*)545122154496ULL),((void*)548074008576ULL));
stats[760]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122154496ULL),((void*)545122732288ULL),value1);
stats[761]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545126140160ULL),((void*)545129744640ULL),((void*)545122732288ULL),((void*)545122154496ULL),((void*)545122302720ULL),((void*)545122302464ULL),value1);
stats[762]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545122732288ULL),((void*)545126140160ULL),value1);
stats[763]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545126140160ULL),((void*)545122732288ULL),value1);
stats[764]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122154496ULL),value1);
stats[765]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545122154752ULL),value0,value1);
stats[766]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545128171776ULL),((void*)545123518720ULL),value1);
stats[767]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545128302848ULL),((void*)545126140160ULL),((void*)545122272512ULL),((void*)545122154496ULL));
stats[768]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545128302848ULL),((void*)545122272512ULL));
stats[769]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000768;}
stats[770]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000769;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692977664ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000769;stats[0]++;stats[1]+=3;}
stats[771]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,1310720UL))return 2000770;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140052480ULL),((void*)545154220544ULL),1310720UL);
stats[772]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233993728ULL)(((void*)545128302848ULL),((void*)545140052480ULL),((void*)545122272512ULL),((void*)548223307776ULL));
stats[773]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139675136ULL)(((void*)545122289152ULL),((void*)545128302848ULL),value1);
stats[774]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139671040ULL)(((void*)545122272512ULL),((void*)545128302848ULL),value1);
stats[775]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139666944ULL)(((void*)545122273024ULL),((void*)545128302848ULL),value1);
stats[776]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139662848ULL)(((void*)545129613568ULL),((void*)545128302848ULL),((void*)545122289152ULL),((void*)545122284800ULL),value1);
stats[777]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139658752ULL)(((void*)545123518720ULL),((void*)545128302848ULL),((void*)545122272512ULL),((void*)545122285312ULL),value1);
stats[778]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545130662144ULL),((void*)545129613568ULL),((void*)545930379264ULL),value1,value0);
stats[779]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long,long long))545139650560ULL)(((void*)545995194368ULL),((void*)545123518720ULL),((void*)545930379264ULL),((void*)545128302848ULL),((void*)545122273024ULL),value0,value1);
stats[780]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545128302848ULL),((void*)545130662144ULL),((void*)545995194368ULL),((void*)545122154752ULL),((void*)545122154496ULL));
stats[781]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545129351424ULL),((void*)545128302848ULL),value1);
stats[782]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545154023424ULL),((void*)545129351424ULL),((void*)545122284800ULL));
stats[783]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000782;}
stats[784]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000783;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692979712ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000783;stats[0]++;stats[1]+=3;}
stats[785]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154286080ULL,786432UL))return 2000784;
stats[786]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545126140160ULL),((void*)545154286080ULL),((void*)545122284800ULL),((void*)548073984000ULL));
stats[787]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122284800ULL),((void*)545126140160ULL),value1);
stats[788]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545128302848ULL),((void*)545122732288ULL),((void*)545126140160ULL),((void*)545122284800ULL),((void*)545122278656ULL),value1);
stats[789]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545126140160ULL),((void*)545128302848ULL),value1);
stats[790]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545122732288ULL),((void*)545126140160ULL),((void*)545122275584ULL),((void*)545122154496ULL));
stats[791]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545154023424ULL),((void*)545122732288ULL),((void*)545122154496ULL));
stats[792]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000791;}
stats[793]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000792;}
{struct Submit submit={5,6000,0,6,0,0,18446743532692981760ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000792;stats[0]++;stats[1]+=6;}
stats[794]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,6291456UL))return 2000793;
stats[795]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545160512000ULL),((void*)545154220544ULL),((void*)545122154496ULL),((void*)548113580032ULL),((void*)545122139648ULL),((void*)545122284800ULL));
stats[796]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000795;}
stats[797]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545122154496ULL),((void*)545122284800ULL));
stats[798]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545122136064ULL),((void*)545122284800ULL));
stats[799]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545160512000ULL)[r];unsigned b=((const unsigned*)545160512000ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000798;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692983808ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000798;stats[0]++;stats[1]+=3;}
stats[800]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545160774400ULL)[r];unsigned b=((const unsigned*)545160774400ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000799;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692985856ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000799;stats[0]++;stats[1]+=3;}
stats[801]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545161036800ULL)[r];unsigned b=((const unsigned*)545161036800ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000800;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692987904ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000800;stats[0]++;stats[1]+=3;}
stats[802]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154023424ULL,393216UL))return 2000801;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154023424ULL),393216UL);
stats[803]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154416640ULL,393216UL))return 2000802;
stats[804]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154809856ULL,786432UL))return 2000803;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140641792ULL),((void*)545154809856ULL),786432UL);
stats[805]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545126140160ULL),((void*)545139855360ULL),((void*)545154416640ULL),((void*)545122284800ULL),((void*)545122154496ULL),((void*)548074000384ULL));
stats[806]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545122732288ULL),((void*)545140641792ULL),((void*)545122136064ULL),((void*)548073992192ULL));
stats[807]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long))545139576832ULL)(((void*)545122154496ULL),((void*)545126140160ULL),((void*)545122732288ULL),value1);
stats[808]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139572736ULL)(((void*)545129089280ULL),((void*)545128302848ULL),((void*)545126140160ULL),((void*)545122732288ULL),((void*)545122154496ULL),((void*)545122281728ULL),value1);
stats[809]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545128302848ULL),((void*)545129089280ULL),value1);
stats[810]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545128302848ULL),((void*)545122154496ULL));
stats[811]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000810;}
stats[812]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000811;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692989952ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000811;stats[0]++;stats[1]+=3;}
stats[813]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,131072UL))return 2000812;
stats[814]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545128302848ULL),((void*)545154220544ULL),((void*)545122154496ULL),((void*)548073979904ULL));
stats[815]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545128433920ULL),((void*)545128302848ULL),value1);
stats[816]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545128302848ULL),((void*)545128433920ULL),((void*)545128171776ULL),((void*)545122139904ULL));
stats[817]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545128171776ULL),((void*)545128302848ULL),value1);
stats[818]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545154023424ULL),((void*)545128171776ULL),((void*)545122154496ULL));
stats[819]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000818;}
stats[820]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000819;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692992000ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000819;stats[0]++;stats[1]+=3;}
stats[821]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154089472ULL,786432UL))return 2000820;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139921408ULL),((void*)545154089472ULL),786432UL);
stats[822]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545126140160ULL),((void*)545139921408ULL),((void*)545122154496ULL),((void*)548073971712ULL));
stats[823]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122154496ULL),((void*)545126140160ULL),value1);
stats[824]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545122732288ULL),((void*)545129089280ULL),((void*)545126140160ULL),((void*)545122154496ULL),((void*)545122286080ULL),((void*)545122285824ULL),value1);
stats[825]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545126140160ULL),((void*)545122732288ULL),value1);
stats[826]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545122732288ULL),((void*)545126140160ULL),value1);
stats[827]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122154496ULL),value1);
stats[828]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545122154752ULL),value0,value1);
stats[829]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545123518720ULL),((void*)545123649792ULL),value1);
stats[830]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545128171776ULL),((void*)545122732288ULL),((void*)545122255872ULL),((void*)545122154496ULL));
stats[831]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545128171776ULL),((void*)545122255872ULL));
stats[832]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000831;}
stats[833]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000832;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692994048ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000832;stats[0]++;stats[1]+=3;}
stats[834]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,1310720UL))return 2000833;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140052480ULL),((void*)545154220544ULL),1310720UL);
stats[835]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233993728ULL)(((void*)545128171776ULL),((void*)545140052480ULL),((void*)545122255872ULL),((void*)548223295488ULL));
stats[836]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139675136ULL)(((void*)545122136064ULL),((void*)545128171776ULL),value1);
stats[837]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139671040ULL)(((void*)545122255872ULL),((void*)545128171776ULL),value1);
stats[838]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139666944ULL)(((void*)545122256384ULL),((void*)545128171776ULL),value1);
stats[839]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139662848ULL)(((void*)545129482496ULL),((void*)545128171776ULL),((void*)545122136064ULL),((void*)545122268160ULL),value1);
stats[840]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139658752ULL)(((void*)545123649792ULL),((void*)545128171776ULL),((void*)545122255872ULL),((void*)545122268672ULL),value1);
stats[841]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545130531072ULL),((void*)545129482496ULL),((void*)545930379264ULL),value1,value0);
stats[842]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long,long long))545139650560ULL)(((void*)545994670080ULL),((void*)545123649792ULL),((void*)545930379264ULL),((void*)545128171776ULL),((void*)545122256384ULL),value0,value1);
stats[843]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545128171776ULL),((void*)545130531072ULL),((void*)545994670080ULL),((void*)545122154752ULL),((void*)545122154496ULL));
stats[844]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545129220352ULL),((void*)545128171776ULL),value1);
stats[845]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545154023424ULL),((void*)545129220352ULL),((void*)545122268160ULL));
stats[846]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000845;}
stats[847]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000846;}
{struct Submit submit={5,6000,0,3,0,0,18446743532692996096ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000846;stats[0]++;stats[1]+=3;}
stats[848]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154286080ULL,786432UL))return 2000847;
stats[849]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545122732288ULL),((void*)545154286080ULL),((void*)545122268160ULL),((void*)548073947136ULL));
stats[850]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122268160ULL),((void*)545122732288ULL),value1);
stats[851]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545128171776ULL),((void*)545126140160ULL),((void*)545122732288ULL),((void*)545122268160ULL),((void*)545122262016ULL),value1);
stats[852]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545122732288ULL),((void*)545128171776ULL),value1);
stats[853]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545126140160ULL),((void*)545122732288ULL),((void*)545122258944ULL),((void*)545122154496ULL));
stats[854]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545154023424ULL),((void*)545126140160ULL),((void*)545122154496ULL));
stats[855]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000854;}
stats[856]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000855;}
{struct Submit submit={5,6000,0,6,0,0,18446743532692998144ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000855;stats[0]++;stats[1]+=6;}
stats[857]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,6291456UL))return 2000856;
stats[858]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545160512000ULL),((void*)545154220544ULL),((void*)545122154496ULL),((void*)548113530880ULL),((void*)545122140160ULL),((void*)545122268160ULL));
stats[859]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000858;}
stats[860]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545122154496ULL),((void*)545122268160ULL));
stats[861]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545122136064ULL),((void*)545122268160ULL));
stats[862]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545160512000ULL)[r];unsigned b=((const unsigned*)545160512000ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000861;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693000192ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000861;stats[0]++;stats[1]+=3;}
stats[863]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545160774400ULL)[r];unsigned b=((const unsigned*)545160774400ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000862;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693002240ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000862;stats[0]++;stats[1]+=3;}
stats[864]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545161036800ULL)[r];unsigned b=((const unsigned*)545161036800ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000863;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693004288ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000863;stats[0]++;stats[1]+=3;}
stats[865]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154023424ULL,393216UL))return 2000864;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154023424ULL),393216UL);
stats[866]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154416640ULL,393216UL))return 2000865;
stats[867]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154809856ULL,786432UL))return 2000866;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140641792ULL),((void*)545154809856ULL),786432UL);
stats[868]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545122732288ULL),((void*)545139855360ULL),((void*)545154416640ULL),((void*)545122268160ULL),((void*)545122154496ULL),((void*)548073963520ULL));
stats[869]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545126140160ULL),((void*)545140641792ULL),((void*)545122136064ULL),((void*)548073955328ULL));
stats[870]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long))545139576832ULL)(((void*)545122154496ULL),((void*)545122732288ULL),((void*)545126140160ULL),value1);
stats[871]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139572736ULL)(((void*)545128958208ULL),((void*)545128171776ULL),((void*)545122732288ULL),((void*)545126140160ULL),((void*)545122154496ULL),((void*)545122265088ULL),value1);
stats[872]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545128171776ULL),((void*)545128958208ULL),value1);
stats[873]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545128171776ULL),((void*)545122154496ULL));
stats[874]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000873;}
stats[875]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000874;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693006336ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000874;stats[0]++;stats[1]+=3;}
stats[876]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,131072UL))return 2000875;
stats[877]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545123649792ULL),((void*)545154220544ULL),((void*)545122154496ULL),((void*)548073943040ULL));
stats[878]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122732288ULL),((void*)545123649792ULL),value1);
stats[879]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545123649792ULL),((void*)545122732288ULL),((void*)545123518720ULL),((void*)545122140416ULL));
stats[880]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545128171776ULL),((void*)545123649792ULL),value1);
stats[881]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545154023424ULL),((void*)545128171776ULL),((void*)545122154496ULL));
stats[882]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000881;}
stats[883]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000882;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693008384ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000882;stats[0]++;stats[1]+=3;}
stats[884]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154089472ULL,786432UL))return 2000883;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139921408ULL),((void*)545154089472ULL),786432UL);
stats[885]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545128171776ULL),((void*)545139921408ULL),((void*)545122154496ULL),((void*)548073934848ULL));
stats[886]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122154496ULL),((void*)545128171776ULL),value1);
stats[887]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545126140160ULL),((void*)545128958208ULL),((void*)545128171776ULL),((void*)545122154496ULL),((void*)545122269440ULL),((void*)545122269184ULL),value1);
stats[888]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545122732288ULL),((void*)545126140160ULL),value1);
stats[889]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545126140160ULL),((void*)545122732288ULL),value1);
stats[890]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122154496ULL),value1);
stats[891]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545122154752ULL),value0,value1);
stats[892]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122255872ULL),((void*)545123780864ULL),value1);
stats[893]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545128171776ULL),((void*)545126140160ULL),((void*)545122239232ULL),((void*)545122154496ULL));
stats[894]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545128171776ULL),((void*)545122386944ULL));
stats[895]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000894;}
stats[896]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000895;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693010432ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000895;stats[0]++;stats[1]+=3;}
stats[897]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,1310720UL))return 2000896;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140052480ULL),((void*)545154220544ULL),1310720UL);
stats[898]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233993728ULL)(((void*)545128171776ULL),((void*)545140052480ULL),((void*)545122386944ULL),((void*)548223283200ULL));
stats[899]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139675136ULL)(((void*)545122136064ULL),((void*)545128171776ULL),value1);
stats[900]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139671040ULL)(((void*)545122140160ULL),((void*)545128171776ULL),value1);
stats[901]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139666944ULL)(((void*)545122239232ULL),((void*)545128171776ULL),value1);
stats[902]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139662848ULL)(((void*)545129482496ULL),((void*)545128171776ULL),((void*)545122136064ULL),((void*)545122251520ULL),value1);
stats[903]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139658752ULL)(((void*)545123518720ULL),((void*)545128171776ULL),((void*)545122140160ULL),((void*)545122252032ULL),value1);
stats[904]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545130531072ULL),((void*)545129482496ULL),((void*)545930379264ULL),value1,value0);
stats[905]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long,long long))545139650560ULL)(((void*)545994145792ULL),((void*)545123518720ULL),((void*)545930379264ULL),((void*)545128171776ULL),((void*)545122239232ULL),value0,value1);
stats[906]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545128171776ULL),((void*)545130531072ULL),((void*)545994145792ULL),((void*)545122154752ULL),((void*)545122154496ULL));
stats[907]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545129220352ULL),((void*)545128171776ULL),value1);
stats[908]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545154023424ULL),((void*)545129220352ULL),((void*)545122251520ULL));
stats[909]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000908;}
stats[910]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000909;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693012480ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000909;stats[0]++;stats[1]+=3;}
stats[911]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154286080ULL,786432UL))return 2000910;
stats[912]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545126140160ULL),((void*)545154286080ULL),((void*)545122251520ULL),((void*)548073910272ULL));
stats[913]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122251520ULL),((void*)545126140160ULL),value1);
stats[914]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545128171776ULL),((void*)545122732288ULL),((void*)545126140160ULL),((void*)545122251520ULL),((void*)545122245376ULL),value1);
stats[915]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545126140160ULL),((void*)545128171776ULL),value1);
stats[916]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545122732288ULL),((void*)545126140160ULL),((void*)545122242304ULL),((void*)545122154496ULL));
stats[917]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545154023424ULL),((void*)545122732288ULL),((void*)545122154496ULL));
stats[918]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000917;}
stats[919]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000918;}
{struct Submit submit={5,6000,0,6,0,0,18446743532693014528ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000918;stats[0]++;stats[1]+=6;}
stats[920]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,6291456UL))return 2000919;
stats[921]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545160512000ULL),((void*)545154220544ULL),((void*)545122154496ULL),((void*)548113481728ULL),((void*)545122140672ULL),((void*)545122251520ULL));
stats[922]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000921;}
stats[923]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545122154496ULL),((void*)545122251520ULL));
stats[924]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545122386944ULL),((void*)545122251520ULL));
stats[925]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545160512000ULL)[r];unsigned b=((const unsigned*)545160512000ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000924;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693016576ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000924;stats[0]++;stats[1]+=3;}
stats[926]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545160774400ULL)[r];unsigned b=((const unsigned*)545160774400ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000925;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693018624ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000925;stats[0]++;stats[1]+=3;}
stats[927]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545161036800ULL)[r];unsigned b=((const unsigned*)545161036800ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000926;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693020672ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000926;stats[0]++;stats[1]+=3;}
stats[928]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154023424ULL,393216UL))return 2000927;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154023424ULL),393216UL);
stats[929]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154416640ULL,393216UL))return 2000928;
stats[930]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154809856ULL,786432UL))return 2000929;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140641792ULL),((void*)545154809856ULL),786432UL);
stats[931]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545126140160ULL),((void*)545139855360ULL),((void*)545154416640ULL),((void*)545122251520ULL),((void*)545122154496ULL),((void*)548073926656ULL));
stats[932]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545122732288ULL),((void*)545140641792ULL),((void*)545122386944ULL),((void*)548073918464ULL));
stats[933]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long))545139576832ULL)(((void*)545122154496ULL),((void*)545126140160ULL),((void*)545122732288ULL),value1);
stats[934]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139572736ULL)(((void*)545128958208ULL),((void*)545128171776ULL),((void*)545126140160ULL),((void*)545122732288ULL),((void*)545122154496ULL),((void*)545122248448ULL),value1);
stats[935]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545128171776ULL),((void*)545128958208ULL),value1);
stats[936]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545128171776ULL),((void*)545122154496ULL));
stats[937]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000936;}
stats[938]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000937;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693022720ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000937;stats[0]++;stats[1]+=3;}
stats[939]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,131072UL))return 2000938;
stats[940]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545128171776ULL),((void*)545154220544ULL),((void*)545122154496ULL),((void*)548073906176ULL));
stats[941]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545128302848ULL),((void*)545128171776ULL),value1);
stats[942]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545128171776ULL),((void*)545128302848ULL),((void*)545122255872ULL),((void*)545122140928ULL));
stats[943]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122255872ULL),((void*)545128171776ULL),value1);
stats[944]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545154023424ULL),((void*)545122255872ULL),((void*)545122154496ULL));
stats[945]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000944;}
stats[946]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000945;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693024768ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000945;stats[0]++;stats[1]+=3;}
stats[947]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154089472ULL,786432UL))return 2000946;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139921408ULL),((void*)545154089472ULL),786432UL);
stats[948]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545128171776ULL),((void*)545139921408ULL),((void*)545122154496ULL),((void*)548073897984ULL));
stats[949]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122154496ULL),((void*)545128171776ULL),value1);
stats[950]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545126140160ULL),((void*)545128958208ULL),((void*)545128171776ULL),((void*)545122154496ULL),((void*)545122252800ULL),((void*)545122252544ULL),value1);
stats[951]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545122732288ULL),((void*)545126140160ULL),value1);
stats[952]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545126140160ULL),((void*)545122732288ULL),value1);
stats[953]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122154496ULL),value1);
stats[954]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545122154752ULL),value0,value1);
stats[955]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122239232ULL),((void*)545123911936ULL),value1);
stats[956]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545128171776ULL),((void*)545126140160ULL),((void*)545122221568ULL),((void*)545122154496ULL));
stats[957]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545128171776ULL),((void*)545122221568ULL));
stats[958]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000957;}
stats[959]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000958;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693026816ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000958;stats[0]++;stats[1]+=3;}
stats[960]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,2621440UL))return 2000959;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140052480ULL),((void*)545154220544ULL),2621440UL);
stats[961]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233596416ULL)(((void*)545128171776ULL),((void*)545140052480ULL),((void*)545122221568ULL),((void*)548214177792ULL));
stats[962]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139326976ULL)(((void*)545122136064ULL),((void*)545128171776ULL),value1);
stats[963]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139322880ULL)(((void*)545122140160ULL),((void*)545128171776ULL),value1);
stats[964]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139318784ULL)(((void*)545122140672ULL),((void*)545128171776ULL),value1);
stats[965]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139314688ULL)(((void*)545130793216ULL),((void*)545128171776ULL),((void*)545122136064ULL),((void*)545122233856ULL),value1);
stats[966]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139310592ULL)(((void*)545123518720ULL),((void*)545128171776ULL),((void*)545122140160ULL),((void*)545122234880ULL),value1);
stats[967]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139306496ULL)(((void*)545132890368ULL),((void*)545130793216ULL),((void*)545546043392ULL),value1,value0);
stats[968]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long,long long))545139302400ULL)(((void*)545966555136ULL),((void*)545123518720ULL),((void*)545546043392ULL),((void*)545128171776ULL),((void*)545122140672ULL),value0,value1);
stats[969]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139290112ULL)(((void*)545128171776ULL),((void*)545132890368ULL),((void*)545966555136ULL),((void*)545122154752ULL),((void*)545122154496ULL));
stats[970]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139286016ULL)(((void*)545130268928ULL),((void*)545128171776ULL),value1);
stats[971]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139281920ULL)(((void*)545131317504ULL),((void*)545128171776ULL),value1);
stats[972]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545154023424ULL),((void*)545130268928ULL),((void*)545122154752ULL));
stats[973]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545154285824ULL),((void*)545131317504ULL),((void*)545122233856ULL));
stats[974]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000973;}
stats[975]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,262400ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000974;}
stats[976]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000975;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693028864ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000975;stats[0]++;stats[1]+=3;}
stats[977]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545154285824ULL)[r];unsigned b=((const unsigned*)545154285824ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000976;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693030912ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000976;stats[0]++;stats[1]+=3;}
stats[978]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154548224ULL,393216UL))return 2000977;
stats[979]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154941440ULL,393216UL))return 2000978;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154941440ULL),393216UL);
stats[980]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545126140160ULL),((void*)545154548224ULL),((void*)545139855360ULL),((void*)545122154752ULL),((void*)545122233856ULL),((void*)548073873408ULL));
stats[981]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122233856ULL),((void*)545126140160ULL),value1);
stats[982]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545128171776ULL),((void*)545122732288ULL),((void*)545126140160ULL),((void*)545122233856ULL),((void*)545122227712ULL),value1);
stats[983]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545126140160ULL),((void*)545128171776ULL),value1);
stats[984]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545122732288ULL),((void*)545126140160ULL),((void*)545122224640ULL),((void*)545122154496ULL));
stats[985]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545154023424ULL),((void*)545122732288ULL),((void*)545122154496ULL));
stats[986]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000985;}
stats[987]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000986;}
{struct Submit submit={5,6000,0,6,0,0,18446743532693032960ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000986;stats[0]++;stats[1]+=6;}
stats[988]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,6291456UL))return 2000987;
stats[989]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545160512000ULL),((void*)545154220544ULL),((void*)545122154496ULL),((void*)548113432576ULL),((void*)545122141184ULL),((void*)545122233856ULL));
stats[990]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000989;}
stats[991]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545122154496ULL),((void*)545122233856ULL));
stats[992]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545122234880ULL),((void*)545122233856ULL));
stats[993]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545160512000ULL)[r];unsigned b=((const unsigned*)545160512000ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000992;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693035008ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000992;stats[0]++;stats[1]+=3;}
stats[994]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545160774400ULL)[r];unsigned b=((const unsigned*)545160774400ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000993;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693037056ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000993;stats[0]++;stats[1]+=3;}
stats[995]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545161036800ULL)[r];unsigned b=((const unsigned*)545161036800ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000994;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693039104ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000994;stats[0]++;stats[1]+=3;}
stats[996]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154023424ULL,393216UL))return 2000995;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154023424ULL),393216UL);
stats[997]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154416640ULL,393216UL))return 2000996;
stats[998]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154809856ULL,786432UL))return 2000997;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140641792ULL),((void*)545154809856ULL),786432UL);
stats[999]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545126140160ULL),((void*)545139855360ULL),((void*)545154416640ULL),((void*)545122233856ULL),((void*)545122154496ULL),((void*)548073889792ULL));
stats[1000]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545122732288ULL),((void*)545140641792ULL),((void*)545122234880ULL),((void*)548073881600ULL));
stats[1001]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long))545139576832ULL)(((void*)545122154496ULL),((void*)545126140160ULL),((void*)545122732288ULL),value1);
stats[1002]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139572736ULL)(((void*)545128958208ULL),((void*)545128171776ULL),((void*)545126140160ULL),((void*)545122732288ULL),((void*)545122154496ULL),((void*)545122230784ULL),value1);
stats[1003]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545128171776ULL),((void*)545128958208ULL),value1);
stats[1004]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545128171776ULL),((void*)545122154496ULL));
stats[1005]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001004;}
stats[1006]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001005;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693041152ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001005;stats[0]++;stats[1]+=3;}
stats[1007]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,131072UL))return 2001006;
stats[1008]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545128171776ULL),((void*)545154220544ULL),((void*)545122154496ULL),((void*)548073869312ULL));
stats[1009]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545128302848ULL),((void*)545128171776ULL),value1);
stats[1010]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545128171776ULL),((void*)545128302848ULL),((void*)545122239232ULL),((void*)545122141440ULL));
stats[1011]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122239232ULL),((void*)545128171776ULL),value1);
stats[1012]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545154023424ULL),((void*)545122239232ULL),((void*)545122154496ULL));
stats[1013]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001012;}
stats[1014]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001013;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693043200ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001013;stats[0]++;stats[1]+=3;}
stats[1015]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154089472ULL,786432UL))return 2001014;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139921408ULL),((void*)545154089472ULL),786432UL);
stats[1016]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545128171776ULL),((void*)545139921408ULL),((void*)545122154496ULL),((void*)548073861120ULL));
stats[1017]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122154496ULL),((void*)545128171776ULL),value1);
stats[1018]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545126140160ULL),((void*)545128958208ULL),((void*)545128171776ULL),((void*)545122154496ULL),((void*)545122236160ULL),((void*)545122235904ULL),value1);
stats[1019]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545122732288ULL),((void*)545126140160ULL),value1);
stats[1020]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545126140160ULL),((void*)545122732288ULL),value1);
stats[1021]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122154496ULL),value1);
stats[1022]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545122154752ULL),value0,value1);
stats[1023]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122221568ULL),((void*)545124043008ULL),value1);
stats[1024]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545128171776ULL),((void*)545126140160ULL),((void*)545122204928ULL),((void*)545122154496ULL));
stats[1025]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545128171776ULL),((void*)545122204928ULL));
stats[1026]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001025;}
stats[1027]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001026;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693045248ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001026;stats[0]++;stats[1]+=3;}
stats[1028]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,1310720UL))return 2001027;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140052480ULL),((void*)545154220544ULL),1310720UL);
stats[1029]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233993728ULL)(((void*)545128171776ULL),((void*)545140052480ULL),((void*)545122204928ULL),((void*)548214165504ULL));
stats[1030]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139675136ULL)(((void*)545122136064ULL),((void*)545128171776ULL),value1);
stats[1031]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139671040ULL)(((void*)545122140160ULL),((void*)545128171776ULL),value1);
stats[1032]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139666944ULL)(((void*)545122140672ULL),((void*)545128171776ULL),value1);
stats[1033]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139662848ULL)(((void*)545129482496ULL),((void*)545128171776ULL),((void*)545122136064ULL),((void*)545122217216ULL),value1);
stats[1034]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139658752ULL)(((void*)545123518720ULL),((void*)545128171776ULL),((void*)545122140160ULL),((void*)545122217728ULL),value1);
stats[1035]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545130531072ULL),((void*)545129482496ULL),((void*)545930379264ULL),value1,value0);
stats[1036]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long,long long))545139650560ULL)(((void*)545966030848ULL),((void*)545123518720ULL),((void*)545930379264ULL),((void*)545128171776ULL),((void*)545122140672ULL),value0,value1);
stats[1037]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545128171776ULL),((void*)545130531072ULL),((void*)545966030848ULL),((void*)545122154752ULL),((void*)545122154496ULL));
stats[1038]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545129220352ULL),((void*)545128171776ULL),value1);
stats[1039]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545154023424ULL),((void*)545129220352ULL),((void*)545122217216ULL));
stats[1040]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001039;}
stats[1041]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001040;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693047296ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001040;stats[0]++;stats[1]+=3;}
stats[1042]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154286080ULL,786432UL))return 2001041;
stats[1043]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545126140160ULL),((void*)545154286080ULL),((void*)545122217216ULL),((void*)548073836544ULL));
stats[1044]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122217216ULL),((void*)545126140160ULL),value1);
stats[1045]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545128171776ULL),((void*)545122732288ULL),((void*)545126140160ULL),((void*)545122217216ULL),((void*)545122211072ULL),value1);
stats[1046]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545126140160ULL),((void*)545128171776ULL),value1);
stats[1047]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545122732288ULL),((void*)545126140160ULL),((void*)545122208000ULL),((void*)545122154496ULL));
stats[1048]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545154023424ULL),((void*)545122732288ULL),((void*)545122154496ULL));
stats[1049]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001048;}
stats[1050]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001049;}
{struct Submit submit={5,6000,0,6,0,0,18446743532693049344ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001049;stats[0]++;stats[1]+=6;}
stats[1051]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,6291456UL))return 2001050;
stats[1052]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545160512000ULL),((void*)545154220544ULL),((void*)545122154496ULL),((void*)548113383424ULL),((void*)545122141696ULL),((void*)545122217216ULL));
stats[1053]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001052;}
stats[1054]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545122154496ULL),((void*)545122217216ULL));
stats[1055]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545122136064ULL),((void*)545122217216ULL));
stats[1056]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545160512000ULL)[r];unsigned b=((const unsigned*)545160512000ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001055;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693051392ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001055;stats[0]++;stats[1]+=3;}
stats[1057]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545160774400ULL)[r];unsigned b=((const unsigned*)545160774400ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001056;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693053440ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001056;stats[0]++;stats[1]+=3;}
stats[1058]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545161036800ULL)[r];unsigned b=((const unsigned*)545161036800ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001057;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693055488ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001057;stats[0]++;stats[1]+=3;}
stats[1059]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154023424ULL,393216UL))return 2001058;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154023424ULL),393216UL);
stats[1060]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154416640ULL,393216UL))return 2001059;
stats[1061]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154809856ULL,786432UL))return 2001060;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140641792ULL),((void*)545154809856ULL),786432UL);
stats[1062]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545126140160ULL),((void*)545139855360ULL),((void*)545154416640ULL),((void*)545122217216ULL),((void*)545122154496ULL),((void*)548073852928ULL));
stats[1063]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545122732288ULL),((void*)545140641792ULL),((void*)545122136064ULL),((void*)548073844736ULL));
stats[1064]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long))545139576832ULL)(((void*)545122154496ULL),((void*)545126140160ULL),((void*)545122732288ULL),value1);
stats[1065]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139572736ULL)(((void*)545128958208ULL),((void*)545128171776ULL),((void*)545126140160ULL),((void*)545122732288ULL),((void*)545122154496ULL),((void*)545122214144ULL),value1);
stats[1066]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545128171776ULL),((void*)545128958208ULL),value1);
stats[1067]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545128171776ULL),((void*)545122154496ULL));
stats[1068]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001067;}
stats[1069]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001068;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693057536ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001068;stats[0]++;stats[1]+=3;}
stats[1070]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,131072UL))return 2001069;
stats[1071]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545128171776ULL),((void*)545154220544ULL),((void*)545122154496ULL),((void*)548073832448ULL));
stats[1072]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545128302848ULL),((void*)545128171776ULL),value1);
stats[1073]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545128171776ULL),((void*)545128302848ULL),((void*)545122221568ULL),((void*)545122141952ULL));
stats[1074]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122221568ULL),((void*)545128171776ULL),value1);
stats[1075]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545154023424ULL),((void*)545122221568ULL),((void*)545122154496ULL));
stats[1076]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001075;}
stats[1077]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001076;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693059584ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001076;stats[0]++;stats[1]+=3;}
stats[1078]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154089472ULL,786432UL))return 2001077;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139921408ULL),((void*)545154089472ULL),786432UL);
stats[1079]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545128171776ULL),((void*)545139921408ULL),((void*)545122154496ULL),((void*)548073824256ULL));
stats[1080]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122154496ULL),((void*)545128171776ULL),value1);
stats[1081]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545126140160ULL),((void*)545128958208ULL),((void*)545128171776ULL),((void*)545122154496ULL),((void*)545122218496ULL),((void*)545122218240ULL),value1);
stats[1082]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545122732288ULL),((void*)545126140160ULL),value1);
stats[1083]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545126140160ULL),((void*)545122732288ULL),value1);
stats[1084]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122154496ULL),value1);
stats[1085]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545122154752ULL),value0,value1);
stats[1086]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122204928ULL),((void*)545124174080ULL),value1);
stats[1087]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545123518720ULL),((void*)545126140160ULL),((void*)545122188288ULL),((void*)545122154496ULL));
stats[1088]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545123518720ULL),((void*)545122188288ULL));
stats[1089]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001088;}
stats[1090]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001089;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693061632ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001089;stats[0]++;stats[1]+=3;}
stats[1091]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,1310720UL))return 2001090;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140052480ULL),((void*)545154220544ULL),1310720UL);
stats[1092]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233993728ULL)(((void*)545128171776ULL),((void*)545140052480ULL),((void*)545122188288ULL),((void*)548213100544ULL));
stats[1093]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139675136ULL)(((void*)545122136064ULL),((void*)545128171776ULL),value1);
stats[1094]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139671040ULL)(((void*)545122140160ULL),((void*)545128171776ULL),value1);
stats[1095]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139666944ULL)(((void*)545122140672ULL),((void*)545128171776ULL),value1);
stats[1096]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139662848ULL)(((void*)545129482496ULL),((void*)545128171776ULL),((void*)545122136064ULL),((void*)545122200576ULL),value1);
stats[1097]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139658752ULL)(((void*)545123518720ULL),((void*)545128171776ULL),((void*)545122140160ULL),((void*)545122201088ULL),value1);
stats[1098]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545130531072ULL),((void*)545129482496ULL),((void*)545930379264ULL),value1,value0);
stats[1099]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long,long long))545139650560ULL)(((void*)545965506560ULL),((void*)545123518720ULL),((void*)545930379264ULL),((void*)545128171776ULL),((void*)545122140672ULL),value0,value1);
stats[1100]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545128171776ULL),((void*)545130531072ULL),((void*)545965506560ULL),((void*)545122154752ULL),((void*)545122154496ULL));
stats[1101]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545129220352ULL),((void*)545128171776ULL),value1);
stats[1102]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545154023424ULL),((void*)545129220352ULL),((void*)545122200576ULL));
stats[1103]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001102;}
stats[1104]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001103;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693063680ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001103;stats[0]++;stats[1]+=3;}
stats[1105]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154286080ULL,786432UL))return 2001104;
stats[1106]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545123518720ULL),((void*)545154286080ULL),((void*)545122200576ULL),((void*)548073799680ULL));
stats[1107]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122200576ULL),((void*)545123518720ULL),value1);
stats[1108]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545126140160ULL),((void*)545122732288ULL),((void*)545123518720ULL),((void*)545122200576ULL),((void*)545122194432ULL),value1);
stats[1109]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545122732288ULL),((void*)545126140160ULL),value1);
stats[1110]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545123518720ULL),((void*)545122732288ULL),((void*)545122191360ULL),((void*)545122154496ULL));
stats[1111]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545154023424ULL),((void*)545123518720ULL),((void*)545122154496ULL));
stats[1112]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001111;}
stats[1113]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001112;}
{struct Submit submit={5,6000,0,6,0,0,18446743532693065728ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001112;stats[0]++;stats[1]+=6;}
stats[1114]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,6291456UL))return 2001113;
stats[1115]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545160512000ULL),((void*)545154220544ULL),((void*)545122154496ULL),((void*)548113334272ULL),((void*)545122142208ULL),((void*)545122200576ULL));
stats[1116]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001115;}
stats[1117]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545122154496ULL),((void*)545122200576ULL));
stats[1118]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545122136064ULL),((void*)545122200576ULL));
stats[1119]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545160512000ULL)[r];unsigned b=((const unsigned*)545160512000ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001118;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693067776ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001118;stats[0]++;stats[1]+=3;}
stats[1120]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545160774400ULL)[r];unsigned b=((const unsigned*)545160774400ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001119;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693069824ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001119;stats[0]++;stats[1]+=3;}
stats[1121]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545161036800ULL)[r];unsigned b=((const unsigned*)545161036800ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001120;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693071872ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001120;stats[0]++;stats[1]+=3;}
stats[1122]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154023424ULL,393216UL))return 2001121;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154023424ULL),393216UL);
stats[1123]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154416640ULL,393216UL))return 2001122;
stats[1124]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154809856ULL,786432UL))return 2001123;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140641792ULL),((void*)545154809856ULL),786432UL);
stats[1125]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545122732288ULL),((void*)545139855360ULL),((void*)545154416640ULL),((void*)545122200576ULL),((void*)545122154496ULL),((void*)548073816064ULL));
stats[1126]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545123518720ULL),((void*)545140641792ULL),((void*)545122136064ULL),((void*)548073807872ULL));
stats[1127]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long))545139576832ULL)(((void*)545122154496ULL),((void*)545122732288ULL),((void*)545123518720ULL),value1);
stats[1128]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139572736ULL)(((void*)545128171776ULL),((void*)545126140160ULL),((void*)545122732288ULL),((void*)545123518720ULL),((void*)545122154496ULL),((void*)545122197504ULL),value1);
stats[1129]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545126140160ULL),((void*)545128171776ULL),value1);
stats[1130]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545126140160ULL),((void*)545122154496ULL));
stats[1131]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001130;}
stats[1132]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001131;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693073920ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001131;stats[0]++;stats[1]+=3;}
stats[1133]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,131072UL))return 2001132;
stats[1134]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545126140160ULL),((void*)545154220544ULL),((void*)545122154496ULL),((void*)548073795584ULL));
stats[1135]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545126271232ULL),((void*)545126140160ULL),value1);
stats[1136]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545126140160ULL),((void*)545126271232ULL),((void*)545122204928ULL),((void*)545122142464ULL));
stats[1137]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122204928ULL),((void*)545126140160ULL),value1);
stats[1138]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545154023424ULL),((void*)545122204928ULL),((void*)545122154496ULL));
stats[1139]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001138;}
stats[1140]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001139;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693075968ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001139;stats[0]++;stats[1]+=3;}
stats[1141]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154089472ULL,786432UL))return 2001140;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139921408ULL),((void*)545154089472ULL),786432UL);
stats[1142]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545126140160ULL),((void*)545139921408ULL),((void*)545122154496ULL),((void*)548073787392ULL));
stats[1143]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122154496ULL),((void*)545126140160ULL),value1);
stats[1144]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545122732288ULL),((void*)545128171776ULL),((void*)545126140160ULL),((void*)545122154496ULL),((void*)545122201856ULL),((void*)545122201600ULL),value1);
stats[1145]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545123518720ULL),((void*)545122732288ULL),value1);
stats[1146]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545122732288ULL),((void*)545123518720ULL),value1);
stats[1147]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122154496ULL),value1);
stats[1148]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545122154752ULL),value0,value1);
stats[1149]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122188288ULL),((void*)545124305152ULL),value1);
stats[1150]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545126140160ULL),((void*)545122732288ULL),((void*)545122171648ULL),((void*)545122154496ULL));
stats[1151]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545126140160ULL),((void*)545122171648ULL));
stats[1152]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001151;}
stats[1153]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001152;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693078016ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001152;stats[0]++;stats[1]+=3;}
stats[1154]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,1310720UL))return 2001153;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140052480ULL),((void*)545154220544ULL),1310720UL);
stats[1155]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233993728ULL)(((void*)545128171776ULL),((void*)545140052480ULL),((void*)545122171648ULL),((void*)548212772864ULL));
stats[1156]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139675136ULL)(((void*)545122136064ULL),((void*)545128171776ULL),value1);
stats[1157]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139671040ULL)(((void*)545122140160ULL),((void*)545128171776ULL),value1);
stats[1158]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139666944ULL)(((void*)545122140672ULL),((void*)545128171776ULL),value1);
stats[1159]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139662848ULL)(((void*)545129482496ULL),((void*)545128171776ULL),((void*)545122136064ULL),((void*)545122183936ULL),value1);
stats[1160]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139658752ULL)(((void*)545124305152ULL),((void*)545128171776ULL),((void*)545122140160ULL),((void*)545122184448ULL),value1);
stats[1161]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545130531072ULL),((void*)545129482496ULL),((void*)545930379264ULL),value1,value0);
stats[1162]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long,long long))545139650560ULL)(((void*)545964982272ULL),((void*)545124305152ULL),((void*)545930379264ULL),((void*)545128171776ULL),((void*)545122140672ULL),value0,value1);
stats[1163]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545128171776ULL),((void*)545130531072ULL),((void*)545964982272ULL),((void*)545122154752ULL),((void*)545122154496ULL));
stats[1164]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545129220352ULL),((void*)545128171776ULL),value1);
stats[1165]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545154023424ULL),((void*)545129220352ULL),((void*)545122183936ULL));
stats[1166]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001165;}
stats[1167]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001166;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693080064ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001166;stats[0]++;stats[1]+=3;}
stats[1168]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154286080ULL,786432UL))return 2001167;
stats[1169]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545122732288ULL),((void*)545154286080ULL),((void*)545122183936ULL),((void*)548073762816ULL));
stats[1170]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122183936ULL),((void*)545122732288ULL),value1);
stats[1171]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545126140160ULL),((void*)545123518720ULL),((void*)545122732288ULL),((void*)545122183936ULL),((void*)545122177792ULL),value1);
stats[1172]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545122732288ULL),((void*)545126140160ULL),value1);
stats[1173]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545123518720ULL),((void*)545122732288ULL),((void*)545122174720ULL),((void*)545122154496ULL));
stats[1174]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545154023424ULL),((void*)545123518720ULL),((void*)545122154496ULL));
stats[1175]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001174;}
stats[1176]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001175;}
{struct Submit submit={5,6000,0,6,0,0,18446743532693082112ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001175;stats[0]++;stats[1]+=6;}
stats[1177]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,6291456UL))return 2001176;
stats[1178]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545160512000ULL),((void*)545154220544ULL),((void*)545122154496ULL),((void*)548113285120ULL),((void*)545122142720ULL),((void*)545122183936ULL));
stats[1179]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001178;}
stats[1180]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545122154496ULL),((void*)545122183936ULL));
stats[1181]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545122136064ULL),((void*)545122183936ULL));
stats[1182]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545160512000ULL)[r];unsigned b=((const unsigned*)545160512000ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001181;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693084160ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001181;stats[0]++;stats[1]+=3;}
stats[1183]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545160774400ULL)[r];unsigned b=((const unsigned*)545160774400ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001182;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693086208ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001182;stats[0]++;stats[1]+=3;}
stats[1184]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545161036800ULL)[r];unsigned b=((const unsigned*)545161036800ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001183;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693088256ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001183;stats[0]++;stats[1]+=3;}
stats[1185]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154023424ULL,393216UL))return 2001184;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154023424ULL),393216UL);
stats[1186]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154416640ULL,393216UL))return 2001185;
stats[1187]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154809856ULL,786432UL))return 2001186;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140641792ULL),((void*)545154809856ULL),786432UL);
stats[1188]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545122732288ULL),((void*)545139855360ULL),((void*)545154416640ULL),((void*)545122183936ULL),((void*)545122154496ULL),((void*)548073779200ULL));
stats[1189]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545123518720ULL),((void*)545140641792ULL),((void*)545122136064ULL),((void*)548073771008ULL));
stats[1190]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long))545139576832ULL)(((void*)545122154496ULL),((void*)545122732288ULL),((void*)545123518720ULL),value1);
stats[1191]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139572736ULL)(((void*)545128171776ULL),((void*)545126140160ULL),((void*)545122732288ULL),((void*)545123518720ULL),((void*)545122154496ULL),((void*)545122180864ULL),value1);
stats[1192]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545126140160ULL),((void*)545128171776ULL),value1);
stats[1193]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545126140160ULL),((void*)545122154496ULL));
stats[1194]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001193;}
stats[1195]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001194;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693090304ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001194;stats[0]++;stats[1]+=3;}
stats[1196]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,131072UL))return 2001195;
stats[1197]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545126140160ULL),((void*)545154220544ULL),((void*)545122154496ULL),((void*)548073758720ULL));
stats[1198]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545126271232ULL),((void*)545126140160ULL),value1);
stats[1199]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545126140160ULL),((void*)545126271232ULL),((void*)545122188288ULL),((void*)545122142976ULL));
stats[1200]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122188288ULL),((void*)545126140160ULL),value1);
stats[1201]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545154023424ULL),((void*)545122188288ULL),((void*)545122154496ULL));
stats[1202]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001201;}
stats[1203]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001202;}
{struct Submit submit={5,6000,0,3,0,0,18446743532693092352ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001202;stats[0]++;stats[1]+=3;}
stats[1204]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154089472ULL,786432UL))return 2001203;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139921408ULL),((void*)545154089472ULL),786432UL);
stats[1205]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545126140160ULL),((void*)545139921408ULL),((void*)545122154496ULL),((void*)548073750528ULL));
stats[1206]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122154496ULL),((void*)545126140160ULL),value1);
stats[1207]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545122732288ULL),((void*)545128171776ULL),((void*)545126140160ULL),((void*)545122154496ULL),((void*)545122185216ULL),((void*)545122184960ULL),value1);
stats[1208]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545126140160ULL),((void*)545122732288ULL),value1);
stats[1209]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545122732288ULL),((void*)545126140160ULL),value1);
stats[1210]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122154496ULL),value1);
stats[1211]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545122154752ULL),value0,value1);
stats[1212]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122171648ULL),((void*)545124436224ULL),value1);
stats[1213]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545123518720ULL),((void*)545122732288ULL),((void*)545122155008ULL),((void*)545122154496ULL));
stats[1214]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545123518720ULL),((void*)545122155008ULL));
stats[1215]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001214;}
stats[1216]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001215;}
{struct Submit submit={5,6000,0,3,0,0,18446743526273384448ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001215;stats[0]++;stats[1]+=3;}
stats[1217]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,1310720UL))return 2001216;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140052480ULL),((void*)545154220544ULL),1310720UL);
stats[1218]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233993728ULL)(((void*)545122732288ULL),((void*)545140052480ULL),((void*)545122155008ULL),((void*)548212760576ULL));
stats[1219]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139675136ULL)(((void*)545122136064ULL),((void*)545122732288ULL),value1);
stats[1220]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139671040ULL)(((void*)545122155008ULL),((void*)545122732288ULL),value1);
stats[1221]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139666944ULL)(((void*)545122155520ULL),((void*)545122732288ULL),value1);
stats[1222]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139662848ULL)(((void*)545128171776ULL),((void*)545122732288ULL),((void*)545122136064ULL),((void*)545122167296ULL),value1);
stats[1223]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139658752ULL)(((void*)545124043008ULL),((void*)545122732288ULL),((void*)545122155008ULL),((void*)545122167808ULL),value1);
stats[1224]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545129220352ULL),((void*)545128171776ULL),((void*)545930379264ULL),value1,value0);
stats[1225]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long,long long))545139650560ULL)(((void*)545963409408ULL),((void*)545124043008ULL),((void*)545930379264ULL),((void*)545122732288ULL),((void*)545122155520ULL),value0,value1);
stats[1226]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545128171776ULL),((void*)545129220352ULL),((void*)545963409408ULL),((void*)545122154752ULL),((void*)545122154496ULL));
stats[1227]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545122732288ULL),((void*)545128171776ULL),value1);
stats[1228]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545154023424ULL),((void*)545122732288ULL),((void*)545122167296ULL));
stats[1229]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001228;}
stats[1230]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001229;}
{struct Submit submit={5,6000,0,3,0,0,18446743526273386496ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001229;stats[0]++;stats[1]+=3;}
stats[1231]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154286080ULL,786432UL))return 2001230;
stats[1232]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545122732288ULL),((void*)545154286080ULL),((void*)545122167296ULL),((void*)548073725952ULL));
stats[1233]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122167296ULL),((void*)545122732288ULL),value1);
stats[1234]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545123518720ULL),((void*)545126140160ULL),((void*)545122732288ULL),((void*)545122167296ULL),((void*)545122161152ULL),value1);
stats[1235]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545122732288ULL),((void*)545123518720ULL),value1);
stats[1236]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545126140160ULL),((void*)545122732288ULL),((void*)545122158080ULL),((void*)545122154496ULL));
stats[1237]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545154023424ULL),((void*)545126140160ULL),((void*)545122167296ULL));
stats[1238]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001237;}
stats[1239]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001238;}
{struct Submit submit={5,6000,0,6,0,0,18446743526273388544ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001238;stats[0]++;stats[1]+=6;}
stats[1240]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,6291456UL))return 2001239;
stats[1241]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545160512000ULL),((void*)545154220544ULL),((void*)545122167296ULL),((void*)548113235968ULL),((void*)545122143232ULL),((void*)545122136064ULL));
stats[1242]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001241;}
stats[1243]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545122167296ULL),((void*)545122136064ULL));
stats[1244]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545122167552ULL),((void*)545122136064ULL));
stats[1245]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545160512000ULL)[r];unsigned b=((const unsigned*)545160512000ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001244;}
{struct Submit submit={5,6000,0,3,0,0,18446743526273390592ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001244;stats[0]++;stats[1]+=3;}
stats[1246]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545160774400ULL)[r];unsigned b=((const unsigned*)545160774400ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001245;}
{struct Submit submit={5,6000,0,3,0,0,18446743526273392640ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001245;stats[0]++;stats[1]+=3;}
stats[1247]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545161036800ULL)[r];unsigned b=((const unsigned*)545161036800ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001246;}
{struct Submit submit={5,6000,0,3,0,0,18446743526273394688ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001246;stats[0]++;stats[1]+=3;}
stats[1248]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154023424ULL,393216UL))return 2001247;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154023424ULL),393216UL);
stats[1249]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154416640ULL,393216UL))return 2001248;
stats[1250]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154809856ULL,786432UL))return 2001249;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140641792ULL),((void*)545154809856ULL),786432UL);
stats[1251]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545122732288ULL),((void*)545139855360ULL),((void*)545154416640ULL),((void*)545122136064ULL),((void*)545122167296ULL),((void*)548073742336ULL));
stats[1252]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545126140160ULL),((void*)545140641792ULL),((void*)545122167552ULL),((void*)548073734144ULL));
stats[1253]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long))545139576832ULL)(((void*)545122167296ULL),((void*)545122732288ULL),((void*)545126140160ULL),value1);
stats[1254]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139572736ULL)(((void*)545128171776ULL),((void*)545123518720ULL),((void*)545122732288ULL),((void*)545126140160ULL),((void*)545122167296ULL),((void*)545122164224ULL),value1);
stats[1255]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545126140160ULL),((void*)545128171776ULL),value1);
stats[1256]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545126140160ULL),((void*)545122136064ULL));
stats[1257]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001256;}
stats[1258]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001257;}
{struct Submit submit={5,6000,0,3,0,0,18446743526273396736ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001257;stats[0]++;stats[1]+=3;}
stats[1259]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,131072UL))return 2001258;
stats[1260]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545126140160ULL),((void*)545154220544ULL),((void*)545122136064ULL),((void*)548073721856ULL));
stats[1261]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545126271232ULL),((void*)545126140160ULL),value1);
stats[1262]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545126140160ULL),((void*)545126271232ULL),((void*)545122171648ULL),((void*)545122143488ULL));
stats[1263]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122171648ULL),((void*)545126140160ULL),value1);
stats[1264]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545154023424ULL),((void*)545122171648ULL),((void*)545122136064ULL));
stats[1265]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001264;}
stats[1266]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001265;}
{struct Submit submit={5,6000,0,3,0,0,18446743526273398784ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001265;stats[0]++;stats[1]+=3;}
stats[1267]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154089472ULL,786432UL))return 2001266;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139921408ULL),((void*)545154089472ULL),786432UL);
stats[1268]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545126140160ULL),((void*)545139921408ULL),((void*)545122136064ULL),((void*)548073713664ULL));
stats[1269]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122136064ULL),((void*)545126140160ULL),value1);
stats[1270]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545122732288ULL),((void*)545128171776ULL),((void*)545126140160ULL),((void*)545122136064ULL),((void*)545122168576ULL),((void*)545122168320ULL),value1);
stats[1271]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545126140160ULL),((void*)545122732288ULL),value1);
stats[1272]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545122732288ULL),((void*)545126140160ULL),value1);
stats[1273]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122136064ULL),value1);
stats[1274]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545122136320ULL),value0,value1);
stats[1275]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545124567296ULL),value1);
stats[1276]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545123518720ULL),((void*)545122732288ULL),((void*)545122390016ULL),((void*)545122136064ULL));
stats[1277]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545123518720ULL),((void*)545122136576ULL));
stats[1278]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001277;}
stats[1279]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001278;}
{struct Submit submit={5,6000,0,3,0,0,18446743526273400832ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001278;stats[0]++;stats[1]+=3;}
stats[1280]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,2621440UL))return 2001279;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140052480ULL),((void*)545154220544ULL),2621440UL);
stats[1281]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233596416ULL)(((void*)545128171776ULL),((void*)545140052480ULL),((void*)545122136576ULL),((void*)548208357376ULL));
stats[1282]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139326976ULL)(((void*)545122136576ULL),((void*)545128171776ULL),value1);
stats[1283]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139322880ULL)(((void*)545122140672ULL),((void*)545128171776ULL),value1);
stats[1284]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139318784ULL)(((void*)545122141184ULL),((void*)545128171776ULL),value1);
stats[1285]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139314688ULL)(((void*)545130793216ULL),((void*)545128171776ULL),((void*)545122136576ULL),((void*)545122402304ULL),value1);
stats[1286]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139310592ULL)(((void*)545122732288ULL),((void*)545128171776ULL),((void*)545122140672ULL),((void*)545122403328ULL),value1);
stats[1287]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139306496ULL)(((void*)545132890368ULL),((void*)545130793216ULL),((void*)545546043392ULL),value1,value0);
stats[1288]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long,long long))545139302400ULL)(((void*)545962360832ULL),((void*)545122732288ULL),((void*)545546043392ULL),((void*)545128171776ULL),((void*)545122141184ULL),value0,value1);
stats[1289]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139290112ULL)(((void*)545128171776ULL),((void*)545132890368ULL),((void*)545962360832ULL),((void*)545122136320ULL),((void*)545122136064ULL));
stats[1290]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139286016ULL)(((void*)545122732288ULL),((void*)545128171776ULL),value1);
stats[1291]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139281920ULL)(((void*)545130268928ULL),((void*)545128171776ULL),value1);
stats[1292]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545154023424ULL),((void*)545122732288ULL),((void*)545122402304ULL));
stats[1293]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545154285824ULL),((void*)545130268928ULL),((void*)545122402560ULL));
stats[1294]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001293;}
stats[1295]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,262400ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001294;}
stats[1296]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001295;}
{struct Submit submit={5,6000,0,3,0,0,18446743526273402880ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001295;stats[0]++;stats[1]+=3;}
stats[1297]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545154285824ULL)[r];unsigned b=((const unsigned*)545154285824ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001296;}
{struct Submit submit={5,6000,0,3,0,0,18446743526273404928ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001296;stats[0]++;stats[1]+=3;}
stats[1298]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154548224ULL,393216UL))return 2001297;
stats[1299]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154941440ULL,393216UL))return 2001298;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154941440ULL),393216UL);
stats[1300]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545122732288ULL),((void*)545154548224ULL),((void*)545139855360ULL),((void*)545122402304ULL),((void*)545122402560ULL),((void*)548073689088ULL));
stats[1301]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122402304ULL),((void*)545122732288ULL),value1);
stats[1302]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545123518720ULL),((void*)545126140160ULL),((void*)545122732288ULL),((void*)545122402304ULL),((void*)545122396160ULL),value1);
stats[1303]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545122732288ULL),((void*)545123518720ULL),value1);
stats[1304]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545126140160ULL),((void*)545122732288ULL),((void*)545122393088ULL),((void*)545122136064ULL));
stats[1305]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545154023424ULL),((void*)545126140160ULL),((void*)545122402304ULL));
stats[1306]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001305;}
stats[1307]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001306;}
{struct Submit submit={5,6000,0,6,0,0,18446743526273406976ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001306;stats[0]++;stats[1]+=6;}
stats[1308]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,6291456UL))return 2001307;
stats[1309]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545160512000ULL),((void*)545154220544ULL),((void*)545122402304ULL),((void*)548113186816ULL),((void*)545122143744ULL),((void*)545122402816ULL));
stats[1310]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001309;}
stats[1311]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545122403840ULL),((void*)545122402816ULL));
stats[1312]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545122402304ULL),((void*)545122402816ULL));
stats[1313]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545160512000ULL)[r];unsigned b=((const unsigned*)545160512000ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001312;}
{struct Submit submit={5,6000,0,3,0,0,18446743526273409024ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001312;stats[0]++;stats[1]+=3;}
stats[1314]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545160774400ULL)[r];unsigned b=((const unsigned*)545160774400ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001313;}
{struct Submit submit={5,6000,0,3,0,0,18446743526273411072ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001313;stats[0]++;stats[1]+=3;}
stats[1315]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545161036800ULL)[r];unsigned b=((const unsigned*)545161036800ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001314;}
{struct Submit submit={5,6000,0,3,0,0,18446743526273413120ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001314;stats[0]++;stats[1]+=3;}
stats[1316]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154023424ULL,393216UL))return 2001315;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154023424ULL),393216UL);
stats[1317]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154416640ULL,393216UL))return 2001316;
stats[1318]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154809856ULL,786432UL))return 2001317;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140641792ULL),((void*)545154809856ULL),786432UL);
stats[1319]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545122732288ULL),((void*)545139855360ULL),((void*)545154416640ULL),((void*)545122402816ULL),((void*)545122403840ULL),((void*)548073705472ULL));
stats[1320]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545126140160ULL),((void*)545140641792ULL),((void*)545122402304ULL),((void*)548073697280ULL));
stats[1321]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long))545139576832ULL)(((void*)545122402304ULL),((void*)545122732288ULL),((void*)545126140160ULL),value1);
stats[1322]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139572736ULL)(((void*)545128171776ULL),((void*)545123518720ULL),((void*)545122732288ULL),((void*)545126140160ULL),((void*)545122402304ULL),((void*)545122399232ULL),value1);
stats[1323]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545126140160ULL),((void*)545128171776ULL),value1);
stats[1324]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545126140160ULL),((void*)545122136064ULL));
stats[1325]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001324;}
stats[1326]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001325;}
{struct Submit submit={5,6000,0,3,0,0,18446743526273415168ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001325;stats[0]++;stats[1]+=3;}
stats[1327]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,131072UL))return 2001326;
stats[1328]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545126140160ULL),((void*)545154220544ULL),((void*)545122136064ULL),((void*)548073684992ULL));
stats[1329]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545126271232ULL),((void*)545126140160ULL),value1);
stats[1330]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545126140160ULL),((void*)545126271232ULL),((void*)545122154496ULL),((void*)545122144000ULL));
stats[1331]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545126140160ULL),value1);
stats[1332]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545154023424ULL),((void*)545122154496ULL),((void*)545122136064ULL));
stats[1333]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001332;}
stats[1334]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001333;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675691008ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001333;stats[0]++;stats[1]+=3;}
stats[1335]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154089472ULL,786432UL))return 2001334;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139921408ULL),((void*)545154089472ULL),786432UL);
stats[1336]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545126140160ULL),((void*)545139921408ULL),((void*)545122136064ULL),((void*)548073676800ULL));
stats[1337]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122136064ULL),((void*)545126140160ULL),value1);
stats[1338]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545122732288ULL),((void*)545128171776ULL),((void*)545126140160ULL),((void*)545122136064ULL),((void*)545122404608ULL),((void*)545122404352ULL),value1);
stats[1339]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545126140160ULL),((void*)545122732288ULL),value1);
stats[1340]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545122732288ULL),((void*)545126140160ULL),value1);
stats[1341]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122136064ULL),value1);
stats[1342]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545122136320ULL),value0,value1);
stats[1343]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545124698368ULL),value1);
stats[1344]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545123518720ULL),((void*)545122732288ULL),((void*)545122716160ULL),((void*)545122136064ULL));
stats[1345]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545123518720ULL),((void*)545122716160ULL));
stats[1346]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001345;}
stats[1347]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001346;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675693056ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001346;stats[0]++;stats[1]+=3;}
stats[1348]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,1048576UL))return 2001347;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140052480ULL),((void*)545154220544ULL),1048576UL);
stats[1349]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545122732288ULL),((void*)545140052480ULL),((void*)545122716160ULL),((void*)548073631744ULL));
stats[1350]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545138487296ULL)(((void*)545122136576ULL),((void*)545122732288ULL),value1);
stats[1351]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138483200ULL)(((void*)545123780864ULL),((void*)545122732288ULL),((void*)545122136576ULL),((void*)545122728448ULL),value1);
stats[1352]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545122732288ULL),((void*)545123780864ULL),((void*)545930379264ULL),value1,value0);
stats[1353]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545123780864ULL),((void*)545122732288ULL),((void*)545963409408ULL),((void*)545122136320ULL),((void*)545122136064ULL));
stats[1354]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545122732288ULL),((void*)545123780864ULL),value1);
stats[1355]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545154023424ULL),((void*)545122732288ULL),((void*)545122728448ULL));
stats[1356]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001355;}
stats[1357]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001356;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675695104ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001356;stats[0]++;stats[1]+=3;}
stats[1358]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154286080ULL,786432UL))return 2001357;
stats[1359]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545122732288ULL),((void*)545154286080ULL),((void*)545122728448ULL),((void*)548073607168ULL));
stats[1360]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122728448ULL),((void*)545122732288ULL),value1);
stats[1361]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545123518720ULL),((void*)545126140160ULL),((void*)545122732288ULL),((void*)545122728448ULL),((void*)545122722304ULL),value1);
stats[1362]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545122732288ULL),((void*)545123518720ULL),value1);
stats[1363]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545126140160ULL),((void*)545122732288ULL),((void*)545122719232ULL),((void*)545122136064ULL));
stats[1364]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545154023424ULL),((void*)545126140160ULL),((void*)545122728448ULL));
stats[1365]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001364;}
stats[1366]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001365;}
{struct Submit submit={5,6000,0,6,0,0,18446743527675697152ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001365;stats[0]++;stats[1]+=6;}
stats[1367]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001366;}
{struct Submit submit={5,6000,0,6,0,0,18446743527675699200ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001366;stats[0]++;stats[1]+=6;}
stats[1368]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,6291456UL))return 2001367;
stats[1369]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545160512000ULL,6291456UL))return 2001368;
stats[1370]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545166803456ULL),((void*)545154220544ULL),((void*)545160512000ULL),((void*)545122728448ULL),((void*)548113088512ULL),((void*)545122144256ULL),((void*)545122136064ULL));
stats[1371]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001370;}
stats[1372]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545122728448ULL),((void*)545122136064ULL));
stats[1373]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545122728704ULL),((void*)545122136064ULL));
stats[1374]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545122137600ULL),((void*)545122136064ULL));
stats[1375]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545122137856ULL),((void*)545122136064ULL));
stats[1376]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545122138112ULL),((void*)545122136064ULL));
stats[1377]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545166803456ULL)[r];unsigned b=((const unsigned*)545166803456ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001376;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675701248ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001376;stats[0]++;stats[1]+=3;}
stats[1378]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167065856ULL)[r];unsigned b=((const unsigned*)545167065856ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001377;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675703296ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001377;stats[0]++;stats[1]+=3;}
stats[1379]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167328256ULL)[r];unsigned b=((const unsigned*)545167328256ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001378;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675705344ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001378;stats[0]++;stats[1]+=3;}
stats[1380]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167590656ULL)[r];unsigned b=((const unsigned*)545167590656ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001379;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675707392ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001379;stats[0]++;stats[1]+=3;}
stats[1381]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167853056ULL)[r];unsigned b=((const unsigned*)545167853056ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001380;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675709440ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001380;stats[0]++;stats[1]+=3;}
stats[1382]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545168115456ULL)[r];unsigned b=((const unsigned*)545168115456ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001381;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675711488ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001381;stats[0]++;stats[1]+=3;}
stats[1383]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154023424ULL,393216UL))return 2001382;
stats[1384]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154416640ULL,393216UL))return 2001383;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140248576ULL),((void*)545154416640ULL),393216UL);
stats[1385]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154809856ULL,393216UL))return 2001384;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140641792ULL),((void*)545154809856ULL),393216UL);
stats[1386]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155203072ULL,393216UL))return 2001385;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141035008ULL),((void*)545155203072ULL),393216UL);
stats[1387]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155596288ULL,393216UL))return 2001386;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141428224ULL),((void*)545155596288ULL),393216UL);
stats[1388]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155989504ULL,393216UL))return 2001387;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141821440ULL),((void*)545155989504ULL),393216UL);
stats[1389]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545122732288ULL),((void*)545154023424ULL),((void*)545140248576ULL),((void*)545122136064ULL),((void*)545122728448ULL),((void*)548073664512ULL));
stats[1390]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545126140160ULL),((void*)545140641792ULL),((void*)545141035008ULL),((void*)545122728704ULL),((void*)545122137600ULL),((void*)548073652224ULL));
stats[1391]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545128171776ULL),((void*)545141428224ULL),((void*)545141821440ULL),((void*)545122137856ULL),((void*)545122138112ULL),((void*)548073639936ULL));
stats[1392]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138397184ULL)(((void*)545128958208ULL),((void*)545122732288ULL),((void*)545126140160ULL),((void*)545128171776ULL),value1);
stats[1393]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122728448ULL),((void*)545128958208ULL),value1);
stats[1394]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545122732288ULL),((void*)545123518720ULL),((void*)545128958208ULL),((void*)545122728448ULL),((void*)545122725376ULL),value1);
stats[1395]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545126140160ULL),((void*)545122732288ULL),value1);
stats[1396]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545126140160ULL),((void*)545122136064ULL));
stats[1397]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001396;}
stats[1398]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001397;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675713536ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001397;stats[0]++;stats[1]+=3;}
stats[1399]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,131072UL))return 2001398;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154220544ULL),131072UL);
stats[1400]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545126140160ULL),((void*)545139855360ULL),((void*)545122136064ULL),((void*)548073619456ULL));
stats[1401]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545126271232ULL),((void*)545126140160ULL),value1);
stats[1402]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545126140160ULL),((void*)545126271232ULL),((void*)545122154496ULL),((void*)545122144512ULL));
stats[1403]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545126140160ULL),value1);
stats[1404]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545154023424ULL),((void*)545122154496ULL),((void*)545122136064ULL));
stats[1405]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001404;}
stats[1406]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001405;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675715584ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001405;stats[0]++;stats[1]+=3;}
stats[1407]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154089472ULL,786432UL))return 2001406;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139921408ULL),((void*)545154089472ULL),786432UL);
stats[1408]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545126140160ULL),((void*)545139921408ULL),((void*)545122136064ULL),((void*)548073598976ULL));
stats[1409]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122136064ULL),((void*)545126140160ULL),value1);
stats[1410]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545123518720ULL),((void*)545122732288ULL),((void*)545126140160ULL),((void*)545122136064ULL),((void*)545122729216ULL),((void*)545122728960ULL),value1);
stats[1411]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545122716160ULL),((void*)545123518720ULL),value1);
stats[1412]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545126140160ULL),((void*)545122716160ULL),value1);
stats[1413]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122136064ULL),value1);
stats[1414]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545122136320ULL),value0,value1);
stats[1415]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545124829440ULL),value1);
stats[1416]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545123502592ULL),((void*)545126140160ULL),((void*)545122700032ULL),((void*)545122136064ULL));
stats[1417]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545123502592ULL),((void*)545122700032ULL));
stats[1418]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001417;}
stats[1419]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001418;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675717632ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001418;stats[0]++;stats[1]+=3;}
stats[1420]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,1048576UL))return 2001419;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140052480ULL),((void*)545154220544ULL),1048576UL);
stats[1421]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545123502592ULL),((void*)545140052480ULL),((void*)545122700032ULL),((void*)548073566208ULL));
stats[1422]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545138487296ULL)(((void*)545122136576ULL),((void*)545123502592ULL),value1);
stats[1423]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138483200ULL)(((void*)545128171776ULL),((void*)545123502592ULL),((void*)545122136576ULL),((void*)545122712320ULL),value1);
stats[1424]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545123502592ULL),((void*)545128171776ULL),((void*)545930379264ULL),value1,value0);
stats[1425]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545128171776ULL),((void*)545123502592ULL),((void*)545963409408ULL),((void*)545122136320ULL),((void*)545122136064ULL));
stats[1426]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545123502592ULL),((void*)545128171776ULL),value1);
stats[1427]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545154023424ULL),((void*)545123502592ULL),((void*)545122712320ULL));
stats[1428]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001427;}
stats[1429]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001428;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675719680ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001428;stats[0]++;stats[1]+=3;}
stats[1430]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154286080ULL,786432UL))return 2001429;
stats[1431]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545126140160ULL),((void*)545154286080ULL),((void*)545122712320ULL),((void*)548073558016ULL));
stats[1432]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122712320ULL),((void*)545126140160ULL),value1);
stats[1433]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545123502592ULL),((void*)545122716160ULL),((void*)545126140160ULL),((void*)545122712320ULL),((void*)545122706176ULL),value1);
stats[1434]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545122716160ULL),((void*)545123502592ULL),value1);
stats[1435]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545126140160ULL),((void*)545122716160ULL),((void*)545122703104ULL),((void*)545122136064ULL));
stats[1436]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545154023424ULL),((void*)545126140160ULL),((void*)545122712320ULL));
stats[1437]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001436;}
stats[1438]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001437;}
{struct Submit submit={5,6000,0,6,0,0,18446743527675721728ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001437;stats[0]++;stats[1]+=6;}
stats[1439]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001438;}
{struct Submit submit={5,6000,0,6,0,0,18446743525362827264ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001438;stats[0]++;stats[1]+=6;}
stats[1440]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,6291456UL))return 2001439;
stats[1441]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545160512000ULL,6291456UL))return 2001440;
stats[1442]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545166803456ULL),((void*)545154220544ULL),((void*)545160512000ULL),((void*)545122712320ULL),((void*)548112990208ULL),((void*)545122144768ULL),((void*)545122136064ULL));
stats[1443]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001442;}
stats[1444]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545122712320ULL),((void*)545122136064ULL));
stats[1445]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545122712576ULL),((void*)545122136064ULL));
stats[1446]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545122137600ULL),((void*)545122136064ULL));
stats[1447]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545122137856ULL),((void*)545122136064ULL));
stats[1448]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545122138112ULL),((void*)545122136064ULL));
stats[1449]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545166803456ULL)[r];unsigned b=((const unsigned*)545166803456ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001448;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362829312ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001448;stats[0]++;stats[1]+=3;}
stats[1450]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167065856ULL)[r];unsigned b=((const unsigned*)545167065856ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001449;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362831360ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001449;stats[0]++;stats[1]+=3;}
stats[1451]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167328256ULL)[r];unsigned b=((const unsigned*)545167328256ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001450;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362833408ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001450;stats[0]++;stats[1]+=3;}
stats[1452]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167590656ULL)[r];unsigned b=((const unsigned*)545167590656ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001451;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362835456ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001451;stats[0]++;stats[1]+=3;}
stats[1453]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167853056ULL)[r];unsigned b=((const unsigned*)545167853056ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001452;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362837504ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001452;stats[0]++;stats[1]+=3;}
stats[1454]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545168115456ULL)[r];unsigned b=((const unsigned*)545168115456ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001453;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362839552ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001453;stats[0]++;stats[1]+=3;}
stats[1455]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154023424ULL,393216UL))return 2001454;
stats[1456]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154416640ULL,393216UL))return 2001455;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140248576ULL),((void*)545154416640ULL),393216UL);
stats[1457]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154809856ULL,393216UL))return 2001456;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140641792ULL),((void*)545154809856ULL),393216UL);
stats[1458]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155203072ULL,393216UL))return 2001457;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141035008ULL),((void*)545155203072ULL),393216UL);
stats[1459]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155596288ULL,393216UL))return 2001458;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141428224ULL),((void*)545155596288ULL),393216UL);
stats[1460]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155989504ULL,393216UL))return 2001459;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141821440ULL),((void*)545155989504ULL),393216UL);
stats[1461]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545122716160ULL),((void*)545154023424ULL),((void*)545140248576ULL),((void*)545122136064ULL),((void*)545122712320ULL),((void*)548073590784ULL));
stats[1462]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545126140160ULL),((void*)545140641792ULL),((void*)545141035008ULL),((void*)545122712576ULL),((void*)545122137600ULL),((void*)548073582592ULL));
stats[1463]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545128171776ULL),((void*)545141428224ULL),((void*)545141821440ULL),((void*)545122137856ULL),((void*)545122138112ULL),((void*)548073574400ULL));
stats[1464]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138397184ULL)(((void*)545128958208ULL),((void*)545122716160ULL),((void*)545126140160ULL),((void*)545128171776ULL),value1);
stats[1465]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122712320ULL),((void*)545128958208ULL),value1);
stats[1466]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545122716160ULL),((void*)545123502592ULL),((void*)545128958208ULL),((void*)545122712320ULL),((void*)545122709248ULL),value1);
stats[1467]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545126140160ULL),((void*)545122716160ULL),value1);
stats[1468]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545126140160ULL),((void*)545122136064ULL));
stats[1469]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001468;}
stats[1470]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001469;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362841600ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001469;stats[0]++;stats[1]+=3;}
stats[1471]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,131072UL))return 2001470;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154220544ULL),131072UL);
stats[1472]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545126140160ULL),((void*)545139855360ULL),((void*)545122136064ULL),((void*)548073553920ULL));
stats[1473]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545126271232ULL),((void*)545126140160ULL),value1);
stats[1474]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545126140160ULL),((void*)545126271232ULL),((void*)545122154496ULL),((void*)545122145024ULL));
stats[1475]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545126140160ULL),value1);
stats[1476]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545154023424ULL),((void*)545122154496ULL),((void*)545122136064ULL));
stats[1477]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001476;}
stats[1478]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001477;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362843648ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001477;stats[0]++;stats[1]+=3;}
stats[1479]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154089472ULL,786432UL))return 2001478;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139921408ULL),((void*)545154089472ULL),786432UL);
stats[1480]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545126140160ULL),((void*)545139921408ULL),((void*)545122136064ULL),((void*)548073545728ULL));
stats[1481]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122136064ULL),((void*)545126140160ULL),value1);
stats[1482]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545123502592ULL),((void*)545122716160ULL),((void*)545126140160ULL),((void*)545122136064ULL),((void*)545122713088ULL),((void*)545122712832ULL),value1);
stats[1483]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545122700032ULL),((void*)545123502592ULL),value1);
stats[1484]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545126140160ULL),((void*)545122700032ULL),value1);
stats[1485]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122136064ULL),value1);
stats[1486]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545122136320ULL),value0,value1);
stats[1487]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545124960512ULL),value1);
stats[1488]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545123486464ULL),((void*)545126140160ULL),((void*)545122683904ULL),((void*)545122136064ULL));
stats[1489]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545123486464ULL),((void*)545122683904ULL));
stats[1490]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001489;}
stats[1491]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001490;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362845696ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001490;stats[0]++;stats[1]+=3;}
stats[1492]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,1048576UL))return 2001491;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140052480ULL),((void*)545154220544ULL),1048576UL);
stats[1493]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545123486464ULL),((void*)545140052480ULL),((void*)545122683904ULL),((void*)548073512960ULL));
stats[1494]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545138487296ULL)(((void*)545122136576ULL),((void*)545123486464ULL),value1);
stats[1495]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138483200ULL)(((void*)545128171776ULL),((void*)545123486464ULL),((void*)545122136576ULL),((void*)545122696192ULL),value1);
stats[1496]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545123486464ULL),((void*)545128171776ULL),((void*)545930379264ULL),value1,value0);
stats[1497]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545128171776ULL),((void*)545123486464ULL),((void*)545963409408ULL),((void*)545122136320ULL),((void*)545122136064ULL));
stats[1498]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545123486464ULL),((void*)545128171776ULL),value1);
stats[1499]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545154023424ULL),((void*)545123486464ULL),((void*)545122696192ULL));
stats[1500]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001499;}
stats[1501]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001500;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362847744ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001500;stats[0]++;stats[1]+=3;}
stats[1502]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154286080ULL,786432UL))return 2001501;
stats[1503]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545126140160ULL),((void*)545154286080ULL),((void*)545122696192ULL),((void*)548073504768ULL));
stats[1504]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122696192ULL),((void*)545126140160ULL),value1);
stats[1505]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545123486464ULL),((void*)545122700032ULL),((void*)545126140160ULL),((void*)545122696192ULL),((void*)545122690048ULL),value1);
stats[1506]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545122700032ULL),((void*)545123486464ULL),value1);
stats[1507]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545124272896ULL),((void*)545122700032ULL),((void*)545122686976ULL),((void*)545122136064ULL));
stats[1508]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545154023424ULL),((void*)545124272896ULL),((void*)545122696192ULL));
stats[1509]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001508;}
stats[1510]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001509;}
{struct Submit submit={5,6000,0,6,0,0,18446743525362849792ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001509;stats[0]++;stats[1]+=6;}
stats[1511]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001510;}
{struct Submit submit={5,6000,0,6,0,0,18446743525362851840ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001510;stats[0]++;stats[1]+=6;}
stats[1512]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,6291456UL))return 2001511;
stats[1513]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545160512000ULL,6291456UL))return 2001512;
stats[1514]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545166803456ULL),((void*)545154220544ULL),((void*)545160512000ULL),((void*)545122696192ULL),((void*)548112891904ULL),((void*)545122145280ULL),((void*)545122683904ULL));
stats[1515]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001514;}
stats[1516]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545122696192ULL),((void*)545122683904ULL));
stats[1517]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545122696448ULL),((void*)545122683904ULL));
stats[1518]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545122685440ULL),((void*)545122683904ULL));
stats[1519]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545122685696ULL),((void*)545122683904ULL));
stats[1520]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545122685952ULL),((void*)545122683904ULL));
stats[1521]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545166803456ULL)[r];unsigned b=((const unsigned*)545166803456ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001520;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362853888ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001520;stats[0]++;stats[1]+=3;}
stats[1522]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167065856ULL)[r];unsigned b=((const unsigned*)545167065856ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001521;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362855936ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001521;stats[0]++;stats[1]+=3;}
stats[1523]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167328256ULL)[r];unsigned b=((const unsigned*)545167328256ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001522;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362857984ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001522;stats[0]++;stats[1]+=3;}
stats[1524]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167590656ULL)[r];unsigned b=((const unsigned*)545167590656ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001523;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035863040ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001523;stats[0]++;stats[1]+=3;}
stats[1525]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167853056ULL)[r];unsigned b=((const unsigned*)545167853056ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001524;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035865088ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001524;stats[0]++;stats[1]+=3;}
stats[1526]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545168115456ULL)[r];unsigned b=((const unsigned*)545168115456ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001525;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035867136ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001525;stats[0]++;stats[1]+=3;}
stats[1527]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154023424ULL,393216UL))return 2001526;
stats[1528]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154416640ULL,393216UL))return 2001527;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140248576ULL),((void*)545154416640ULL),393216UL);
stats[1529]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154809856ULL,393216UL))return 2001528;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140641792ULL),((void*)545154809856ULL),393216UL);
stats[1530]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155203072ULL,393216UL))return 2001529;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141035008ULL),((void*)545155203072ULL),393216UL);
stats[1531]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155596288ULL,393216UL))return 2001530;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141428224ULL),((void*)545155596288ULL),393216UL);
stats[1532]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155989504ULL,393216UL))return 2001531;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141821440ULL),((void*)545155989504ULL),393216UL);
stats[1533]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545122700032ULL),((void*)545154023424ULL),((void*)545140248576ULL),((void*)545122683904ULL),((void*)545122696192ULL),((void*)548073537536ULL));
stats[1534]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545124272896ULL),((void*)545140641792ULL),((void*)545141035008ULL),((void*)545122696448ULL),((void*)545122685440ULL),((void*)548073529344ULL));
stats[1535]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545126140160ULL),((void*)545141428224ULL),((void*)545141821440ULL),((void*)545122685696ULL),((void*)545122685952ULL),((void*)548073521152ULL));
stats[1536]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138397184ULL)(((void*)545128171776ULL),((void*)545122700032ULL),((void*)545124272896ULL),((void*)545126140160ULL),value1);
stats[1537]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122696192ULL),((void*)545128171776ULL),value1);
stats[1538]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545122700032ULL),((void*)545123486464ULL),((void*)545128171776ULL),((void*)545122696192ULL),((void*)545122693120ULL),value1);
stats[1539]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545126140160ULL),((void*)545122700032ULL),value1);
stats[1540]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545126140160ULL),((void*)545122136064ULL));
stats[1541]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001540;}
stats[1542]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001541;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035869184ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001541;stats[0]++;stats[1]+=3;}
stats[1543]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,131072UL))return 2001542;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154220544ULL),131072UL);
stats[1544]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545126140160ULL),((void*)545139855360ULL),((void*)545122136064ULL),((void*)548073500672ULL));
stats[1545]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545126271232ULL),((void*)545126140160ULL),value1);
stats[1546]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545126140160ULL),((void*)545126271232ULL),((void*)545122154496ULL),((void*)545122145536ULL));
stats[1547]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545126140160ULL),value1);
stats[1548]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545154023424ULL),((void*)545122154496ULL),((void*)545122136064ULL));
stats[1549]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001548;}
stats[1550]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001549;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035871232ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001549;stats[0]++;stats[1]+=3;}
stats[1551]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154089472ULL,786432UL))return 2001550;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139921408ULL),((void*)545154089472ULL),786432UL);
stats[1552]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545126140160ULL),((void*)545139921408ULL),((void*)545122136064ULL),((void*)548073492480ULL));
stats[1553]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122136064ULL),((void*)545126140160ULL),value1);
stats[1554]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545123486464ULL),((void*)545122700032ULL),((void*)545126140160ULL),((void*)545122136064ULL),((void*)545122696960ULL),((void*)545122696704ULL),value1);
stats[1555]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545122683904ULL),((void*)545123486464ULL),value1);
stats[1556]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545126140160ULL),((void*)545122683904ULL),value1);
stats[1557]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122136064ULL),value1);
stats[1558]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545122136320ULL),value0,value1);
stats[1559]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545125091584ULL),value1);
stats[1560]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545123470336ULL),((void*)545126140160ULL),((void*)545122667776ULL),((void*)545122136064ULL));
stats[1561]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545123470336ULL),((void*)545122667776ULL));
stats[1562]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001561;}
stats[1563]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001562;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035873280ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001562;stats[0]++;stats[1]+=3;}
stats[1564]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,1048576UL))return 2001563;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140052480ULL),((void*)545154220544ULL),1048576UL);
stats[1565]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545123470336ULL),((void*)545140052480ULL),((void*)545122667776ULL),((void*)548073459712ULL));
stats[1566]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545138487296ULL)(((void*)545122136576ULL),((void*)545123470336ULL),value1);
stats[1567]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138483200ULL)(((void*)545128171776ULL),((void*)545123470336ULL),((void*)545122136576ULL),((void*)545122680064ULL),value1);
stats[1568]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545123470336ULL),((void*)545128171776ULL),((void*)545930379264ULL),value1,value0);
stats[1569]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545128171776ULL),((void*)545123470336ULL),((void*)545963409408ULL),((void*)545122136320ULL),((void*)545122136064ULL));
stats[1570]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545123470336ULL),((void*)545128171776ULL),value1);
stats[1571]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545154023424ULL),((void*)545123470336ULL),((void*)545122680064ULL));
stats[1572]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001571;}
stats[1573]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001572;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035875328ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001572;stats[0]++;stats[1]+=3;}
stats[1574]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154286080ULL,786432UL))return 2001573;
stats[1575]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545126140160ULL),((void*)545154286080ULL),((void*)545122680064ULL),((void*)548073451520ULL));
stats[1576]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122680064ULL),((void*)545126140160ULL),value1);
stats[1577]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545123470336ULL),((void*)545122683904ULL),((void*)545126140160ULL),((void*)545122680064ULL),((void*)545122673920ULL),value1);
stats[1578]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545122683904ULL),((void*)545123470336ULL),value1);
stats[1579]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545126140160ULL),((void*)545122683904ULL),((void*)545122670848ULL),((void*)545122136064ULL));
stats[1580]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545154023424ULL),((void*)545126140160ULL),((void*)545122680064ULL));
stats[1581]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001580;}
stats[1582]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001581;}
{struct Submit submit={5,6000,0,6,0,0,18446743527035877376ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001581;stats[0]++;stats[1]+=6;}
stats[1583]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001582;}
{struct Submit submit={5,6000,0,6,0,0,18446743527035879424ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001582;stats[0]++;stats[1]+=6;}
stats[1584]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,6291456UL))return 2001583;
stats[1585]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545160512000ULL,6291456UL))return 2001584;
stats[1586]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545166803456ULL),((void*)545154220544ULL),((void*)545160512000ULL),((void*)545122680064ULL),((void*)548111548416ULL),((void*)545122145792ULL),((void*)545122667776ULL));
stats[1587]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001586;}
stats[1588]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545122680064ULL),((void*)545122667776ULL));
stats[1589]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545122680320ULL),((void*)545122667776ULL));
stats[1590]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545122669312ULL),((void*)545122667776ULL));
stats[1591]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545122669568ULL),((void*)545122667776ULL));
stats[1592]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545122669824ULL),((void*)545122667776ULL));
stats[1593]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545166803456ULL)[r];unsigned b=((const unsigned*)545166803456ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001592;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035881472ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001592;stats[0]++;stats[1]+=3;}
stats[1594]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167065856ULL)[r];unsigned b=((const unsigned*)545167065856ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001593;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035883520ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001593;stats[0]++;stats[1]+=3;}
stats[1595]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167328256ULL)[r];unsigned b=((const unsigned*)545167328256ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001594;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035885568ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001594;stats[0]++;stats[1]+=3;}
stats[1596]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167590656ULL)[r];unsigned b=((const unsigned*)545167590656ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001595;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035887616ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001595;stats[0]++;stats[1]+=3;}
stats[1597]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167853056ULL)[r];unsigned b=((const unsigned*)545167853056ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001596;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035889664ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001596;stats[0]++;stats[1]+=3;}
stats[1598]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545168115456ULL)[r];unsigned b=((const unsigned*)545168115456ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001597;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035891712ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001597;stats[0]++;stats[1]+=3;}
stats[1599]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154023424ULL,393216UL))return 2001598;
stats[1600]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154416640ULL,393216UL))return 2001599;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140248576ULL),((void*)545154416640ULL),393216UL);
stats[1601]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154809856ULL,393216UL))return 2001600;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140641792ULL),((void*)545154809856ULL),393216UL);
stats[1602]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155203072ULL,393216UL))return 2001601;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141035008ULL),((void*)545155203072ULL),393216UL);
stats[1603]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155596288ULL,393216UL))return 2001602;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141428224ULL),((void*)545155596288ULL),393216UL);
stats[1604]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155989504ULL,393216UL))return 2001603;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141821440ULL),((void*)545155989504ULL),393216UL);
stats[1605]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545122683904ULL),((void*)545154023424ULL),((void*)545140248576ULL),((void*)545122667776ULL),((void*)545122680064ULL),((void*)548073484288ULL));
stats[1606]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545126140160ULL),((void*)545140641792ULL),((void*)545141035008ULL),((void*)545122680320ULL),((void*)545122669312ULL),((void*)548073476096ULL));
stats[1607]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545124256768ULL),((void*)545141428224ULL),((void*)545141821440ULL),((void*)545122669568ULL),((void*)545122669824ULL),((void*)548073467904ULL));
stats[1608]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138397184ULL)(((void*)545128171776ULL),((void*)545122683904ULL),((void*)545126140160ULL),((void*)545124256768ULL),value1);
stats[1609]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122680064ULL),((void*)545128171776ULL),value1);
stats[1610]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545122683904ULL),((void*)545123470336ULL),((void*)545128171776ULL),((void*)545122680064ULL),((void*)545122676992ULL),value1);
stats[1611]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545126140160ULL),((void*)545122683904ULL),value1);
stats[1612]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545126140160ULL),((void*)545122136064ULL));
stats[1613]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001612;}
stats[1614]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001613;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035893760ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001613;stats[0]++;stats[1]+=3;}
stats[1615]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,131072UL))return 2001614;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154220544ULL),131072UL);
stats[1616]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545126140160ULL),((void*)545139855360ULL),((void*)545122136064ULL),((void*)548073447424ULL));
stats[1617]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545126271232ULL),((void*)545126140160ULL),value1);
stats[1618]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545126140160ULL),((void*)545126271232ULL),((void*)545122154496ULL),((void*)545122146048ULL));
stats[1619]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545126140160ULL),value1);
stats[1620]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545154023424ULL),((void*)545122154496ULL),((void*)545122136064ULL));
stats[1621]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001620;}
stats[1622]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001621;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204380160ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001621;stats[0]++;stats[1]+=3;}
stats[1623]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154089472ULL,786432UL))return 2001622;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139921408ULL),((void*)545154089472ULL),786432UL);
stats[1624]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545126140160ULL),((void*)545139921408ULL),((void*)545122136064ULL),((void*)548073439232ULL));
stats[1625]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122136064ULL),((void*)545126140160ULL),value1);
stats[1626]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545123470336ULL),((void*)545122683904ULL),((void*)545126140160ULL),((void*)545122136064ULL),((void*)545122680832ULL),((void*)545122680576ULL),value1);
stats[1627]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545122667776ULL),((void*)545123470336ULL),value1);
stats[1628]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545126140160ULL),((void*)545122667776ULL),value1);
stats[1629]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122136064ULL),value1);
stats[1630]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545122136320ULL),value0,value1);
stats[1631]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545125222656ULL),value1);
stats[1632]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545123454208ULL),((void*)545126140160ULL),((void*)545122651136ULL),((void*)545122136064ULL));
stats[1633]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545123454208ULL),((void*)545122651136ULL));
stats[1634]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001633;}
stats[1635]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001634;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204382208ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001634;stats[0]++;stats[1]+=3;}
stats[1636]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,2097152UL))return 2001635;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140052480ULL),((void*)545154220544ULL),2097152UL);
stats[1637]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232273408ULL)(((void*)545128171776ULL),((void*)545140052480ULL),((void*)545122651136ULL),((void*)548073398272ULL));
stats[1638]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545138049024ULL)(((void*)545122136576ULL),((void*)545128171776ULL),value1);
stats[1639]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138044928ULL)(((void*)545130268928ULL),((void*)545128171776ULL),((void*)545122136576ULL),((void*)545122663424ULL),value1);
stats[1640]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139306496ULL)(((void*)545128171776ULL),((void*)545130268928ULL),((void*)545546043392ULL),value1,value0);
stats[1641]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139290112ULL)(((void*)545130268928ULL),((void*)545128171776ULL),((void*)545962360832ULL),((void*)545122136320ULL),((void*)545122136064ULL));
stats[1642]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139286016ULL)(((void*)545123454208ULL),((void*)545130268928ULL),value1);
stats[1643]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139281920ULL)(((void*)545128171776ULL),((void*)545130268928ULL),value1);
stats[1644]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545154023424ULL),((void*)545123454208ULL),((void*)545122663424ULL));
stats[1645]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545154285824ULL),((void*)545128171776ULL),((void*)545122663680ULL));
stats[1646]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001645;}
stats[1647]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,262400ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001646;}
stats[1648]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001647;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204384256ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001647;stats[0]++;stats[1]+=3;}
stats[1649]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545154285824ULL)[r];unsigned b=((const unsigned*)545154285824ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001648;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204386304ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001648;stats[0]++;stats[1]+=3;}
stats[1650]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154548224ULL,393216UL))return 2001649;
stats[1651]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154941440ULL,393216UL))return 2001650;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154941440ULL),393216UL);
stats[1652]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545126140160ULL),((void*)545154548224ULL),((void*)545139855360ULL),((void*)545122663424ULL),((void*)545122663680ULL),((void*)548073381888ULL));
stats[1653]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122663424ULL),((void*)545126140160ULL),value1);
stats[1654]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545123454208ULL),((void*)545122667776ULL),((void*)545126140160ULL),((void*)545122663424ULL),((void*)545122657280ULL),value1);
stats[1655]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545122667776ULL),((void*)545123454208ULL),value1);
stats[1656]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545126140160ULL),((void*)545122667776ULL),((void*)545122654208ULL),((void*)545122136064ULL));
stats[1657]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545154023424ULL),((void*)545126140160ULL),((void*)545122663424ULL));
stats[1658]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001657;}
stats[1659]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001658;}
{struct Submit submit={5,6000,0,6,0,0,18446743524204388352ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001658;stats[0]++;stats[1]+=6;}
stats[1660]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001659;}
{struct Submit submit={5,6000,0,6,0,0,18446743524204390400ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001659;stats[0]++;stats[1]+=6;}
stats[1661]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,6291456UL))return 2001660;
stats[1662]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545160512000ULL,6291456UL))return 2001661;
stats[1663]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545166803456ULL),((void*)545154220544ULL),((void*)545160512000ULL),((void*)545122663424ULL),((void*)548111450112ULL),((void*)545122146304ULL),((void*)545122651136ULL));
stats[1664]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001663;}
stats[1665]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545122663424ULL),((void*)545122651136ULL));
stats[1666]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545122663680ULL),((void*)545122651136ULL));
stats[1667]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545122663936ULL),((void*)545122651136ULL));
stats[1668]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545122664192ULL),((void*)545122651136ULL));
stats[1669]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545122652672ULL),((void*)545122651136ULL));
stats[1670]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545166803456ULL)[r];unsigned b=((const unsigned*)545166803456ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001669;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204392448ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001669;stats[0]++;stats[1]+=3;}
stats[1671]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167065856ULL)[r];unsigned b=((const unsigned*)545167065856ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001670;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204394496ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001670;stats[0]++;stats[1]+=3;}
stats[1672]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167328256ULL)[r];unsigned b=((const unsigned*)545167328256ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001671;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204396544ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001671;stats[0]++;stats[1]+=3;}
stats[1673]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167590656ULL)[r];unsigned b=((const unsigned*)545167590656ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001672;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204398592ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001672;stats[0]++;stats[1]+=3;}
stats[1674]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167853056ULL)[r];unsigned b=((const unsigned*)545167853056ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001673;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204400640ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001673;stats[0]++;stats[1]+=3;}
stats[1675]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545168115456ULL)[r];unsigned b=((const unsigned*)545168115456ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001674;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204402688ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001674;stats[0]++;stats[1]+=3;}
stats[1676]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154023424ULL,393216UL))return 2001675;
stats[1677]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154416640ULL,393216UL))return 2001676;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140248576ULL),((void*)545154416640ULL),393216UL);
stats[1678]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154809856ULL,393216UL))return 2001677;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140641792ULL),((void*)545154809856ULL),393216UL);
stats[1679]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155203072ULL,393216UL))return 2001678;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141035008ULL),((void*)545155203072ULL),393216UL);
stats[1680]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155596288ULL,393216UL))return 2001679;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141428224ULL),((void*)545155596288ULL),393216UL);
stats[1681]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155989504ULL,393216UL))return 2001680;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141821440ULL),((void*)545155989504ULL),393216UL);
stats[1682]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545122667776ULL),((void*)545154023424ULL),((void*)545140248576ULL),((void*)545122651136ULL),((void*)545122663424ULL),((void*)548073431040ULL));
stats[1683]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545126140160ULL),((void*)545140641792ULL),((void*)545141035008ULL),((void*)545122663680ULL),((void*)545122663936ULL),((void*)548073422848ULL));
stats[1684]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545124240640ULL),((void*)545141428224ULL),((void*)545141821440ULL),((void*)545122664192ULL),((void*)545122652672ULL),((void*)548073414656ULL));
stats[1685]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138397184ULL)(((void*)545128171776ULL),((void*)545122667776ULL),((void*)545126140160ULL),((void*)545124240640ULL),value1);
stats[1686]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122663424ULL),((void*)545128171776ULL),value1);
stats[1687]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545122667776ULL),((void*)545123454208ULL),((void*)545128171776ULL),((void*)545122663424ULL),((void*)545122660352ULL),value1);
stats[1688]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545126140160ULL),((void*)545122667776ULL),value1);
stats[1689]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545126140160ULL),((void*)545122136064ULL));
stats[1690]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001689;}
stats[1691]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001690;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204404736ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001690;stats[0]++;stats[1]+=3;}
stats[1692]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,131072UL))return 2001691;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154220544ULL),131072UL);
stats[1693]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545126140160ULL),((void*)545139855360ULL),((void*)545122136064ULL),((void*)548073377792ULL));
stats[1694]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545126271232ULL),((void*)545126140160ULL),value1);
stats[1695]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545126140160ULL),((void*)545126271232ULL),((void*)545122154496ULL),((void*)545122146560ULL));
stats[1696]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545126140160ULL),value1);
stats[1697]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545154023424ULL),((void*)545122154496ULL),((void*)545122136064ULL));
stats[1698]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001697;}
stats[1699]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001698;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204406784ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001698;stats[0]++;stats[1]+=3;}
stats[1700]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154089472ULL,786432UL))return 2001699;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139921408ULL),((void*)545154089472ULL),786432UL);
stats[1701]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545126140160ULL),((void*)545139921408ULL),((void*)545122136064ULL),((void*)548073369600ULL));
stats[1702]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122136064ULL),((void*)545126140160ULL),value1);
stats[1703]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545123454208ULL),((void*)545122667776ULL),((void*)545126140160ULL),((void*)545122136064ULL),((void*)545122664704ULL),((void*)545122664448ULL),value1);
stats[1704]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545122651136ULL),((void*)545123454208ULL),value1);
stats[1705]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545126140160ULL),((void*)545122651136ULL),value1);
stats[1706]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122136064ULL),value1);
stats[1707]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545122136320ULL),value0,value1);
stats[1708]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545125353728ULL),value1);
stats[1709]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545123437568ULL),((void*)545126140160ULL),((void*)545122635008ULL),((void*)545122136064ULL));
stats[1710]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545123437568ULL),((void*)545122635008ULL));
stats[1711]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001710;}
stats[1712]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001711;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204408832ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001711;stats[0]++;stats[1]+=3;}
stats[1713]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,1048576UL))return 2001712;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140052480ULL),((void*)545154220544ULL),1048576UL);
stats[1714]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545123437568ULL),((void*)545140052480ULL),((void*)545122635008ULL),((void*)548073336832ULL));
stats[1715]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545138487296ULL)(((void*)545122136576ULL),((void*)545123437568ULL),value1);
stats[1716]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138483200ULL)(((void*)545128171776ULL),((void*)545123437568ULL),((void*)545122136576ULL),((void*)545122647296ULL),value1);
stats[1717]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545123437568ULL),((void*)545128171776ULL),((void*)545930379264ULL),value1,value0);
stats[1718]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545128171776ULL),((void*)545123437568ULL),((void*)545963409408ULL),((void*)545122136320ULL),((void*)545122136064ULL));
stats[1719]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545123437568ULL),((void*)545128171776ULL),value1);
stats[1720]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545154023424ULL),((void*)545123437568ULL),((void*)545122647296ULL));
stats[1721]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001720;}
stats[1722]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001721;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204410880ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001721;stats[0]++;stats[1]+=3;}
stats[1723]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154286080ULL,786432UL))return 2001722;
stats[1724]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545126140160ULL),((void*)545154286080ULL),((void*)545122647296ULL),((void*)548073328640ULL));
stats[1725]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122647296ULL),((void*)545126140160ULL),value1);
stats[1726]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545123437568ULL),((void*)545122651136ULL),((void*)545126140160ULL),((void*)545122647296ULL),((void*)545122641152ULL),value1);
stats[1727]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545122651136ULL),((void*)545123437568ULL),value1);
stats[1728]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545126140160ULL),((void*)545122651136ULL),((void*)545122638080ULL),((void*)545122136064ULL));
stats[1729]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545154023424ULL),((void*)545126140160ULL),((void*)545122647296ULL));
stats[1730]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001729;}
stats[1731]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001730;}
{struct Submit submit={5,6000,0,6,0,0,18446743527343423488ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001730;stats[0]++;stats[1]+=6;}
stats[1732]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001731;}
{struct Submit submit={5,6000,0,6,0,0,18446743527343425536ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001731;stats[0]++;stats[1]+=6;}
stats[1733]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,6291456UL))return 2001732;
stats[1734]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545160512000ULL,6291456UL))return 2001733;
stats[1735]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545166803456ULL),((void*)545154220544ULL),((void*)545160512000ULL),((void*)545122647296ULL),((void*)548111351808ULL),((void*)545122146816ULL),((void*)545122635008ULL));
stats[1736]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001735;}
stats[1737]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545122647296ULL),((void*)545122635008ULL));
stats[1738]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545122647552ULL),((void*)545122635008ULL));
stats[1739]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545122636544ULL),((void*)545122635008ULL));
stats[1740]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545122636800ULL),((void*)545122635008ULL));
stats[1741]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545122637056ULL),((void*)545122635008ULL));
stats[1742]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545166803456ULL)[r];unsigned b=((const unsigned*)545166803456ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001741;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343427584ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001741;stats[0]++;stats[1]+=3;}
stats[1743]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167065856ULL)[r];unsigned b=((const unsigned*)545167065856ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001742;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343429632ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001742;stats[0]++;stats[1]+=3;}
stats[1744]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167328256ULL)[r];unsigned b=((const unsigned*)545167328256ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001743;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343431680ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001743;stats[0]++;stats[1]+=3;}
stats[1745]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167590656ULL)[r];unsigned b=((const unsigned*)545167590656ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001744;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343433728ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001744;stats[0]++;stats[1]+=3;}
stats[1746]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167853056ULL)[r];unsigned b=((const unsigned*)545167853056ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001745;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343435776ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001745;stats[0]++;stats[1]+=3;}
stats[1747]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545168115456ULL)[r];unsigned b=((const unsigned*)545168115456ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001746;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343437824ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001746;stats[0]++;stats[1]+=3;}
stats[1748]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154023424ULL,393216UL))return 2001747;
stats[1749]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154416640ULL,393216UL))return 2001748;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140248576ULL),((void*)545154416640ULL),393216UL);
stats[1750]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154809856ULL,393216UL))return 2001749;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140641792ULL),((void*)545154809856ULL),393216UL);
stats[1751]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155203072ULL,393216UL))return 2001750;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141035008ULL),((void*)545155203072ULL),393216UL);
stats[1752]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155596288ULL,393216UL))return 2001751;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141428224ULL),((void*)545155596288ULL),393216UL);
stats[1753]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155989504ULL,393216UL))return 2001752;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141821440ULL),((void*)545155989504ULL),393216UL);
stats[1754]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545122651136ULL),((void*)545154023424ULL),((void*)545140248576ULL),((void*)545122635008ULL),((void*)545122647296ULL),((void*)548073361408ULL));
stats[1755]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545126140160ULL),((void*)545140641792ULL),((void*)545141035008ULL),((void*)545122647552ULL),((void*)545122636544ULL),((void*)548073353216ULL));
stats[1756]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545124224000ULL),((void*)545141428224ULL),((void*)545141821440ULL),((void*)545122636800ULL),((void*)545122637056ULL),((void*)548073345024ULL));
stats[1757]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138397184ULL)(((void*)545128171776ULL),((void*)545122651136ULL),((void*)545126140160ULL),((void*)545124224000ULL),value1);
stats[1758]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122647296ULL),((void*)545128171776ULL),value1);
stats[1759]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545122651136ULL),((void*)545123437568ULL),((void*)545128171776ULL),((void*)545122647296ULL),((void*)545122644224ULL),value1);
stats[1760]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545126140160ULL),((void*)545122651136ULL),value1);
stats[1761]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545126140160ULL),((void*)545122136064ULL));
stats[1762]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001761;}
stats[1763]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001762;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343439872ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001762;stats[0]++;stats[1]+=3;}
stats[1764]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,131072UL))return 2001763;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154220544ULL),131072UL);
stats[1765]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545126140160ULL),((void*)545139855360ULL),((void*)545122136064ULL),((void*)548073324544ULL));
stats[1766]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545126271232ULL),((void*)545126140160ULL),value1);
stats[1767]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545126140160ULL),((void*)545126271232ULL),((void*)545122154496ULL),((void*)545122147072ULL));
stats[1768]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545126140160ULL),value1);
stats[1769]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545154023424ULL),((void*)545122154496ULL),((void*)545122136064ULL));
stats[1770]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001769;}
stats[1771]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001770;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343441920ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001770;stats[0]++;stats[1]+=3;}
stats[1772]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154089472ULL,786432UL))return 2001771;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139921408ULL),((void*)545154089472ULL),786432UL);
stats[1773]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545126140160ULL),((void*)545139921408ULL),((void*)545122136064ULL),((void*)548073316352ULL));
stats[1774]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122136064ULL),((void*)545126140160ULL),value1);
stats[1775]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545123437568ULL),((void*)545122651136ULL),((void*)545126140160ULL),((void*)545122136064ULL),((void*)545122648064ULL),((void*)545122647808ULL),value1);
stats[1776]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545122635008ULL),((void*)545123437568ULL),value1);
stats[1777]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545126140160ULL),((void*)545122635008ULL),value1);
stats[1778]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122136064ULL),value1);
stats[1779]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545122136320ULL),value0,value1);
stats[1780]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545125484800ULL),value1);
stats[1781]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545123421440ULL),((void*)545126140160ULL),((void*)545122618880ULL),((void*)545122136064ULL));
stats[1782]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545123421440ULL),((void*)545122618880ULL));
stats[1783]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001782;}
stats[1784]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001783;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343443968ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001783;stats[0]++;stats[1]+=3;}
stats[1785]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,1048576UL))return 2001784;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140052480ULL),((void*)545154220544ULL),1048576UL);
stats[1786]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545123421440ULL),((void*)545140052480ULL),((void*)545122618880ULL),((void*)548073283584ULL));
stats[1787]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545138487296ULL)(((void*)545122136576ULL),((void*)545123421440ULL),value1);
stats[1788]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138483200ULL)(((void*)545124470016ULL),((void*)545123421440ULL),((void*)545122136576ULL),((void*)545122631168ULL),value1);
stats[1789]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545123421440ULL),((void*)545124470016ULL),((void*)545930379264ULL),value1,value0);
stats[1790]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545124470016ULL),((void*)545123421440ULL),((void*)545963409408ULL),((void*)545122136320ULL),((void*)545122136064ULL));
stats[1791]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545123421440ULL),((void*)545124470016ULL),value1);
stats[1792]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545154023424ULL),((void*)545123421440ULL),((void*)545122631168ULL));
stats[1793]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001792;}
stats[1794]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001793;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343446016ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001793;stats[0]++;stats[1]+=3;}
stats[1795]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154286080ULL,786432UL))return 2001794;
stats[1796]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545126140160ULL),((void*)545154286080ULL),((void*)545122631168ULL),((void*)548073275392ULL));
stats[1797]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122631168ULL),((void*)545126140160ULL),value1);
stats[1798]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545123421440ULL),((void*)545122635008ULL),((void*)545126140160ULL),((void*)545122631168ULL),((void*)545122625024ULL),value1);
stats[1799]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545122635008ULL),((void*)545123421440ULL),value1);
stats[1800]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545126140160ULL),((void*)545122635008ULL),((void*)545122621952ULL),((void*)545122136064ULL));
stats[1801]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545154023424ULL),((void*)545126140160ULL),((void*)545122631168ULL));
stats[1802]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001801;}
stats[1803]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001802;}
{struct Submit submit={5,6000,0,6,0,0,18446743527343448064ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001802;stats[0]++;stats[1]+=6;}
stats[1804]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001803;}
{struct Submit submit={5,6000,0,6,0,0,18446743527343450112ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001803;stats[0]++;stats[1]+=6;}
stats[1805]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,6291456UL))return 2001804;
stats[1806]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545160512000ULL,6291456UL))return 2001805;
stats[1807]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545166803456ULL),((void*)545154220544ULL),((void*)545160512000ULL),((void*)545122631168ULL),((void*)548111253504ULL),((void*)545122147328ULL),((void*)545122618880ULL));
stats[1808]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001807;}
stats[1809]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545122631168ULL),((void*)545122618880ULL));
stats[1810]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545122631424ULL),((void*)545122618880ULL));
stats[1811]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545122620416ULL),((void*)545122618880ULL));
stats[1812]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545122620672ULL),((void*)545122618880ULL));
stats[1813]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545122620928ULL),((void*)545122618880ULL));
stats[1814]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545166803456ULL)[r];unsigned b=((const unsigned*)545166803456ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001813;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343452160ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001813;stats[0]++;stats[1]+=3;}
stats[1815]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167065856ULL)[r];unsigned b=((const unsigned*)545167065856ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001814;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343454208ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001814;stats[0]++;stats[1]+=3;}
stats[1816]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167328256ULL)[r];unsigned b=((const unsigned*)545167328256ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001815;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344570368ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001815;stats[0]++;stats[1]+=3;}
stats[1817]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167590656ULL)[r];unsigned b=((const unsigned*)545167590656ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001816;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344572416ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001816;stats[0]++;stats[1]+=3;}
stats[1818]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167853056ULL)[r];unsigned b=((const unsigned*)545167853056ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001817;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344574464ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001817;stats[0]++;stats[1]+=3;}
stats[1819]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545168115456ULL)[r];unsigned b=((const unsigned*)545168115456ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001818;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344576512ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001818;stats[0]++;stats[1]+=3;}
stats[1820]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154023424ULL,393216UL))return 2001819;
stats[1821]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154416640ULL,393216UL))return 2001820;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140248576ULL),((void*)545154416640ULL),393216UL);
stats[1822]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154809856ULL,393216UL))return 2001821;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140641792ULL),((void*)545154809856ULL),393216UL);
stats[1823]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155203072ULL,393216UL))return 2001822;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141035008ULL),((void*)545155203072ULL),393216UL);
stats[1824]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155596288ULL,393216UL))return 2001823;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141428224ULL),((void*)545155596288ULL),393216UL);
stats[1825]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155989504ULL,393216UL))return 2001824;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141821440ULL),((void*)545155989504ULL),393216UL);
stats[1826]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545122635008ULL),((void*)545154023424ULL),((void*)545140248576ULL),((void*)545122618880ULL),((void*)545122631168ULL),((void*)548073308160ULL));
stats[1827]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545126140160ULL),((void*)545140641792ULL),((void*)545141035008ULL),((void*)545122631424ULL),((void*)545122620416ULL),((void*)548073299968ULL));
stats[1828]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545124207872ULL),((void*)545141428224ULL),((void*)545141821440ULL),((void*)545122620672ULL),((void*)545122620928ULL),((void*)548073291776ULL));
stats[1829]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138397184ULL)(((void*)545128171776ULL),((void*)545122635008ULL),((void*)545126140160ULL),((void*)545124207872ULL),value1);
stats[1830]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122631168ULL),((void*)545128171776ULL),value1);
stats[1831]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545122635008ULL),((void*)545123421440ULL),((void*)545128171776ULL),((void*)545122631168ULL),((void*)545122628096ULL),value1);
stats[1832]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545126140160ULL),((void*)545122635008ULL),value1);
stats[1833]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545126140160ULL),((void*)545122136064ULL));
stats[1834]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001833;}
stats[1835]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001834;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344578560ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001834;stats[0]++;stats[1]+=3;}
stats[1836]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,131072UL))return 2001835;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154220544ULL),131072UL);
stats[1837]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545126140160ULL),((void*)545139855360ULL),((void*)545122136064ULL),((void*)548073271296ULL));
stats[1838]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545126271232ULL),((void*)545126140160ULL),value1);
stats[1839]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545126140160ULL),((void*)545126271232ULL),((void*)545122154496ULL),((void*)545122147584ULL));
stats[1840]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545126140160ULL),value1);
stats[1841]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545154023424ULL),((void*)545122154496ULL),((void*)545122136064ULL));
stats[1842]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001841;}
stats[1843]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001842;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344580608ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001842;stats[0]++;stats[1]+=3;}
stats[1844]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154089472ULL,786432UL))return 2001843;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139921408ULL),((void*)545154089472ULL),786432UL);
stats[1845]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545126140160ULL),((void*)545139921408ULL),((void*)545122136064ULL),((void*)548073263104ULL));
stats[1846]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122136064ULL),((void*)545126140160ULL),value1);
stats[1847]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545123421440ULL),((void*)545122635008ULL),((void*)545126140160ULL),((void*)545122136064ULL),((void*)545122631936ULL),((void*)545122631680ULL),value1);
stats[1848]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545122618880ULL),((void*)545123421440ULL),value1);
stats[1849]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545126140160ULL),((void*)545122618880ULL),value1);
stats[1850]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122136064ULL),value1);
stats[1851]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545122136320ULL),value0,value1);
stats[1852]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545125615872ULL),value1);
stats[1853]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545123405312ULL),((void*)545126140160ULL),((void*)545122602752ULL),((void*)545122136064ULL));
stats[1854]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545123405312ULL),((void*)545122602752ULL));
stats[1855]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001854;}
stats[1856]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001855;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344582656ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001855;stats[0]++;stats[1]+=3;}
stats[1857]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,1048576UL))return 2001856;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140052480ULL),((void*)545154220544ULL),1048576UL);
stats[1858]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545123405312ULL),((void*)545140052480ULL),((void*)545122602752ULL),((void*)548073230336ULL));
stats[1859]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545138487296ULL)(((void*)545122136576ULL),((void*)545123405312ULL),value1);
stats[1860]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138483200ULL)(((void*)545124453888ULL),((void*)545123405312ULL),((void*)545122136576ULL),((void*)545122615040ULL),value1);
stats[1861]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545123405312ULL),((void*)545124453888ULL),((void*)545930379264ULL),value1,value0);
stats[1862]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545124453888ULL),((void*)545123405312ULL),((void*)545963409408ULL),((void*)545122136320ULL),((void*)545122136064ULL));
stats[1863]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545123405312ULL),((void*)545124453888ULL),value1);
stats[1864]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545154023424ULL),((void*)545123405312ULL),((void*)545122615040ULL));
stats[1865]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001864;}
stats[1866]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001865;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344584704ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001865;stats[0]++;stats[1]+=3;}
stats[1867]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154286080ULL,786432UL))return 2001866;
stats[1868]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545126140160ULL),((void*)545154286080ULL),((void*)545122615040ULL),((void*)548073222144ULL));
stats[1869]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122615040ULL),((void*)545126140160ULL),value1);
stats[1870]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545123405312ULL),((void*)545122618880ULL),((void*)545126140160ULL),((void*)545122615040ULL),((void*)545122608896ULL),value1);
stats[1871]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545122618880ULL),((void*)545123405312ULL),value1);
stats[1872]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545126140160ULL),((void*)545122618880ULL),((void*)545122605824ULL),((void*)545122136064ULL));
stats[1873]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545154023424ULL),((void*)545126140160ULL),((void*)545122615040ULL));
stats[1874]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001873;}
stats[1875]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001874;}
{struct Submit submit={5,6000,0,6,0,0,18446743527344586752ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001874;stats[0]++;stats[1]+=6;}
stats[1876]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001875;}
{struct Submit submit={5,6000,0,6,0,0,18446743527344588800ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001875;stats[0]++;stats[1]+=6;}
stats[1877]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,6291456UL))return 2001876;
stats[1878]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545160512000ULL,6291456UL))return 2001877;
stats[1879]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545166803456ULL),((void*)545154220544ULL),((void*)545160512000ULL),((void*)545122615040ULL),((void*)548111155200ULL),((void*)545122147840ULL),((void*)545122602752ULL));
stats[1880]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001879;}
stats[1881]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545122615040ULL),((void*)545122602752ULL));
stats[1882]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545122615296ULL),((void*)545122602752ULL));
stats[1883]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545122604288ULL),((void*)545122602752ULL));
stats[1884]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545122604544ULL),((void*)545122602752ULL));
stats[1885]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545122604800ULL),((void*)545122602752ULL));
stats[1886]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545166803456ULL)[r];unsigned b=((const unsigned*)545166803456ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001885;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344590848ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001885;stats[0]++;stats[1]+=3;}
stats[1887]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167065856ULL)[r];unsigned b=((const unsigned*)545167065856ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001886;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344592896ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001886;stats[0]++;stats[1]+=3;}
stats[1888]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167328256ULL)[r];unsigned b=((const unsigned*)545167328256ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001887;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344594944ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001887;stats[0]++;stats[1]+=3;}
stats[1889]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167590656ULL)[r];unsigned b=((const unsigned*)545167590656ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001888;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344596992ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001888;stats[0]++;stats[1]+=3;}
stats[1890]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167853056ULL)[r];unsigned b=((const unsigned*)545167853056ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001889;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344599040ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001889;stats[0]++;stats[1]+=3;}
stats[1891]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545168115456ULL)[r];unsigned b=((const unsigned*)545168115456ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001890;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344601088ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001890;stats[0]++;stats[1]+=3;}
stats[1892]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154023424ULL,393216UL))return 2001891;
stats[1893]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154416640ULL,393216UL))return 2001892;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140248576ULL),((void*)545154416640ULL),393216UL);
stats[1894]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154809856ULL,393216UL))return 2001893;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140641792ULL),((void*)545154809856ULL),393216UL);
stats[1895]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155203072ULL,393216UL))return 2001894;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141035008ULL),((void*)545155203072ULL),393216UL);
stats[1896]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155596288ULL,393216UL))return 2001895;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141428224ULL),((void*)545155596288ULL),393216UL);
stats[1897]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155989504ULL,393216UL))return 2001896;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141821440ULL),((void*)545155989504ULL),393216UL);
stats[1898]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545122618880ULL),((void*)545154023424ULL),((void*)545140248576ULL),((void*)545122602752ULL),((void*)545122615040ULL),((void*)548073254912ULL));
stats[1899]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545126140160ULL),((void*)545140641792ULL),((void*)545141035008ULL),((void*)545122615296ULL),((void*)545122604288ULL),((void*)548073246720ULL));
stats[1900]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545124191744ULL),((void*)545141428224ULL),((void*)545141821440ULL),((void*)545122604544ULL),((void*)545122604800ULL),((void*)548073238528ULL));
stats[1901]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138397184ULL)(((void*)545128171776ULL),((void*)545122618880ULL),((void*)545126140160ULL),((void*)545124191744ULL),value1);
stats[1902]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122615040ULL),((void*)545128171776ULL),value1);
stats[1903]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545122618880ULL),((void*)545123405312ULL),((void*)545128171776ULL),((void*)545122615040ULL),((void*)545122611968ULL),value1);
stats[1904]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545126140160ULL),((void*)545122618880ULL),value1);
stats[1905]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545126140160ULL),((void*)545122136064ULL));
stats[1906]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001905;}
stats[1907]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001906;}
{struct Submit submit={5,6000,0,3,0,0,18446743525224906752ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001906;stats[0]++;stats[1]+=3;}
stats[1908]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,131072UL))return 2001907;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154220544ULL),131072UL);
stats[1909]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545126140160ULL),((void*)545139855360ULL),((void*)545122136064ULL),((void*)548072824832ULL));
stats[1910]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545126271232ULL),((void*)545126140160ULL),value1);
stats[1911]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545126140160ULL),((void*)545126271232ULL),((void*)545122154496ULL),((void*)545122148096ULL));
stats[1912]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545126140160ULL),value1);
stats[1913]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545154023424ULL),((void*)545122154496ULL),((void*)545122136064ULL));
stats[1914]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001913;}
stats[1915]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001914;}
{struct Submit submit={5,6000,0,3,0,0,18446743525224908800ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001914;stats[0]++;stats[1]+=3;}
stats[1916]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154089472ULL,786432UL))return 2001915;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139921408ULL),((void*)545154089472ULL),786432UL);
stats[1917]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545126140160ULL),((void*)545139921408ULL),((void*)545122136064ULL),((void*)548072816640ULL));
stats[1918]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122136064ULL),((void*)545126140160ULL),value1);
stats[1919]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545123405312ULL),((void*)545122618880ULL),((void*)545126140160ULL),((void*)545122136064ULL),((void*)545122615808ULL),((void*)545122615552ULL),value1);
stats[1920]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545122602752ULL),((void*)545123405312ULL),value1);
stats[1921]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545126140160ULL),((void*)545122602752ULL),value1);
stats[1922]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122136064ULL),value1);
stats[1923]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545122136320ULL),value0,value1);
stats[1924]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545125746944ULL),value1);
stats[1925]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545123389184ULL),((void*)545126140160ULL),((void*)545122586624ULL),((void*)545122136064ULL));
stats[1926]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545123389184ULL),((void*)545122586624ULL));
stats[1927]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001926;}
stats[1928]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001927;}
{struct Submit submit={5,6000,0,3,0,0,18446743525224910848ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001927;stats[0]++;stats[1]+=3;}
stats[1929]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,1048576UL))return 2001928;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140052480ULL),((void*)545154220544ULL),1048576UL);
stats[1930]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545123389184ULL),((void*)545140052480ULL),((void*)545122586624ULL),((void*)548072783872ULL));
stats[1931]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545138487296ULL)(((void*)545122136576ULL),((void*)545123389184ULL),value1);
stats[1932]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138483200ULL)(((void*)545124437760ULL),((void*)545123389184ULL),((void*)545122136576ULL),((void*)545122598912ULL),value1);
stats[1933]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545123389184ULL),((void*)545124437760ULL),((void*)545930379264ULL),value1,value0);
stats[1934]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545124437760ULL),((void*)545123389184ULL),((void*)545963409408ULL),((void*)545122136320ULL),((void*)545122136064ULL));
stats[1935]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545123389184ULL),((void*)545124437760ULL),value1);
stats[1936]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545154023424ULL),((void*)545123389184ULL),((void*)545122598912ULL));
stats[1937]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001936;}
stats[1938]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001937;}
{struct Submit submit={5,6000,0,3,0,0,18446743525224912896ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001937;stats[0]++;stats[1]+=3;}
stats[1939]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154286080ULL,786432UL))return 2001938;
stats[1940]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545126140160ULL),((void*)545154286080ULL),((void*)545122598912ULL),((void*)548072775680ULL));
stats[1941]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122598912ULL),((void*)545126140160ULL),value1);
stats[1942]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545123389184ULL),((void*)545122602752ULL),((void*)545126140160ULL),((void*)545122598912ULL),((void*)545122592768ULL),value1);
stats[1943]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545122602752ULL),((void*)545123389184ULL),value1);
stats[1944]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545126140160ULL),((void*)545122602752ULL),((void*)545122589696ULL),((void*)545122136064ULL));
stats[1945]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545154023424ULL),((void*)545126140160ULL),((void*)545122598912ULL));
stats[1946]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001945;}
stats[1947]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001946;}
{struct Submit submit={5,6000,0,6,0,0,18446743525224914944ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001946;stats[0]++;stats[1]+=6;}
stats[1948]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001947;}
{struct Submit submit={5,6000,0,6,0,0,18446743525224916992ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001947;stats[0]++;stats[1]+=6;}
stats[1949]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,6291456UL))return 2001948;
stats[1950]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545160512000ULL,6291456UL))return 2001949;
stats[1951]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545166803456ULL),((void*)545154220544ULL),((void*)545160512000ULL),((void*)545122598912ULL),((void*)548111056896ULL),((void*)545122148352ULL),((void*)545122586624ULL));
stats[1952]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001951;}
stats[1953]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545122598912ULL),((void*)545122586624ULL));
stats[1954]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545122599168ULL),((void*)545122586624ULL));
stats[1955]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545122588160ULL),((void*)545122586624ULL));
stats[1956]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545122588416ULL),((void*)545122586624ULL));
stats[1957]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545122588672ULL),((void*)545122586624ULL));
stats[1958]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545166803456ULL)[r];unsigned b=((const unsigned*)545166803456ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001957;}
{struct Submit submit={5,6000,0,3,0,0,18446743525224919040ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001957;stats[0]++;stats[1]+=3;}
stats[1959]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167065856ULL)[r];unsigned b=((const unsigned*)545167065856ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001958;}
{struct Submit submit={5,6000,0,3,0,0,18446743525224921088ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001958;stats[0]++;stats[1]+=3;}
stats[1960]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167328256ULL)[r];unsigned b=((const unsigned*)545167328256ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001959;}
{struct Submit submit={5,6000,0,3,0,0,18446743525224923136ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001959;stats[0]++;stats[1]+=3;}
stats[1961]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167590656ULL)[r];unsigned b=((const unsigned*)545167590656ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001960;}
{struct Submit submit={5,6000,0,3,0,0,18446743525224925184ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001960;stats[0]++;stats[1]+=3;}
stats[1962]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167853056ULL)[r];unsigned b=((const unsigned*)545167853056ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001961;}
{struct Submit submit={5,6000,0,3,0,0,18446743525224927232ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001961;stats[0]++;stats[1]+=3;}
stats[1963]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545168115456ULL)[r];unsigned b=((const unsigned*)545168115456ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001962;}
{struct Submit submit={5,6000,0,3,0,0,18446743525224929280ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001962;stats[0]++;stats[1]+=3;}
stats[1964]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154023424ULL,393216UL))return 2001963;
stats[1965]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154416640ULL,393216UL))return 2001964;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140248576ULL),((void*)545154416640ULL),393216UL);
stats[1966]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154809856ULL,393216UL))return 2001965;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140641792ULL),((void*)545154809856ULL),393216UL);
stats[1967]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155203072ULL,393216UL))return 2001966;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141035008ULL),((void*)545155203072ULL),393216UL);
stats[1968]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155596288ULL,393216UL))return 2001967;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141428224ULL),((void*)545155596288ULL),393216UL);
stats[1969]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155989504ULL,393216UL))return 2001968;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141821440ULL),((void*)545155989504ULL),393216UL);
stats[1970]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545122602752ULL),((void*)545154023424ULL),((void*)545140248576ULL),((void*)545122586624ULL),((void*)545122598912ULL),((void*)548072808448ULL));
stats[1971]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545126140160ULL),((void*)545140641792ULL),((void*)545141035008ULL),((void*)545122599168ULL),((void*)545122588160ULL),((void*)548072800256ULL));
stats[1972]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545124175616ULL),((void*)545141428224ULL),((void*)545141821440ULL),((void*)545122588416ULL),((void*)545122588672ULL),((void*)548072792064ULL));
stats[1973]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138397184ULL)(((void*)545124962048ULL),((void*)545122602752ULL),((void*)545126140160ULL),((void*)545124175616ULL),value1);
stats[1974]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122598912ULL),((void*)545124962048ULL),value1);
stats[1975]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545122602752ULL),((void*)545123389184ULL),((void*)545124962048ULL),((void*)545122598912ULL),((void*)545122595840ULL),value1);
stats[1976]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545126140160ULL),((void*)545122602752ULL),value1);
stats[1977]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545126140160ULL),((void*)545122136064ULL));
stats[1978]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001977;}
stats[1979]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001978;}
{struct Submit submit={5,6000,0,3,0,0,18446743525224931328ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001978;stats[0]++;stats[1]+=3;}
stats[1980]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,131072UL))return 2001979;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154220544ULL),131072UL);
stats[1981]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545126140160ULL),((void*)545139855360ULL),((void*)545122136064ULL),((void*)548072771584ULL));
stats[1982]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545126271232ULL),((void*)545126140160ULL),value1);
stats[1983]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545126140160ULL),((void*)545126271232ULL),((void*)545122154496ULL),((void*)545122148608ULL));
stats[1984]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545126140160ULL),value1);
stats[1985]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545154023424ULL),((void*)545122154496ULL),((void*)545122586624ULL));
stats[1986]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001985;}
stats[1987]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001986;}
{struct Submit submit={5,6000,0,3,0,0,18446743525224933376ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001986;stats[0]++;stats[1]+=3;}
stats[1988]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154089472ULL,786432UL))return 2001987;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139921408ULL),((void*)545154089472ULL),786432UL);
stats[1989]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545126140160ULL),((void*)545139921408ULL),((void*)545122586624ULL),((void*)548072763392ULL));
stats[1990]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122136064ULL),((void*)545126140160ULL),value1);
stats[1991]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545123389184ULL),((void*)545122602752ULL),((void*)545126140160ULL),((void*)545122136064ULL),((void*)545122599680ULL),((void*)545122599424ULL),value1);
stats[1992]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545122586624ULL),((void*)545123389184ULL),value1);
stats[1993]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545126140160ULL),((void*)545122586624ULL),value1);
stats[1994]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122136064ULL),value1);
stats[1995]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545122136320ULL),value0,value1);
stats[1996]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545125878016ULL),value1);
stats[1997]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545123373056ULL),((void*)545126140160ULL),((void*)545122569984ULL),((void*)545122136064ULL));
stats[1998]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545123373056ULL),((void*)545122569984ULL));
stats[1999]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001998;}
stats[2000]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001999;}
{struct Submit submit={5,6000,0,3,0,0,18446743525224935424ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001999;stats[0]++;stats[1]+=3;}
stats[2001]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,2097152UL))return 2002000;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140052480ULL),((void*)545154220544ULL),2097152UL);
stats[2002]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232273408ULL)(((void*)545123373056ULL),((void*)545140052480ULL),((void*)545122569984ULL),((void*)548072722432ULL));
stats[2003]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545138049024ULL)(((void*)545122136576ULL),((void*)545123373056ULL),value1);
stats[2004]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138044928ULL)(((void*)545128171776ULL),((void*)545123373056ULL),((void*)545122136576ULL),((void*)545122582272ULL),value1);
stats[2005]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139306496ULL)(((void*)545123373056ULL),((void*)545128171776ULL),((void*)545546043392ULL),value1,value0);
stats[2006]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139290112ULL)(((void*)545128171776ULL),((void*)545123373056ULL),((void*)545962360832ULL),((void*)545122136320ULL),((void*)545122136064ULL));
stats[2007]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139286016ULL)(((void*)545123373056ULL),((void*)545128171776ULL),value1);
stats[2008]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139281920ULL)(((void*)545124421632ULL),((void*)545128171776ULL),value1);
stats[2009]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545154023424ULL),((void*)545123373056ULL),((void*)545122582272ULL));
stats[2010]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545154285824ULL),((void*)545124421632ULL),((void*)545122582528ULL));
stats[2011]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002010;}
stats[2012]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,262400ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002011;}
stats[2013]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002012;}
{struct Submit submit={5,6000,0,3,0,0,18446743525224937472ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002012;stats[0]++;stats[1]+=3;}
stats[2014]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545154285824ULL)[r];unsigned b=((const unsigned*)545154285824ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002013;}
{struct Submit submit={5,6000,0,3,0,0,18446743524558831616ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002013;stats[0]++;stats[1]+=3;}
stats[2015]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154548224ULL,393216UL))return 2002014;
stats[2016]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154941440ULL,393216UL))return 2002015;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154941440ULL),393216UL);
stats[2017]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545126140160ULL),((void*)545154548224ULL),((void*)545139855360ULL),((void*)545122582272ULL),((void*)545122582528ULL),((void*)548072714240ULL));
stats[2018]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122582272ULL),((void*)545126140160ULL),value1);
stats[2019]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545123373056ULL),((void*)545122586624ULL),((void*)545126140160ULL),((void*)545122582272ULL),((void*)545122576128ULL),value1);
stats[2020]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545122586624ULL),((void*)545123373056ULL),value1);
stats[2021]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545126140160ULL),((void*)545122586624ULL),((void*)545122573056ULL),((void*)545122136064ULL));
stats[2022]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545154023424ULL),((void*)545126140160ULL),((void*)545122582272ULL));
stats[2023]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002022;}
stats[2024]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002023;}
{struct Submit submit={5,6000,0,6,0,0,18446743524558833664ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002023;stats[0]++;stats[1]+=6;}
stats[2025]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002024;}
{struct Submit submit={5,6000,0,6,0,0,18446743524558835712ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002024;stats[0]++;stats[1]+=6;}
stats[2026]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,6291456UL))return 2002025;
stats[2027]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545160512000ULL,6291456UL))return 2002026;
stats[2028]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545166803456ULL),((void*)545154220544ULL),((void*)545160512000ULL),((void*)545122582272ULL),((void*)548110958592ULL),((void*)545122148864ULL),((void*)545122569984ULL));
stats[2029]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002028;}
stats[2030]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545122582272ULL),((void*)545122569984ULL));
stats[2031]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545122582528ULL),((void*)545122569984ULL));
stats[2032]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545122582784ULL),((void*)545122569984ULL));
stats[2033]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545122583040ULL),((void*)545122569984ULL));
stats[2034]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545122571520ULL),((void*)545122569984ULL));
stats[2035]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545166803456ULL)[r];unsigned b=((const unsigned*)545166803456ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002034;}
{struct Submit submit={5,6000,0,3,0,0,18446743524558837760ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002034;stats[0]++;stats[1]+=3;}
stats[2036]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167065856ULL)[r];unsigned b=((const unsigned*)545167065856ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002035;}
{struct Submit submit={5,6000,0,3,0,0,18446743524558839808ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002035;stats[0]++;stats[1]+=3;}
stats[2037]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167328256ULL)[r];unsigned b=((const unsigned*)545167328256ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002036;}
{struct Submit submit={5,6000,0,3,0,0,18446743524558841856ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002036;stats[0]++;stats[1]+=3;}
stats[2038]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167590656ULL)[r];unsigned b=((const unsigned*)545167590656ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002037;}
{struct Submit submit={5,6000,0,3,0,0,18446743524558843904ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002037;stats[0]++;stats[1]+=3;}
stats[2039]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167853056ULL)[r];unsigned b=((const unsigned*)545167853056ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002038;}
{struct Submit submit={5,6000,0,3,0,0,18446743524558845952ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002038;stats[0]++;stats[1]+=3;}
stats[2040]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545168115456ULL)[r];unsigned b=((const unsigned*)545168115456ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002039;}
{struct Submit submit={5,6000,0,3,0,0,18446743524558848000ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002039;stats[0]++;stats[1]+=3;}
stats[2041]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154023424ULL,393216UL))return 2002040;
stats[2042]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154416640ULL,393216UL))return 2002041;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140248576ULL),((void*)545154416640ULL),393216UL);
stats[2043]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154809856ULL,393216UL))return 2002042;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140641792ULL),((void*)545154809856ULL),393216UL);
stats[2044]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155203072ULL,393216UL))return 2002043;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141035008ULL),((void*)545155203072ULL),393216UL);
stats[2045]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155596288ULL,393216UL))return 2002044;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141428224ULL),((void*)545155596288ULL),393216UL);
stats[2046]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155989504ULL,393216UL))return 2002045;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141821440ULL),((void*)545155989504ULL),393216UL);
stats[2047]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545122586624ULL),((void*)545154023424ULL),((void*)545140248576ULL),((void*)545122569984ULL),((void*)545122582272ULL),((void*)548072755200ULL));
stats[2048]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545126140160ULL),((void*)545140641792ULL),((void*)545141035008ULL),((void*)545122582528ULL),((void*)545122582784ULL),((void*)548072747008ULL));
stats[2049]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545124159488ULL),((void*)545141428224ULL),((void*)545141821440ULL),((void*)545122583040ULL),((void*)545122571520ULL),((void*)548072738816ULL));
stats[2050]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138397184ULL)(((void*)545124945920ULL),((void*)545122586624ULL),((void*)545126140160ULL),((void*)545124159488ULL),value1);
stats[2051]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122582272ULL),((void*)545124945920ULL),value1);
stats[2052]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545122586624ULL),((void*)545123373056ULL),((void*)545124945920ULL),((void*)545122582272ULL),((void*)545122579200ULL),value1);
stats[2053]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545126140160ULL),((void*)545122586624ULL),value1);
stats[2054]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545126140160ULL),((void*)545122136064ULL));
stats[2055]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002054;}
stats[2056]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002055;}
{struct Submit submit={5,6000,0,3,0,0,18446743524558850048ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002055;stats[0]++;stats[1]+=3;}
stats[2057]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,131072UL))return 2002056;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154220544ULL),131072UL);
stats[2058]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545126140160ULL),((void*)545139855360ULL),((void*)545122136064ULL),((void*)548072710144ULL));
stats[2059]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545126271232ULL),((void*)545126140160ULL),value1);
stats[2060]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545126140160ULL),((void*)545126271232ULL),((void*)545122154496ULL),((void*)545122149120ULL));
stats[2061]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545126140160ULL),value1);
stats[2062]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545154023424ULL),((void*)545122154496ULL),((void*)545122569984ULL));
stats[2063]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002062;}
stats[2064]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002063;}
{struct Submit submit={5,6000,0,3,0,0,18446743524558852096ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002063;stats[0]++;stats[1]+=3;}
stats[2065]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154089472ULL,786432UL))return 2002064;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139921408ULL),((void*)545154089472ULL),786432UL);
stats[2066]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545126140160ULL),((void*)545139921408ULL),((void*)545122569984ULL),((void*)548072701952ULL));
stats[2067]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122136064ULL),((void*)545126140160ULL),value1);
stats[2068]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545123373056ULL),((void*)545122586624ULL),((void*)545126140160ULL),((void*)545122136064ULL),((void*)545122583552ULL),((void*)545122583296ULL),value1);
stats[2069]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545122569984ULL),((void*)545123373056ULL),value1);
stats[2070]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545126140160ULL),((void*)545122569984ULL),value1);
stats[2071]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122136064ULL),value1);
stats[2072]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545122136320ULL),value0,value1);
stats[2073]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545126009088ULL),value1);
stats[2074]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545123356416ULL),((void*)545126140160ULL),((void*)545122553856ULL),((void*)545122136064ULL));
stats[2075]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545123356416ULL),((void*)545122553856ULL));
stats[2076]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002075;}
stats[2077]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002076;}
{struct Submit submit={5,6000,0,3,0,0,18446743524558854144ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002076;stats[0]++;stats[1]+=3;}
stats[2078]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,1048576UL))return 2002077;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140052480ULL),((void*)545154220544ULL),1048576UL);
stats[2079]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545123356416ULL),((void*)545140052480ULL),((void*)545122553856ULL),((void*)548072669184ULL));
stats[2080]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545138487296ULL)(((void*)545122136576ULL),((void*)545123356416ULL),value1);
stats[2081]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138483200ULL)(((void*)545124404992ULL),((void*)545123356416ULL),((void*)545122136576ULL),((void*)545122566144ULL),value1);
stats[2082]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545123356416ULL),((void*)545124404992ULL),((void*)545930379264ULL),value1,value0);
stats[2083]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545124404992ULL),((void*)545123356416ULL),((void*)545963409408ULL),((void*)545122136320ULL),((void*)545122136064ULL));
stats[2084]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545123356416ULL),((void*)545124404992ULL),value1);
stats[2085]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545154023424ULL),((void*)545123356416ULL),((void*)545122566144ULL));
stats[2086]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002085;}
stats[2087]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002086;}
{struct Submit submit={5,6000,0,3,0,0,18446743524558856192ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002086;stats[0]++;stats[1]+=3;}
stats[2088]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154286080ULL,786432UL))return 2002087;
stats[2089]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545123356416ULL),((void*)545154286080ULL),((void*)545122566144ULL),((void*)548072660992ULL));
stats[2090]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122566144ULL),((void*)545123356416ULL),value1);
stats[2091]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545124142848ULL),((void*)545122569984ULL),((void*)545123356416ULL),((void*)545122566144ULL),((void*)545122560000ULL),value1);
stats[2092]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545122569984ULL),((void*)545124142848ULL),value1);
stats[2093]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545123356416ULL),((void*)545122569984ULL),((void*)545122556928ULL),((void*)545122136064ULL));
stats[2094]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545154023424ULL),((void*)545123356416ULL),((void*)545122566144ULL));
stats[2095]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002094;}
stats[2096]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002095;}
{struct Submit submit={5,6000,0,6,0,0,18446743524558858240ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002095;stats[0]++;stats[1]+=6;}
stats[2097]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002096;}
{struct Submit submit={5,6000,0,6,0,0,18446743524558860288ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002096;stats[0]++;stats[1]+=6;}
stats[2098]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,6291456UL))return 2002097;
stats[2099]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545160512000ULL,6291456UL))return 2002098;
stats[2100]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545166803456ULL),((void*)545154220544ULL),((void*)545160512000ULL),((void*)545122566144ULL),((void*)548110860288ULL),((void*)545122149376ULL),((void*)545122553856ULL));
stats[2101]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002100;}
stats[2102]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545122566144ULL),((void*)545122553856ULL));
stats[2103]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545122566400ULL),((void*)545122553856ULL));
stats[2104]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545122555392ULL),((void*)545122553856ULL));
stats[2105]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545122555648ULL),((void*)545122553856ULL));
stats[2106]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545122555904ULL),((void*)545122553856ULL));
stats[2107]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545166803456ULL)[r];unsigned b=((const unsigned*)545166803456ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002106;}
{struct Submit submit={5,6000,0,3,0,0,18446743524558862336ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002106;stats[0]++;stats[1]+=3;}
stats[2108]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167065856ULL)[r];unsigned b=((const unsigned*)545167065856ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002107;}
{struct Submit submit={5,6000,0,3,0,0,18446743525984436224ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002107;stats[0]++;stats[1]+=3;}
stats[2109]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167328256ULL)[r];unsigned b=((const unsigned*)545167328256ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002108;}
{struct Submit submit={5,6000,0,3,0,0,18446743525984438272ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002108;stats[0]++;stats[1]+=3;}
stats[2110]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167590656ULL)[r];unsigned b=((const unsigned*)545167590656ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002109;}
{struct Submit submit={5,6000,0,3,0,0,18446743525984440320ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002109;stats[0]++;stats[1]+=3;}
stats[2111]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167853056ULL)[r];unsigned b=((const unsigned*)545167853056ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002110;}
{struct Submit submit={5,6000,0,3,0,0,18446743525984442368ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002110;stats[0]++;stats[1]+=3;}
stats[2112]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545168115456ULL)[r];unsigned b=((const unsigned*)545168115456ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002111;}
{struct Submit submit={5,6000,0,3,0,0,18446743525984444416ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002111;stats[0]++;stats[1]+=3;}
stats[2113]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154023424ULL,393216UL))return 2002112;
stats[2114]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154416640ULL,393216UL))return 2002113;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140248576ULL),((void*)545154416640ULL),393216UL);
stats[2115]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154809856ULL,393216UL))return 2002114;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140641792ULL),((void*)545154809856ULL),393216UL);
stats[2116]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155203072ULL,393216UL))return 2002115;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141035008ULL),((void*)545155203072ULL),393216UL);
stats[2117]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155596288ULL,393216UL))return 2002116;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141428224ULL),((void*)545155596288ULL),393216UL);
stats[2118]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155989504ULL,393216UL))return 2002117;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141821440ULL),((void*)545155989504ULL),393216UL);
stats[2119]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545122569984ULL),((void*)545154023424ULL),((void*)545140248576ULL),((void*)545122553856ULL),((void*)545122566144ULL),((void*)548072693760ULL));
stats[2120]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545123356416ULL),((void*)545140641792ULL),((void*)545141035008ULL),((void*)545122566400ULL),((void*)545122555392ULL),((void*)548072685568ULL));
stats[2121]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545124929280ULL),((void*)545141428224ULL),((void*)545141821440ULL),((void*)545122555648ULL),((void*)545122555904ULL),((void*)548072677376ULL));
stats[2122]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138397184ULL)(((void*)545125715712ULL),((void*)545122569984ULL),((void*)545123356416ULL),((void*)545124929280ULL),value1);
stats[2123]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122566144ULL),((void*)545125715712ULL),value1);
stats[2124]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545124929280ULL),((void*)545124142848ULL),((void*)545125715712ULL),((void*)545122566144ULL),((void*)545122563072ULL),value1);
stats[2125]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545125715712ULL),((void*)545124929280ULL),value1);
stats[2126]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545125715712ULL),((void*)545122553856ULL));
stats[2127]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002126;}
stats[2128]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002127;}
{struct Submit submit={5,6000,0,3,0,0,18446743525984446464ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002127;stats[0]++;stats[1]+=3;}
stats[2129]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,131072UL))return 2002128;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154220544ULL),131072UL);
stats[2130]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545125715712ULL),((void*)545139855360ULL),((void*)545122553856ULL),((void*)548072656896ULL));
stats[2131]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545125846784ULL),((void*)545125715712ULL),value1);
stats[2132]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545125715712ULL),((void*)545125846784ULL),((void*)545122154496ULL),((void*)545122149632ULL));
stats[2133]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545125715712ULL),value1);
stats[2134]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545154023424ULL),((void*)545122154496ULL),((void*)545122553856ULL));
stats[2135]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002134;}
stats[2136]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002135;}
{struct Submit submit={5,6000,0,3,0,0,18446743525984448512ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002135;stats[0]++;stats[1]+=3;}
stats[2137]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154089472ULL,786432UL))return 2002136;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139921408ULL),((void*)545154089472ULL),786432UL);
stats[2138]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545125715712ULL),((void*)545139921408ULL),((void*)545122553856ULL),((void*)548072648704ULL));
stats[2139]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122553856ULL),((void*)545125715712ULL),value1);
stats[2140]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545122569984ULL),((void*)545124929280ULL),((void*)545125715712ULL),((void*)545122553856ULL),((void*)545122566912ULL),((void*)545122566656ULL),value1);
stats[2141]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545123356416ULL),((void*)545122569984ULL),value1);
stats[2142]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545122553856ULL),((void*)545123356416ULL),value1);
stats[2143]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122136064ULL),value1);
stats[2144]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545122136320ULL),value0,value1);
stats[2145]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545126992128ULL),value1);
stats[2146]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545124142848ULL),((void*)545122553856ULL),((void*)545122537728ULL),((void*)545122136064ULL));
stats[2147]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545124142848ULL),((void*)545122537728ULL));
stats[2148]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002147;}
stats[2149]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002148;}
{struct Submit submit={5,6000,0,3,0,0,18446743525984450560ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002148;stats[0]++;stats[1]+=3;}
stats[2150]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,1048576UL))return 2002149;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140052480ULL),((void*)545154220544ULL),1048576UL);
stats[2151]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545124142848ULL),((void*)545140052480ULL),((void*)545122537728ULL),((void*)548072615936ULL));
stats[2152]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545138487296ULL)(((void*)545122136576ULL),((void*)545124142848ULL),value1);
stats[2153]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138483200ULL)(((void*)545125191424ULL),((void*)545124142848ULL),((void*)545122136576ULL),((void*)545122550016ULL),value1);
stats[2154]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545124142848ULL),((void*)545125191424ULL),((void*)545930379264ULL),value1,value0);
stats[2155]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545125191424ULL),((void*)545124142848ULL),((void*)545963409408ULL),((void*)545122136320ULL),((void*)545122136064ULL));
stats[2156]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545124142848ULL),((void*)545125191424ULL),value1);
stats[2157]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545154023424ULL),((void*)545124142848ULL),((void*)545122550016ULL));
stats[2158]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002157;}
stats[2159]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002158;}
{struct Submit submit={5,6000,0,3,0,0,18446743525984452608ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002158;stats[0]++;stats[1]+=3;}
stats[2160]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154286080ULL,786432UL))return 2002159;
stats[2161]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545122553856ULL),((void*)545154286080ULL),((void*)545122550016ULL),((void*)548072607744ULL));
stats[2162]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122550016ULL),((void*)545122553856ULL),value1);
stats[2163]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545124142848ULL),((void*)545123356416ULL),((void*)545122553856ULL),((void*)545122550016ULL),((void*)545122543872ULL),value1);
stats[2164]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545122553856ULL),((void*)545124142848ULL),value1);
stats[2165]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545123340288ULL),((void*)545122553856ULL),((void*)545122540800ULL),((void*)545122136064ULL));
stats[2166]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545154023424ULL),((void*)545123340288ULL),((void*)545122550016ULL));
stats[2167]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002166;}
stats[2168]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002167;}
{struct Submit submit={5,6000,0,6,0,0,18446743525984454656ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002167;stats[0]++;stats[1]+=6;}
stats[2169]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002168;}
{struct Submit submit={5,6000,0,6,0,0,18446743525984456704ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002168;stats[0]++;stats[1]+=6;}
stats[2170]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,6291456UL))return 2002169;
stats[2171]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545160512000ULL,6291456UL))return 2002170;
stats[2172]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545166803456ULL),((void*)545154220544ULL),((void*)545160512000ULL),((void*)545122550016ULL),((void*)548110761984ULL),((void*)545122149888ULL),((void*)545122537728ULL));
stats[2173]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002172;}
stats[2174]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545122550016ULL),((void*)545122537728ULL));
stats[2175]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545122550272ULL),((void*)545122537728ULL));
stats[2176]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545122539264ULL),((void*)545122537728ULL));
stats[2177]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545122539520ULL),((void*)545122537728ULL));
stats[2178]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545122539776ULL),((void*)545122537728ULL));
stats[2179]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545166803456ULL)[r];unsigned b=((const unsigned*)545166803456ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002178;}
{struct Submit submit={5,6000,0,3,0,0,18446743525984458752ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002178;stats[0]++;stats[1]+=3;}
stats[2180]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167065856ULL)[r];unsigned b=((const unsigned*)545167065856ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002179;}
{struct Submit submit={5,6000,0,3,0,0,18446743525984460800ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002179;stats[0]++;stats[1]+=3;}
stats[2181]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167328256ULL)[r];unsigned b=((const unsigned*)545167328256ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002180;}
{struct Submit submit={5,6000,0,3,0,0,18446743525984462848ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002180;stats[0]++;stats[1]+=3;}
stats[2182]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167590656ULL)[r];unsigned b=((const unsigned*)545167590656ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002181;}
{struct Submit submit={5,6000,0,3,0,0,18446743525984464896ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002181;stats[0]++;stats[1]+=3;}
stats[2183]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167853056ULL)[r];unsigned b=((const unsigned*)545167853056ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002182;}
{struct Submit submit={5,6000,0,3,0,0,18446743525984466944ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002182;stats[0]++;stats[1]+=3;}
stats[2184]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545168115456ULL)[r];unsigned b=((const unsigned*)545168115456ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002183;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343816704ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002183;stats[0]++;stats[1]+=3;}
stats[2185]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154023424ULL,393216UL))return 2002184;
stats[2186]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154416640ULL,393216UL))return 2002185;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140248576ULL),((void*)545154416640ULL),393216UL);
stats[2187]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154809856ULL,393216UL))return 2002186;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140641792ULL),((void*)545154809856ULL),393216UL);
stats[2188]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155203072ULL,393216UL))return 2002187;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141035008ULL),((void*)545155203072ULL),393216UL);
stats[2189]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155596288ULL,393216UL))return 2002188;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141428224ULL),((void*)545155596288ULL),393216UL);
stats[2190]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155989504ULL,393216UL))return 2002189;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141821440ULL),((void*)545155989504ULL),393216UL);
stats[2191]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545122553856ULL),((void*)545154023424ULL),((void*)545140248576ULL),((void*)545122537728ULL),((void*)545122550016ULL),((void*)548072640512ULL));
stats[2192]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545123340288ULL),((void*)545140641792ULL),((void*)545141035008ULL),((void*)545122550272ULL),((void*)545122539264ULL),((void*)548072632320ULL));
stats[2193]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545124929280ULL),((void*)545141428224ULL),((void*)545141821440ULL),((void*)545122539520ULL),((void*)545122539776ULL),((void*)548072624128ULL));
stats[2194]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138397184ULL)(((void*)545125715712ULL),((void*)545122553856ULL),((void*)545123340288ULL),((void*)545124929280ULL),value1);
stats[2195]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122550016ULL),((void*)545125715712ULL),value1);
stats[2196]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545124929280ULL),((void*)545124142848ULL),((void*)545125715712ULL),((void*)545122550016ULL),((void*)545122546944ULL),value1);
stats[2197]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545125715712ULL),((void*)545124929280ULL),value1);
stats[2198]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545125715712ULL),((void*)545122537728ULL));
stats[2199]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002198;}
stats[2200]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002199;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343818752ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002199;stats[0]++;stats[1]+=3;}
stats[2201]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,131072UL))return 2002200;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154220544ULL),131072UL);
stats[2202]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545125715712ULL),((void*)545139855360ULL),((void*)545122537728ULL),((void*)548072603648ULL));
stats[2203]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545125846784ULL),((void*)545125715712ULL),value1);
stats[2204]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545125715712ULL),((void*)545125846784ULL),((void*)545122154496ULL),((void*)545122150144ULL));
stats[2205]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545125715712ULL),value1);
stats[2206]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545154023424ULL),((void*)545122154496ULL),((void*)545122537728ULL));
stats[2207]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002206;}
stats[2208]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002207;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343820800ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002207;stats[0]++;stats[1]+=3;}
stats[2209]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154089472ULL,786432UL))return 2002208;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139921408ULL),((void*)545154089472ULL),786432UL);
stats[2210]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545125715712ULL),((void*)545139921408ULL),((void*)545122537728ULL),((void*)548072595456ULL));
stats[2211]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122537728ULL),((void*)545125715712ULL),value1);
stats[2212]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545122553856ULL),((void*)545124929280ULL),((void*)545125715712ULL),((void*)545122537728ULL),((void*)545122550784ULL),((void*)545122550528ULL),value1);
stats[2213]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545123340288ULL),((void*)545122553856ULL),value1);
stats[2214]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545122537728ULL),((void*)545123340288ULL),value1);
stats[2215]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122136064ULL),value1);
stats[2216]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545122136320ULL),value0,value1);
stats[2217]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545127123200ULL),value1);
stats[2218]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545124126720ULL),((void*)545122537728ULL),((void*)545122521600ULL),((void*)545122136064ULL));
stats[2219]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545124126720ULL),((void*)545122521600ULL));
stats[2220]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002219;}
stats[2221]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002220;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343822848ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002220;stats[0]++;stats[1]+=3;}
stats[2222]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,1048576UL))return 2002221;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140052480ULL),((void*)545154220544ULL),1048576UL);
stats[2223]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545124126720ULL),((void*)545140052480ULL),((void*)545122521600ULL),((void*)548072562688ULL));
stats[2224]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545138487296ULL)(((void*)545122136576ULL),((void*)545124126720ULL),value1);
stats[2225]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138483200ULL)(((void*)545125175296ULL),((void*)545124126720ULL),((void*)545122136576ULL),((void*)545122533888ULL),value1);
stats[2226]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545124126720ULL),((void*)545125175296ULL),((void*)545930379264ULL),value1,value0);
stats[2227]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545125175296ULL),((void*)545124126720ULL),((void*)545963409408ULL),((void*)545122136320ULL),((void*)545122136064ULL));
stats[2228]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545124126720ULL),((void*)545125175296ULL),value1);
stats[2229]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545154023424ULL),((void*)545124126720ULL),((void*)545122533888ULL));
stats[2230]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002229;}
stats[2231]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002230;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343824896ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002230;stats[0]++;stats[1]+=3;}
stats[2232]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154286080ULL,786432UL))return 2002231;
stats[2233]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545122537728ULL),((void*)545154286080ULL),((void*)545122533888ULL),((void*)548072554496ULL));
stats[2234]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122533888ULL),((void*)545122537728ULL),value1);
stats[2235]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545124126720ULL),((void*)545123340288ULL),((void*)545122537728ULL),((void*)545122533888ULL),((void*)545122527744ULL),value1);
stats[2236]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545122537728ULL),((void*)545124126720ULL),value1);
stats[2237]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545123324160ULL),((void*)545122537728ULL),((void*)545122524672ULL),((void*)545122136064ULL));
stats[2238]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545154023424ULL),((void*)545123324160ULL),((void*)545122533888ULL));
stats[2239]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002238;}
stats[2240]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002239;}
{struct Submit submit={5,6000,0,6,0,0,18446743527343826944ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002239;stats[0]++;stats[1]+=6;}
stats[2241]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002240;}
{struct Submit submit={5,6000,0,6,0,0,18446743527343828992ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002240;stats[0]++;stats[1]+=6;}
stats[2242]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,6291456UL))return 2002241;
stats[2243]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545160512000ULL,6291456UL))return 2002242;
stats[2244]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545166803456ULL),((void*)545154220544ULL),((void*)545160512000ULL),((void*)545122533888ULL),((void*)548074745856ULL),((void*)545122150400ULL),((void*)545122521600ULL));
stats[2245]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002244;}
stats[2246]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545122533888ULL),((void*)545122521600ULL));
stats[2247]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545122534144ULL),((void*)545122521600ULL));
stats[2248]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545122523136ULL),((void*)545122521600ULL));
stats[2249]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545122523392ULL),((void*)545122521600ULL));
stats[2250]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545122523648ULL),((void*)545122521600ULL));
stats[2251]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545166803456ULL)[r];unsigned b=((const unsigned*)545166803456ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002250;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343831040ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002250;stats[0]++;stats[1]+=3;}
stats[2252]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167065856ULL)[r];unsigned b=((const unsigned*)545167065856ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002251;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343833088ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002251;stats[0]++;stats[1]+=3;}
stats[2253]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167328256ULL)[r];unsigned b=((const unsigned*)545167328256ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002252;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343835136ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002252;stats[0]++;stats[1]+=3;}
stats[2254]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167590656ULL)[r];unsigned b=((const unsigned*)545167590656ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002253;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343837184ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002253;stats[0]++;stats[1]+=3;}
stats[2255]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167853056ULL)[r];unsigned b=((const unsigned*)545167853056ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002254;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343839232ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002254;stats[0]++;stats[1]+=3;}
stats[2256]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545168115456ULL)[r];unsigned b=((const unsigned*)545168115456ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002255;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343841280ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002255;stats[0]++;stats[1]+=3;}
stats[2257]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154023424ULL,393216UL))return 2002256;
stats[2258]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154416640ULL,393216UL))return 2002257;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140248576ULL),((void*)545154416640ULL),393216UL);
stats[2259]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154809856ULL,393216UL))return 2002258;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140641792ULL),((void*)545154809856ULL),393216UL);
stats[2260]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155203072ULL,393216UL))return 2002259;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141035008ULL),((void*)545155203072ULL),393216UL);
stats[2261]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155596288ULL,393216UL))return 2002260;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141428224ULL),((void*)545155596288ULL),393216UL);
stats[2262]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155989504ULL,393216UL))return 2002261;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141821440ULL),((void*)545155989504ULL),393216UL);
stats[2263]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545122537728ULL),((void*)545154023424ULL),((void*)545140248576ULL),((void*)545122521600ULL),((void*)545122533888ULL),((void*)548072587264ULL));
stats[2264]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545123324160ULL),((void*)545140641792ULL),((void*)545141035008ULL),((void*)545122534144ULL),((void*)545122523136ULL),((void*)548072579072ULL));
stats[2265]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545124913152ULL),((void*)545141428224ULL),((void*)545141821440ULL),((void*)545122523392ULL),((void*)545122523648ULL),((void*)548072570880ULL));
stats[2266]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138397184ULL)(((void*)545125699584ULL),((void*)545122537728ULL),((void*)545123324160ULL),((void*)545124913152ULL),value1);
stats[2267]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122533888ULL),((void*)545125699584ULL),value1);
stats[2268]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545124913152ULL),((void*)545124126720ULL),((void*)545125699584ULL),((void*)545122533888ULL),((void*)545122530816ULL),value1);
stats[2269]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545125699584ULL),((void*)545124913152ULL),value1);
stats[2270]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545125699584ULL),((void*)545122521600ULL));
stats[2271]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002270;}
stats[2272]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002271;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343843328ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002271;stats[0]++;stats[1]+=3;}
stats[2273]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,131072UL))return 2002272;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154220544ULL),131072UL);
stats[2274]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545125699584ULL),((void*)545139855360ULL),((void*)545122521600ULL),((void*)548072550400ULL));
stats[2275]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545125830656ULL),((void*)545125699584ULL),value1);
stats[2276]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545125699584ULL),((void*)545125830656ULL),((void*)545122154496ULL),((void*)545122150656ULL));
stats[2277]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545125699584ULL),value1);
stats[2278]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545154023424ULL),((void*)545122154496ULL),((void*)545122521600ULL));
stats[2279]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002278;}
stats[2280]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002279;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343845376ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002279;stats[0]++;stats[1]+=3;}
stats[2281]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154089472ULL,786432UL))return 2002280;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139921408ULL),((void*)545154089472ULL),786432UL);
stats[2282]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545125699584ULL),((void*)545139921408ULL),((void*)545122521600ULL),((void*)548072542208ULL));
stats[2283]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122521600ULL),((void*)545125699584ULL),value1);
stats[2284]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545122537728ULL),((void*)545124913152ULL),((void*)545125699584ULL),((void*)545122521600ULL),((void*)545122534656ULL),((void*)545122534400ULL),value1);
stats[2285]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545123324160ULL),((void*)545122537728ULL),value1);
stats[2286]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545122521600ULL),((void*)545123324160ULL),value1);
stats[2287]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122136064ULL),value1);
stats[2288]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545122136320ULL),value0,value1);
stats[2289]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545127254272ULL),value1);
stats[2290]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545124110592ULL),((void*)545122521600ULL),((void*)545122505472ULL),((void*)545122136064ULL));
stats[2291]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545124110592ULL),((void*)545122505472ULL));
stats[2292]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002291;}
stats[2293]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002292;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343847424ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002292;stats[0]++;stats[1]+=3;}
stats[2294]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,1048576UL))return 2002293;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140052480ULL),((void*)545154220544ULL),1048576UL);
stats[2295]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545124110592ULL),((void*)545140052480ULL),((void*)545122505472ULL),((void*)548072509440ULL));
stats[2296]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545138487296ULL)(((void*)545122136576ULL),((void*)545124110592ULL),value1);
stats[2297]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138483200ULL)(((void*)545125159168ULL),((void*)545124110592ULL),((void*)545122136576ULL),((void*)545122517760ULL),value1);
stats[2298]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545124110592ULL),((void*)545125159168ULL),((void*)545930379264ULL),value1,value0);
stats[2299]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545125159168ULL),((void*)545124110592ULL),((void*)545963409408ULL),((void*)545122136320ULL),((void*)545122136064ULL));
stats[2300]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545124110592ULL),((void*)545125159168ULL),value1);
stats[2301]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545154023424ULL),((void*)545124110592ULL),((void*)545122517760ULL));
stats[2302]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002301;}
stats[2303]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002302;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035928576ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002302;stats[0]++;stats[1]+=3;}
stats[2304]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154286080ULL,786432UL))return 2002303;
stats[2305]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545122521600ULL),((void*)545154286080ULL),((void*)545122517760ULL),((void*)548072501248ULL));
stats[2306]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122517760ULL),((void*)545122521600ULL),value1);
stats[2307]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545124110592ULL),((void*)545123324160ULL),((void*)545122521600ULL),((void*)545122517760ULL),((void*)545122511616ULL),value1);
stats[2308]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545122521600ULL),((void*)545124110592ULL),value1);
stats[2309]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545123308032ULL),((void*)545122521600ULL),((void*)545122508544ULL),((void*)545122136064ULL));
stats[2310]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545154023424ULL),((void*)545123308032ULL),((void*)545122517760ULL));
stats[2311]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002310;}
stats[2312]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002311;}
{struct Submit submit={5,6000,0,6,0,0,18446743527035930624ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002311;stats[0]++;stats[1]+=6;}
stats[2313]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002312;}
{struct Submit submit={5,6000,0,6,0,0,18446743527035932672ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002312;stats[0]++;stats[1]+=6;}
stats[2314]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,6291456UL))return 2002313;
stats[2315]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545160512000ULL,6291456UL))return 2002314;
stats[2316]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545166803456ULL),((void*)545154220544ULL),((void*)545160512000ULL),((void*)545122517760ULL),((void*)548074647552ULL),((void*)545122150912ULL),((void*)545122505472ULL));
stats[2317]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002316;}
stats[2318]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545122517760ULL),((void*)545122505472ULL));
stats[2319]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545122518016ULL),((void*)545122505472ULL));
stats[2320]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545122507008ULL),((void*)545122505472ULL));
stats[2321]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545122507264ULL),((void*)545122505472ULL));
stats[2322]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545122507520ULL),((void*)545122505472ULL));
stats[2323]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545166803456ULL)[r];unsigned b=((const unsigned*)545166803456ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002322;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035934720ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002322;stats[0]++;stats[1]+=3;}
stats[2324]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167065856ULL)[r];unsigned b=((const unsigned*)545167065856ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002323;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035936768ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002323;stats[0]++;stats[1]+=3;}
stats[2325]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167328256ULL)[r];unsigned b=((const unsigned*)545167328256ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002324;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035938816ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002324;stats[0]++;stats[1]+=3;}
stats[2326]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167590656ULL)[r];unsigned b=((const unsigned*)545167590656ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002325;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035940864ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002325;stats[0]++;stats[1]+=3;}
stats[2327]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167853056ULL)[r];unsigned b=((const unsigned*)545167853056ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002326;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035942912ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002326;stats[0]++;stats[1]+=3;}
stats[2328]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545168115456ULL)[r];unsigned b=((const unsigned*)545168115456ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002327;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035944960ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002327;stats[0]++;stats[1]+=3;}
stats[2329]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154023424ULL,393216UL))return 2002328;
stats[2330]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154416640ULL,393216UL))return 2002329;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140248576ULL),((void*)545154416640ULL),393216UL);
stats[2331]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154809856ULL,393216UL))return 2002330;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140641792ULL),((void*)545154809856ULL),393216UL);
stats[2332]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155203072ULL,393216UL))return 2002331;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141035008ULL),((void*)545155203072ULL),393216UL);
stats[2333]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155596288ULL,393216UL))return 2002332;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141428224ULL),((void*)545155596288ULL),393216UL);
stats[2334]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155989504ULL,393216UL))return 2002333;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141821440ULL),((void*)545155989504ULL),393216UL);
stats[2335]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545122521600ULL),((void*)545154023424ULL),((void*)545140248576ULL),((void*)545122505472ULL),((void*)545122517760ULL),((void*)548072534016ULL));
stats[2336]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545123308032ULL),((void*)545140641792ULL),((void*)545141035008ULL),((void*)545122518016ULL),((void*)545122507008ULL),((void*)548072525824ULL));
stats[2337]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545124897024ULL),((void*)545141428224ULL),((void*)545141821440ULL),((void*)545122507264ULL),((void*)545122507520ULL),((void*)548072517632ULL));
stats[2338]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138397184ULL)(((void*)545125683456ULL),((void*)545122521600ULL),((void*)545123308032ULL),((void*)545124897024ULL),value1);
stats[2339]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122517760ULL),((void*)545125683456ULL),value1);
stats[2340]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545124897024ULL),((void*)545124110592ULL),((void*)545125683456ULL),((void*)545122517760ULL),((void*)545122514688ULL),value1);
stats[2341]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545125683456ULL),((void*)545124897024ULL),value1);
stats[2342]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545125683456ULL),((void*)545122505472ULL));
stats[2343]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002342;}
stats[2344]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002343;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035947008ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002343;stats[0]++;stats[1]+=3;}
stats[2345]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,131072UL))return 2002344;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154220544ULL),131072UL);
stats[2346]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545125683456ULL),((void*)545139855360ULL),((void*)545122505472ULL),((void*)548072497152ULL));
stats[2347]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545125814528ULL),((void*)545125683456ULL),value1);
stats[2348]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545125683456ULL),((void*)545125814528ULL),((void*)545122154496ULL),((void*)545122151168ULL));
stats[2349]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545125683456ULL),value1);
stats[2350]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545154023424ULL),((void*)545122154496ULL),((void*)545122505472ULL));
stats[2351]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002350;}
stats[2352]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002351;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035949056ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002351;stats[0]++;stats[1]+=3;}
stats[2353]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154089472ULL,786432UL))return 2002352;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139921408ULL),((void*)545154089472ULL),786432UL);
stats[2354]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545125683456ULL),((void*)545139921408ULL),((void*)545122505472ULL),((void*)548072488960ULL));
stats[2355]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122505472ULL),((void*)545125683456ULL),value1);
stats[2356]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545126469888ULL),((void*)545124897024ULL),((void*)545125683456ULL),((void*)545122505472ULL),((void*)545122518528ULL),((void*)545122518272ULL),value1);
stats[2357]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545122505472ULL),((void*)545126469888ULL),value1);
stats[2358]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545123291904ULL),((void*)545122505472ULL),value1);
stats[2359]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122136064ULL),value1);
stats[2360]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545122136320ULL),value0,value1);
stats[2361]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545127385344ULL),value1);
stats[2362]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545124078336ULL),((void*)545123291904ULL),((void*)545122488832ULL),((void*)545122136064ULL));
stats[2363]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545124078336ULL),((void*)545122488832ULL));
stats[2364]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002363;}
stats[2365]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002364;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035951104ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002364;stats[0]++;stats[1]+=3;}
stats[2366]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,2097152UL))return 2002365;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140052480ULL),((void*)545154220544ULL),2097152UL);
stats[2367]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232273408ULL)(((void*)545123291904ULL),((void*)545140052480ULL),((void*)545122488832ULL),((void*)548072435712ULL));
stats[2368]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545138049024ULL)(((void*)545122136576ULL),((void*)545123291904ULL),value1);
stats[2369]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138044928ULL)(((void*)545125389056ULL),((void*)545123291904ULL),((void*)545122136576ULL),((void*)545122501120ULL),value1);
stats[2370]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139306496ULL)(((void*)545123291904ULL),((void*)545125389056ULL),((void*)545546043392ULL),value1,value0);
stats[2371]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139290112ULL)(((void*)545125389056ULL),((void*)545123291904ULL),((void*)545962360832ULL),((void*)545122136320ULL),((void*)545122136064ULL));
stats[2372]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139286016ULL)(((void*)545123291904ULL),((void*)545125389056ULL),value1);
stats[2373]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139281920ULL)(((void*)545124340480ULL),((void*)545125389056ULL),value1);
stats[2374]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545154023424ULL),((void*)545123291904ULL),((void*)545122501120ULL));
stats[2375]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545154285824ULL),((void*)545124340480ULL),((void*)545122501376ULL));
stats[2376]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002375;}
stats[2377]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,262400ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002376;}
stats[2378]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002377;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035953152ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002377;stats[0]++;stats[1]+=3;}
stats[2379]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545154285824ULL)[r];unsigned b=((const unsigned*)545154285824ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002378;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035955200ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002378;stats[0]++;stats[1]+=3;}
stats[2380]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154548224ULL,393216UL))return 2002379;
stats[2381]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154941440ULL,393216UL))return 2002380;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154941440ULL),393216UL);
stats[2382]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545123291904ULL),((void*)545154548224ULL),((void*)545139855360ULL),((void*)545122501120ULL),((void*)545122501376ULL),((void*)548072427520ULL));
stats[2383]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122501120ULL),((void*)545123291904ULL),value1);
stats[2384]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545124078336ULL),((void*)545122505472ULL),((void*)545123291904ULL),((void*)545122501120ULL),((void*)545122494976ULL),value1);
stats[2385]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545122505472ULL),((void*)545124078336ULL),value1);
stats[2386]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545123291904ULL),((void*)545122505472ULL),((void*)545122491904ULL),((void*)545122136064ULL));
stats[2387]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545154023424ULL),((void*)545123291904ULL),((void*)545122501120ULL));
stats[2388]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002387;}
stats[2389]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002388;}
{struct Submit submit={5,6000,0,6,0,0,18446743527035957248ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002388;stats[0]++;stats[1]+=6;}
stats[2390]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002389;}
{struct Submit submit={5,6000,0,6,0,0,18446743527035959296ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002389;stats[0]++;stats[1]+=6;}
stats[2391]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,6291456UL))return 2002390;
stats[2392]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545160512000ULL,6291456UL))return 2002391;
stats[2393]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545166803456ULL),((void*)545154220544ULL),((void*)545160512000ULL),((void*)545122501120ULL),((void*)548074549248ULL),((void*)545122151424ULL),((void*)545122488832ULL));
stats[2394]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002393;}
stats[2395]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545122501120ULL),((void*)545122488832ULL));
stats[2396]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545122501376ULL),((void*)545122488832ULL));
stats[2397]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545122501632ULL),((void*)545122488832ULL));
stats[2398]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545122501888ULL),((void*)545122488832ULL));
stats[2399]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545122490368ULL),((void*)545122488832ULL));
stats[2400]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545166803456ULL)[r];unsigned b=((const unsigned*)545166803456ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002399;}
{struct Submit submit={5,6000,0,3,0,0,18446743524723720192ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002399;stats[0]++;stats[1]+=3;}
stats[2401]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167065856ULL)[r];unsigned b=((const unsigned*)545167065856ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002400;}
{struct Submit submit={5,6000,0,3,0,0,18446743524723722240ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002400;stats[0]++;stats[1]+=3;}
stats[2402]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167328256ULL)[r];unsigned b=((const unsigned*)545167328256ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002401;}
{struct Submit submit={5,6000,0,3,0,0,18446743524723724288ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002401;stats[0]++;stats[1]+=3;}
stats[2403]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167590656ULL)[r];unsigned b=((const unsigned*)545167590656ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002402;}
{struct Submit submit={5,6000,0,3,0,0,18446743524723726336ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002402;stats[0]++;stats[1]+=3;}
stats[2404]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167853056ULL)[r];unsigned b=((const unsigned*)545167853056ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002403;}
{struct Submit submit={5,6000,0,3,0,0,18446743524723728384ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002403;stats[0]++;stats[1]+=3;}
stats[2405]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545168115456ULL)[r];unsigned b=((const unsigned*)545168115456ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002404;}
{struct Submit submit={5,6000,0,3,0,0,18446743524723730432ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002404;stats[0]++;stats[1]+=3;}
stats[2406]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154023424ULL,393216UL))return 2002405;
stats[2407]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154416640ULL,393216UL))return 2002406;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140248576ULL),((void*)545154416640ULL),393216UL);
stats[2408]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154809856ULL,393216UL))return 2002407;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140641792ULL),((void*)545154809856ULL),393216UL);
stats[2409]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155203072ULL,393216UL))return 2002408;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141035008ULL),((void*)545155203072ULL),393216UL);
stats[2410]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155596288ULL,393216UL))return 2002409;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141428224ULL),((void*)545155596288ULL),393216UL);
stats[2411]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155989504ULL,393216UL))return 2002410;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141821440ULL),((void*)545155989504ULL),393216UL);
stats[2412]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545122505472ULL),((void*)545154023424ULL),((void*)545140248576ULL),((void*)545122488832ULL),((void*)545122501120ULL),((void*)548072480768ULL));
stats[2413]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545123291904ULL),((void*)545140641792ULL),((void*)545141035008ULL),((void*)545122501376ULL),((void*)545122501632ULL),((void*)548072472576ULL));
stats[2414]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545124864768ULL),((void*)545141428224ULL),((void*)545141821440ULL),((void*)545122501888ULL),((void*)545122490368ULL),((void*)548072452096ULL));
stats[2415]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138397184ULL)(((void*)545125651200ULL),((void*)545122505472ULL),((void*)545123291904ULL),((void*)545124864768ULL),value1);
stats[2416]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122501120ULL),((void*)545125651200ULL),value1);
stats[2417]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545124864768ULL),((void*)545124078336ULL),((void*)545125651200ULL),((void*)545122501120ULL),((void*)545122498048ULL),value1);
stats[2418]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545125651200ULL),((void*)545124864768ULL),value1);
stats[2419]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545125651200ULL),((void*)545122488832ULL));
stats[2420]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002419;}
stats[2421]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002420;}
{struct Submit submit={5,6000,0,3,0,0,18446743524723732480ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002420;stats[0]++;stats[1]+=3;}
stats[2422]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,131072UL))return 2002421;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154220544ULL),131072UL);
stats[2423]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545125651200ULL),((void*)545139855360ULL),((void*)545122488832ULL),((void*)548072468480ULL));
stats[2424]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545125782272ULL),((void*)545125651200ULL),value1);
stats[2425]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545125651200ULL),((void*)545125782272ULL),((void*)545122154496ULL),((void*)545122151680ULL));
stats[2426]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545125651200ULL),value1);
stats[2427]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545154023424ULL),((void*)545122154496ULL),((void*)545122488832ULL));
stats[2428]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002427;}
stats[2429]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002428;}
{struct Submit submit={5,6000,0,3,0,0,18446743524723734528ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002428;stats[0]++;stats[1]+=3;}
stats[2430]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154089472ULL,786432UL))return 2002429;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139921408ULL),((void*)545154089472ULL),786432UL);
stats[2431]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545125651200ULL),((void*)545139921408ULL),((void*)545122488832ULL),((void*)548072419328ULL));
stats[2432]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122488832ULL),((void*)545125651200ULL),value1);
stats[2433]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545126437632ULL),((void*)545124864768ULL),((void*)545125651200ULL),((void*)545122488832ULL),((void*)545122502400ULL),((void*)545122502144ULL),value1);
stats[2434]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545122488832ULL),((void*)545126437632ULL),value1);
stats[2435]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545123275264ULL),((void*)545122488832ULL),value1);
stats[2436]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122136064ULL),value1);
stats[2437]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545122136320ULL),value0,value1);
stats[2438]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545127516416ULL),value1);
stats[2439]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545124061696ULL),((void*)545123275264ULL),((void*)545122472704ULL),((void*)545122136064ULL));
stats[2440]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545124061696ULL),((void*)545122472704ULL));
stats[2441]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002440;}
stats[2442]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002441;}
{struct Submit submit={5,6000,0,3,0,0,18446743524723736576ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002441;stats[0]++;stats[1]+=3;}
stats[2443]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,1048576UL))return 2002442;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140052480ULL),((void*)545154220544ULL),1048576UL);
stats[2444]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545123275264ULL),((void*)545140052480ULL),((void*)545122472704ULL),((void*)548072386560ULL));
stats[2445]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545138487296ULL)(((void*)545122136576ULL),((void*)545123275264ULL),value1);
stats[2446]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138483200ULL)(((void*)545124323840ULL),((void*)545123275264ULL),((void*)545122136576ULL),((void*)545122484992ULL),value1);
stats[2447]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545123275264ULL),((void*)545124323840ULL),((void*)545930379264ULL),value1,value0);
stats[2448]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545124323840ULL),((void*)545123275264ULL),((void*)545963409408ULL),((void*)545122136320ULL),((void*)545122136064ULL));
stats[2449]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545123275264ULL),((void*)545124323840ULL),value1);
stats[2450]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545154023424ULL),((void*)545123275264ULL),((void*)545122484992ULL));
stats[2451]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002450;}
stats[2452]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002451;}
{struct Submit submit={5,6000,0,3,0,0,18446743524723738624ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002451;stats[0]++;stats[1]+=3;}
stats[2453]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154286080ULL,786432UL))return 2002452;
stats[2454]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545123275264ULL),((void*)545154286080ULL),((void*)545122484992ULL),((void*)548072378368ULL));
stats[2455]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122484992ULL),((void*)545123275264ULL),value1);
stats[2456]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545124061696ULL),((void*)545122488832ULL),((void*)545123275264ULL),((void*)545122484992ULL),((void*)545122478848ULL),value1);
stats[2457]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545122488832ULL),((void*)545124061696ULL),value1);
stats[2458]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545123275264ULL),((void*)545122488832ULL),((void*)545122475776ULL),((void*)545122136064ULL));
stats[2459]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545154023424ULL),((void*)545123275264ULL),((void*)545122484992ULL));
stats[2460]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002459;}
stats[2461]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002460;}
{struct Submit submit={5,6000,0,6,0,0,18446743524723740672ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002460;stats[0]++;stats[1]+=6;}
stats[2462]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002461;}
{struct Submit submit={5,6000,0,6,0,0,18446743524723742720ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002461;stats[0]++;stats[1]+=6;}
stats[2463]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,6291456UL))return 2002462;
stats[2464]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545160512000ULL,6291456UL))return 2002463;
stats[2465]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545166803456ULL),((void*)545154220544ULL),((void*)545160512000ULL),((void*)545122484992ULL),((void*)548074450944ULL),((void*)545122151936ULL),((void*)545122472704ULL));
stats[2466]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002465;}
stats[2467]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545122484992ULL),((void*)545122472704ULL));
stats[2468]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545122485248ULL),((void*)545122472704ULL));
stats[2469]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545122474240ULL),((void*)545122472704ULL));
stats[2470]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545122474496ULL),((void*)545122472704ULL));
stats[2471]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545122474752ULL),((void*)545122472704ULL));
stats[2472]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545166803456ULL)[r];unsigned b=((const unsigned*)545166803456ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002471;}
{struct Submit submit={5,6000,0,3,0,0,18446743524723744768ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002471;stats[0]++;stats[1]+=3;}
stats[2473]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167065856ULL)[r];unsigned b=((const unsigned*)545167065856ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002472;}
{struct Submit submit={5,6000,0,3,0,0,18446743524723746816ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002472;stats[0]++;stats[1]+=3;}
stats[2474]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167328256ULL)[r];unsigned b=((const unsigned*)545167328256ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002473;}
{struct Submit submit={5,6000,0,3,0,0,18446743524723748864ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002473;stats[0]++;stats[1]+=3;}
stats[2475]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167590656ULL)[r];unsigned b=((const unsigned*)545167590656ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002474;}
{struct Submit submit={5,6000,0,3,0,0,18446743524723750912ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002474;stats[0]++;stats[1]+=3;}
stats[2476]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167853056ULL)[r];unsigned b=((const unsigned*)545167853056ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002475;}
{struct Submit submit={5,6000,0,3,0,0,18446743524558241792ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002475;stats[0]++;stats[1]+=3;}
stats[2477]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545168115456ULL)[r];unsigned b=((const unsigned*)545168115456ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002476;}
{struct Submit submit={5,6000,0,3,0,0,18446743524558243840ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002476;stats[0]++;stats[1]+=3;}
stats[2478]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154023424ULL,393216UL))return 2002477;
stats[2479]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154416640ULL,393216UL))return 2002478;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140248576ULL),((void*)545154416640ULL),393216UL);
stats[2480]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154809856ULL,393216UL))return 2002479;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140641792ULL),((void*)545154809856ULL),393216UL);
stats[2481]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155203072ULL,393216UL))return 2002480;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141035008ULL),((void*)545155203072ULL),393216UL);
stats[2482]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155596288ULL,393216UL))return 2002481;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141428224ULL),((void*)545155596288ULL),393216UL);
stats[2483]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155989504ULL,393216UL))return 2002482;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141821440ULL),((void*)545155989504ULL),393216UL);
stats[2484]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545122488832ULL),((void*)545154023424ULL),((void*)545140248576ULL),((void*)545122472704ULL),((void*)545122484992ULL),((void*)548072411136ULL));
stats[2485]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545123275264ULL),((void*)545140641792ULL),((void*)545141035008ULL),((void*)545122485248ULL),((void*)545122474240ULL),((void*)548072402944ULL));
stats[2486]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545124848128ULL),((void*)545141428224ULL),((void*)545141821440ULL),((void*)545122474496ULL),((void*)545122474752ULL),((void*)548072394752ULL));
stats[2487]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138397184ULL)(((void*)545125634560ULL),((void*)545122488832ULL),((void*)545123275264ULL),((void*)545124848128ULL),value1);
stats[2488]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122484992ULL),((void*)545125634560ULL),value1);
stats[2489]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545124848128ULL),((void*)545124061696ULL),((void*)545125634560ULL),((void*)545122484992ULL),((void*)545122481920ULL),value1);
stats[2490]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545125634560ULL),((void*)545124848128ULL),value1);
stats[2491]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545125634560ULL),((void*)545122472704ULL));
stats[2492]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002491;}
stats[2493]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002492;}
{struct Submit submit={5,6000,0,3,0,0,18446743524558245888ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002492;stats[0]++;stats[1]+=3;}
stats[2494]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,131072UL))return 2002493;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154220544ULL),131072UL);
stats[2495]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545125634560ULL),((void*)545139855360ULL),((void*)545122472704ULL),((void*)548072374272ULL));
stats[2496]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545125765632ULL),((void*)545125634560ULL),value1);
stats[2497]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545125634560ULL),((void*)545125765632ULL),((void*)545122154496ULL),((void*)545122152192ULL));
stats[2498]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545125634560ULL),value1);
stats[2499]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545154023424ULL),((void*)545122154496ULL),((void*)545122472704ULL));
stats[2500]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002499;}
stats[2501]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002500;}
{struct Submit submit={5,6000,0,3,0,0,18446743524558247936ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002500;stats[0]++;stats[1]+=3;}
stats[2502]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154089472ULL,786432UL))return 2002501;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139921408ULL),((void*)545154089472ULL),786432UL);
stats[2503]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545125634560ULL),((void*)545139921408ULL),((void*)545122472704ULL),((void*)548072366080ULL));
stats[2504]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122472704ULL),((void*)545125634560ULL),value1);
stats[2505]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545126420992ULL),((void*)545124848128ULL),((void*)545125634560ULL),((void*)545122472704ULL),((void*)545122485760ULL),((void*)545122485504ULL),value1);
stats[2506]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545122472704ULL),((void*)545126420992ULL),value1);
stats[2507]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545123259136ULL),((void*)545122472704ULL),value1);
stats[2508]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122136064ULL),value1);
stats[2509]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545122136320ULL),value0,value1);
stats[2510]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545127647488ULL),value1);
stats[2511]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545124045568ULL),((void*)545123259136ULL),((void*)545122456576ULL),((void*)545122136064ULL));
stats[2512]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545124045568ULL),((void*)545122456576ULL));
stats[2513]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002512;}
stats[2514]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002513;}
{struct Submit submit={5,6000,0,3,0,0,18446743524558249984ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002513;stats[0]++;stats[1]+=3;}
stats[2515]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,1048576UL))return 2002514;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140052480ULL),((void*)545154220544ULL),1048576UL);
stats[2516]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545123259136ULL),((void*)545140052480ULL),((void*)545122456576ULL),((void*)548072333312ULL));
stats[2517]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545138487296ULL)(((void*)545122136576ULL),((void*)545123259136ULL),value1);
stats[2518]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138483200ULL)(((void*)545124307712ULL),((void*)545123259136ULL),((void*)545122136576ULL),((void*)545122468864ULL),value1);
stats[2519]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545123259136ULL),((void*)545124307712ULL),((void*)545930379264ULL),value1,value0);
stats[2520]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545124307712ULL),((void*)545123259136ULL),((void*)545963409408ULL),((void*)545122136320ULL),((void*)545122136064ULL));
stats[2521]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545123259136ULL),((void*)545124307712ULL),value1);
stats[2522]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545154023424ULL),((void*)545123259136ULL),((void*)545122468864ULL));
stats[2523]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002522;}
stats[2524]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002523;}
{struct Submit submit={5,6000,0,3,0,0,18446743524558252032ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002523;stats[0]++;stats[1]+=3;}
stats[2525]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154286080ULL,786432UL))return 2002524;
stats[2526]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545123259136ULL),((void*)545154286080ULL),((void*)545122468864ULL),((void*)548072325120ULL));
stats[2527]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122468864ULL),((void*)545123259136ULL),value1);
stats[2528]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545124045568ULL),((void*)545122472704ULL),((void*)545123259136ULL),((void*)545122468864ULL),((void*)545122462720ULL),value1);
stats[2529]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545122472704ULL),((void*)545124045568ULL),value1);
stats[2530]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545123259136ULL),((void*)545122472704ULL),((void*)545122459648ULL),((void*)545122136064ULL));
stats[2531]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545154023424ULL),((void*)545123259136ULL),((void*)545122468864ULL));
stats[2532]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002531;}
stats[2533]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002532;}
{struct Submit submit={5,6000,0,6,0,0,18446743524558254080ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002532;stats[0]++;stats[1]+=6;}
stats[2534]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002533;}
{struct Submit submit={5,6000,0,6,0,0,18446743524558256128ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002533;stats[0]++;stats[1]+=6;}
stats[2535]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,6291456UL))return 2002534;
stats[2536]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545160512000ULL,6291456UL))return 2002535;
stats[2537]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545166803456ULL),((void*)545154220544ULL),((void*)545160512000ULL),((void*)545122468864ULL),((void*)548074352640ULL),((void*)545122152448ULL),((void*)545122456576ULL));
stats[2538]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002537;}
stats[2539]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545122468864ULL),((void*)545122456576ULL));
stats[2540]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545122469120ULL),((void*)545122456576ULL));
stats[2541]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545122458112ULL),((void*)545122456576ULL));
stats[2542]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545122458368ULL),((void*)545122456576ULL));
stats[2543]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545122458624ULL),((void*)545122456576ULL));
stats[2544]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545166803456ULL)[r];unsigned b=((const unsigned*)545166803456ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002543;}
{struct Submit submit={5,6000,0,3,0,0,18446743524558258176ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002543;stats[0]++;stats[1]+=3;}
stats[2545]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167065856ULL)[r];unsigned b=((const unsigned*)545167065856ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002544;}
{struct Submit submit={5,6000,0,3,0,0,18446743524558260224ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002544;stats[0]++;stats[1]+=3;}
stats[2546]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167328256ULL)[r];unsigned b=((const unsigned*)545167328256ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002545;}
{struct Submit submit={5,6000,0,3,0,0,18446743524558262272ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002545;stats[0]++;stats[1]+=3;}
stats[2547]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167590656ULL)[r];unsigned b=((const unsigned*)545167590656ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002546;}
{struct Submit submit={5,6000,0,3,0,0,18446743524558264320ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002546;stats[0]++;stats[1]+=3;}
stats[2548]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167853056ULL)[r];unsigned b=((const unsigned*)545167853056ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002547;}
{struct Submit submit={5,6000,0,3,0,0,18446743524558266368ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002547;stats[0]++;stats[1]+=3;}
stats[2549]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545168115456ULL)[r];unsigned b=((const unsigned*)545168115456ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002548;}
{struct Submit submit={5,6000,0,3,0,0,18446743524558268416ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002548;stats[0]++;stats[1]+=3;}
stats[2550]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154023424ULL,393216UL))return 2002549;
stats[2551]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154416640ULL,393216UL))return 2002550;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140248576ULL),((void*)545154416640ULL),393216UL);
stats[2552]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154809856ULL,393216UL))return 2002551;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140641792ULL),((void*)545154809856ULL),393216UL);
stats[2553]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155203072ULL,393216UL))return 2002552;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141035008ULL),((void*)545155203072ULL),393216UL);
stats[2554]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155596288ULL,393216UL))return 2002553;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141428224ULL),((void*)545155596288ULL),393216UL);
stats[2555]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155989504ULL,393216UL))return 2002554;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141821440ULL),((void*)545155989504ULL),393216UL);
stats[2556]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545122472704ULL),((void*)545154023424ULL),((void*)545140248576ULL),((void*)545122456576ULL),((void*)545122468864ULL),((void*)548072357888ULL));
stats[2557]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545123259136ULL),((void*)545140641792ULL),((void*)545141035008ULL),((void*)545122469120ULL),((void*)545122458112ULL),((void*)548072349696ULL));
stats[2558]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545124832000ULL),((void*)545141428224ULL),((void*)545141821440ULL),((void*)545122458368ULL),((void*)545122458624ULL),((void*)548072341504ULL));
stats[2559]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138397184ULL)(((void*)545125618432ULL),((void*)545122472704ULL),((void*)545123259136ULL),((void*)545124832000ULL),value1);
stats[2560]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122468864ULL),((void*)545125618432ULL),value1);
stats[2561]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545124832000ULL),((void*)545124045568ULL),((void*)545125618432ULL),((void*)545122468864ULL),((void*)545122465792ULL),value1);
stats[2562]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545125618432ULL),((void*)545124832000ULL),value1);
stats[2563]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545125618432ULL),((void*)545122456576ULL));
stats[2564]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002563;}
stats[2565]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002564;}
{struct Submit submit={5,6000,0,3,0,0,18446743524558270464ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002564;stats[0]++;stats[1]+=3;}
stats[2566]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,131072UL))return 2002565;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154220544ULL),131072UL);
stats[2567]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545125618432ULL),((void*)545139855360ULL),((void*)545122456576ULL),((void*)548072321024ULL));
stats[2568]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545125749504ULL),((void*)545125618432ULL),value1);
stats[2569]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545125618432ULL),((void*)545125749504ULL),((void*)545122154496ULL),((void*)545122152704ULL));
stats[2570]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545125618432ULL),value1);
stats[2571]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545154023424ULL),((void*)545122154496ULL),((void*)545122456576ULL));
stats[2572]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002571;}
stats[2573]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002572;}
{struct Submit submit={5,6000,0,3,0,0,18446743524558272512ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002572;stats[0]++;stats[1]+=3;}
stats[2574]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154089472ULL,786432UL))return 2002573;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139921408ULL),((void*)545154089472ULL),786432UL);
stats[2575]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545125618432ULL),((void*)545139921408ULL),((void*)545122456576ULL),((void*)548072312832ULL));
stats[2576]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122456576ULL),((void*)545125618432ULL),value1);
stats[2577]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545126404864ULL),((void*)545124832000ULL),((void*)545125618432ULL),((void*)545122456576ULL),((void*)545122469632ULL),((void*)545122469376ULL),value1);
stats[2578]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545122456576ULL),((void*)545126404864ULL),value1);
stats[2579]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545123243008ULL),((void*)545122456576ULL),value1);
stats[2580]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122136064ULL),value1);
stats[2581]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545122136320ULL),value0,value1);
stats[2582]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545127778560ULL),value1);
stats[2583]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545124029440ULL),((void*)545123243008ULL),((void*)545122440448ULL),((void*)545122136064ULL));
stats[2584]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545124029440ULL),((void*)545122440448ULL));
stats[2585]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002584;}
stats[2586]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002585;}
{struct Submit submit={5,6000,0,3,0,0,18446743524328177664ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002585;stats[0]++;stats[1]+=3;}
stats[2587]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,1048576UL))return 2002586;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140052480ULL),((void*)545154220544ULL),1048576UL);
stats[2588]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545123243008ULL),((void*)545140052480ULL),((void*)545122440448ULL),((void*)548072280064ULL));
stats[2589]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545138487296ULL)(((void*)545122136576ULL),((void*)545123243008ULL),value1);
stats[2590]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138483200ULL)(((void*)545124291584ULL),((void*)545123243008ULL),((void*)545122136576ULL),((void*)545122452736ULL),value1);
stats[2591]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545123243008ULL),((void*)545124291584ULL),((void*)545930379264ULL),value1,value0);
stats[2592]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545124291584ULL),((void*)545123243008ULL),((void*)545963409408ULL),((void*)545122136320ULL),((void*)545122136064ULL));
stats[2593]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545123243008ULL),((void*)545124291584ULL),value1);
stats[2594]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545154023424ULL),((void*)545123243008ULL),((void*)545122452736ULL));
stats[2595]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002594;}
stats[2596]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002595;}
{struct Submit submit={5,6000,0,3,0,0,18446743524328179712ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002595;stats[0]++;stats[1]+=3;}
stats[2597]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154286080ULL,786432UL))return 2002596;
stats[2598]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545123243008ULL),((void*)545154286080ULL),((void*)545122452736ULL),((void*)548072271872ULL));
stats[2599]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122452736ULL),((void*)545123243008ULL),value1);
stats[2600]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545124029440ULL),((void*)545122456576ULL),((void*)545123243008ULL),((void*)545122452736ULL),((void*)545122446592ULL),value1);
stats[2601]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545122456576ULL),((void*)545124029440ULL),value1);
stats[2602]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545123243008ULL),((void*)545122456576ULL),((void*)545122443520ULL),((void*)545122136064ULL));
stats[2603]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545154023424ULL),((void*)545123243008ULL),((void*)545122452736ULL));
stats[2604]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002603;}
stats[2605]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002604;}
{struct Submit submit={5,6000,0,6,0,0,18446743524328181760ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002604;stats[0]++;stats[1]+=6;}
stats[2606]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002605;}
{struct Submit submit={5,6000,0,6,0,0,18446743524328183808ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002605;stats[0]++;stats[1]+=6;}
stats[2607]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,6291456UL))return 2002606;
stats[2608]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545160512000ULL,6291456UL))return 2002607;
stats[2609]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545166803456ULL),((void*)545154220544ULL),((void*)545160512000ULL),((void*)545122452736ULL),((void*)548074254336ULL),((void*)545122152960ULL),((void*)545122440448ULL));
stats[2610]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002609;}
stats[2611]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545122452736ULL),((void*)545122440448ULL));
stats[2612]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545122452992ULL),((void*)545122440448ULL));
stats[2613]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545122441984ULL),((void*)545122440448ULL));
stats[2614]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545122442240ULL),((void*)545122440448ULL));
stats[2615]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545122442496ULL),((void*)545122440448ULL));
stats[2616]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545166803456ULL)[r];unsigned b=((const unsigned*)545166803456ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002615;}
{struct Submit submit={5,6000,0,3,0,0,18446743524328185856ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002615;stats[0]++;stats[1]+=3;}
stats[2617]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167065856ULL)[r];unsigned b=((const unsigned*)545167065856ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002616;}
{struct Submit submit={5,6000,0,3,0,0,18446743524328187904ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002616;stats[0]++;stats[1]+=3;}
stats[2618]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167328256ULL)[r];unsigned b=((const unsigned*)545167328256ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002617;}
{struct Submit submit={5,6000,0,3,0,0,18446743524328189952ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002617;stats[0]++;stats[1]+=3;}
stats[2619]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167590656ULL)[r];unsigned b=((const unsigned*)545167590656ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002618;}
{struct Submit submit={5,6000,0,3,0,0,18446743524328192000ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002618;stats[0]++;stats[1]+=3;}
stats[2620]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167853056ULL)[r];unsigned b=((const unsigned*)545167853056ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002619;}
{struct Submit submit={5,6000,0,3,0,0,18446743524328194048ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002619;stats[0]++;stats[1]+=3;}
stats[2621]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545168115456ULL)[r];unsigned b=((const unsigned*)545168115456ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002620;}
{struct Submit submit={5,6000,0,3,0,0,18446743524328196096ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002620;stats[0]++;stats[1]+=3;}
stats[2622]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154023424ULL,393216UL))return 2002621;
stats[2623]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154416640ULL,393216UL))return 2002622;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140248576ULL),((void*)545154416640ULL),393216UL);
stats[2624]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154809856ULL,393216UL))return 2002623;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140641792ULL),((void*)545154809856ULL),393216UL);
stats[2625]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155203072ULL,393216UL))return 2002624;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141035008ULL),((void*)545155203072ULL),393216UL);
stats[2626]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155596288ULL,393216UL))return 2002625;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141428224ULL),((void*)545155596288ULL),393216UL);
stats[2627]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155989504ULL,393216UL))return 2002626;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141821440ULL),((void*)545155989504ULL),393216UL);
stats[2628]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545122456576ULL),((void*)545154023424ULL),((void*)545140248576ULL),((void*)545122440448ULL),((void*)545122452736ULL),((void*)548072304640ULL));
stats[2629]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545123243008ULL),((void*)545140641792ULL),((void*)545141035008ULL),((void*)545122452992ULL),((void*)545122441984ULL),((void*)548072296448ULL));
stats[2630]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545124815872ULL),((void*)545141428224ULL),((void*)545141821440ULL),((void*)545122442240ULL),((void*)545122442496ULL),((void*)548072288256ULL));
stats[2631]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138397184ULL)(((void*)545125602304ULL),((void*)545122456576ULL),((void*)545123243008ULL),((void*)545124815872ULL),value1);
stats[2632]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122452736ULL),((void*)545125602304ULL),value1);
stats[2633]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545124815872ULL),((void*)545124029440ULL),((void*)545125602304ULL),((void*)545122452736ULL),((void*)545122449664ULL),value1);
stats[2634]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545125602304ULL),((void*)545124815872ULL),value1);
stats[2635]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545125602304ULL),((void*)545122440448ULL));
stats[2636]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002635;}
stats[2637]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002636;}
{struct Submit submit={5,6000,0,3,0,0,18446743524328198144ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002636;stats[0]++;stats[1]+=3;}
stats[2638]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,131072UL))return 2002637;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154220544ULL),131072UL);
stats[2639]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545125602304ULL),((void*)545139855360ULL),((void*)545122440448ULL),((void*)548072267776ULL));
stats[2640]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545125733376ULL),((void*)545125602304ULL),value1);
stats[2641]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545125602304ULL),((void*)545125733376ULL),((void*)545122154496ULL),((void*)545122153216ULL));
stats[2642]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545125602304ULL),value1);
stats[2643]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545154023424ULL),((void*)545122154496ULL),((void*)545122440448ULL));
stats[2644]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002643;}
stats[2645]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002644;}
{struct Submit submit={5,6000,0,3,0,0,18446743524328200192ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002644;stats[0]++;stats[1]+=3;}
stats[2646]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154089472ULL,786432UL))return 2002645;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139921408ULL),((void*)545154089472ULL),786432UL);
stats[2647]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545125602304ULL),((void*)545139921408ULL),((void*)545122440448ULL),((void*)548072259584ULL));
stats[2648]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122440448ULL),((void*)545125602304ULL),value1);
stats[2649]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545126388736ULL),((void*)545124815872ULL),((void*)545125602304ULL),((void*)545122440448ULL),((void*)545122453504ULL),((void*)545122453248ULL),value1);
stats[2650]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545122440448ULL),((void*)545126388736ULL),value1);
stats[2651]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545123226880ULL),((void*)545122440448ULL),value1);
stats[2652]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122136064ULL),value1);
stats[2653]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545122136320ULL),value0,value1);
stats[2654]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545127909632ULL),value1);
stats[2655]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545124013312ULL),((void*)545123226880ULL),((void*)545122424320ULL),((void*)545122136064ULL));
stats[2656]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545124013312ULL),((void*)545122424320ULL));
stats[2657]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002656;}
stats[2658]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002657;}
{struct Submit submit={5,6000,0,3,0,0,18446743524328202240ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002657;stats[0]++;stats[1]+=3;}
stats[2659]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,1048576UL))return 2002658;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140052480ULL),((void*)545154220544ULL),1048576UL);
stats[2660]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545123226880ULL),((void*)545140052480ULL),((void*)545122424320ULL),((void*)548072226816ULL));
stats[2661]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545138487296ULL)(((void*)545122136576ULL),((void*)545123226880ULL),value1);
stats[2662]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138483200ULL)(((void*)545124275456ULL),((void*)545123226880ULL),((void*)545122136576ULL),((void*)545122436608ULL),value1);
stats[2663]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545123226880ULL),((void*)545124275456ULL),((void*)545930379264ULL),value1,value0);
stats[2664]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545124275456ULL),((void*)545123226880ULL),((void*)545963409408ULL),((void*)545122136320ULL),((void*)545122136064ULL));
stats[2665]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545123226880ULL),((void*)545124275456ULL),value1);
stats[2666]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545154023424ULL),((void*)545123226880ULL),((void*)545122436608ULL));
stats[2667]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002666;}
stats[2668]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002667;}
{struct Submit submit={5,6000,0,3,0,0,18446743524328204288ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002667;stats[0]++;stats[1]+=3;}
stats[2669]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154286080ULL,786432UL))return 2002668;
stats[2670]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545123226880ULL),((void*)545154286080ULL),((void*)545122436608ULL),((void*)548072218624ULL));
stats[2671]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122436608ULL),((void*)545123226880ULL),value1);
stats[2672]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545124013312ULL),((void*)545122440448ULL),((void*)545123226880ULL),((void*)545122436608ULL),((void*)545122430464ULL),value1);
stats[2673]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545122440448ULL),((void*)545124013312ULL),value1);
stats[2674]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545123226880ULL),((void*)545122440448ULL),((void*)545122427392ULL),((void*)545122136064ULL));
stats[2675]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545154023424ULL),((void*)545123226880ULL),((void*)545122436608ULL));
stats[2676]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002675;}
stats[2677]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002676;}
{struct Submit submit={5,6000,0,6,0,0,18446743524328206336ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002676;stats[0]++;stats[1]+=6;}
stats[2678]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002677;}
{struct Submit submit={5,6000,0,6,0,0,18446743524328208384ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002677;stats[0]++;stats[1]+=6;}
stats[2679]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,6291456UL))return 2002678;
stats[2680]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545160512000ULL,6291456UL))return 2002679;
stats[2681]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545166803456ULL),((void*)545154220544ULL),((void*)545160512000ULL),((void*)545122436608ULL),((void*)548074156032ULL),((void*)545122153472ULL),((void*)545122424320ULL));
stats[2682]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002681;}
stats[2683]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545122436608ULL),((void*)545122424320ULL));
stats[2684]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545122436864ULL),((void*)545122424320ULL));
stats[2685]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545122425856ULL),((void*)545122424320ULL));
stats[2686]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545122426112ULL),((void*)545122424320ULL));
stats[2687]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545122426368ULL),((void*)545122424320ULL));
stats[2688]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545166803456ULL)[r];unsigned b=((const unsigned*)545166803456ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002687;}
{struct Submit submit={5,6000,0,3,0,0,18446743524205330432ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002687;stats[0]++;stats[1]+=3;}
stats[2689]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167065856ULL)[r];unsigned b=((const unsigned*)545167065856ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002688;}
{struct Submit submit={5,6000,0,3,0,0,18446743524205332480ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002688;stats[0]++;stats[1]+=3;}
stats[2690]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167328256ULL)[r];unsigned b=((const unsigned*)545167328256ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002689;}
{struct Submit submit={5,6000,0,3,0,0,18446743524205334528ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002689;stats[0]++;stats[1]+=3;}
stats[2691]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167590656ULL)[r];unsigned b=((const unsigned*)545167590656ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002690;}
{struct Submit submit={5,6000,0,3,0,0,18446743524205336576ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002690;stats[0]++;stats[1]+=3;}
stats[2692]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167853056ULL)[r];unsigned b=((const unsigned*)545167853056ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002691;}
{struct Submit submit={5,6000,0,3,0,0,18446743524205338624ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002691;stats[0]++;stats[1]+=3;}
stats[2693]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545168115456ULL)[r];unsigned b=((const unsigned*)545168115456ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002692;}
{struct Submit submit={5,6000,0,3,0,0,18446743524205340672ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002692;stats[0]++;stats[1]+=3;}
stats[2694]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154023424ULL,393216UL))return 2002693;
stats[2695]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154416640ULL,393216UL))return 2002694;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140248576ULL),((void*)545154416640ULL),393216UL);
stats[2696]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154809856ULL,393216UL))return 2002695;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140641792ULL),((void*)545154809856ULL),393216UL);
stats[2697]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155203072ULL,393216UL))return 2002696;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141035008ULL),((void*)545155203072ULL),393216UL);
stats[2698]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155596288ULL,393216UL))return 2002697;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141428224ULL),((void*)545155596288ULL),393216UL);
stats[2699]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155989504ULL,393216UL))return 2002698;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141821440ULL),((void*)545155989504ULL),393216UL);
stats[2700]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545122440448ULL),((void*)545154023424ULL),((void*)545140248576ULL),((void*)545122424320ULL),((void*)545122436608ULL),((void*)548072251392ULL));
stats[2701]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545123226880ULL),((void*)545140641792ULL),((void*)545141035008ULL),((void*)545122436864ULL),((void*)545122425856ULL),((void*)548072243200ULL));
stats[2702]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545124799744ULL),((void*)545141428224ULL),((void*)545141821440ULL),((void*)545122426112ULL),((void*)545122426368ULL),((void*)548072235008ULL));
stats[2703]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138397184ULL)(((void*)545125586176ULL),((void*)545122440448ULL),((void*)545123226880ULL),((void*)545124799744ULL),value1);
stats[2704]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122436608ULL),((void*)545125586176ULL),value1);
stats[2705]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545124799744ULL),((void*)545124013312ULL),((void*)545125586176ULL),((void*)545122436608ULL),((void*)545122433536ULL),value1);
stats[2706]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545122440448ULL),((void*)545124799744ULL),value1);
stats[2707]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545122440448ULL),((void*)545122424320ULL));
stats[2708]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002707;}
stats[2709]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002708;}
{struct Submit submit={5,6000,0,3,0,0,18446743524205342720ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002708;stats[0]++;stats[1]+=3;}
stats[2710]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,131072UL))return 2002709;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154220544ULL),131072UL);
stats[2711]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545122440448ULL),((void*)545139855360ULL),((void*)545122424320ULL),((void*)548072214528ULL));
stats[2712]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122571520ULL),((void*)545122440448ULL),value1);
stats[2713]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545122440448ULL),((void*)545122571520ULL),((void*)545122154496ULL),((void*)545122153728ULL));
stats[2714]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545122440448ULL),value1);
stats[2715]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545154023424ULL),((void*)545122154496ULL),((void*)545122424320ULL));
stats[2716]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002715;}
stats[2717]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002716;}
{struct Submit submit={5,6000,0,3,0,0,18446743524205344768ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002716;stats[0]++;stats[1]+=3;}
stats[2718]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154089472ULL,786432UL))return 2002717;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139921408ULL),((void*)545154089472ULL),786432UL);
stats[2719]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545122440448ULL),((void*)545139921408ULL),((void*)545122424320ULL),((void*)548072206336ULL));
stats[2720]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122424320ULL),((void*)545122440448ULL),value1);
stats[2721]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545123226880ULL),((void*)545124799744ULL),((void*)545122440448ULL),((void*)545122424320ULL),((void*)545122437376ULL),((void*)545122437120ULL),value1);
stats[2722]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545122424320ULL),((void*)545123226880ULL),value1);
stats[2723]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545123210752ULL),((void*)545122424320ULL),value1);
stats[2724]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545122136064ULL),value1);
stats[2725]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545122136320ULL),value0,value1);
stats[2726]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122154496ULL),((void*)545128040704ULL),value1);
stats[2727]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545123997184ULL),((void*)545123210752ULL),((void*)545122407680ULL),((void*)545122136064ULL));
stats[2728]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545123997184ULL),((void*)545122136576ULL));
stats[2729]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002728;}
stats[2730]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002729;}
{struct Submit submit={5,6000,0,3,0,0,18446743524205346816ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002729;stats[0]++;stats[1]+=3;}
stats[2731]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,2097152UL))return 2002730;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140052480ULL),((void*)545154220544ULL),2097152UL);
stats[2732]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232273408ULL)(((void*)545123210752ULL),((void*)545140052480ULL),((void*)545122136576ULL),((void*)548072165376ULL));
stats[2733]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545138049024ULL)(((void*)545122136576ULL),((void*)545123210752ULL),value1);
stats[2734]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138044928ULL)(((void*)545125307904ULL),((void*)545123210752ULL),((void*)545122136576ULL),((void*)545122419968ULL),value1);
stats[2735]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139306496ULL)(((void*)545123210752ULL),((void*)545125307904ULL),((void*)545546043392ULL),value1,value0);
stats[2736]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139290112ULL)(((void*)545125307904ULL),((void*)545123210752ULL),((void*)545962360832ULL),((void*)545122136320ULL),((void*)545122136064ULL));
stats[2737]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139286016ULL)(((void*)545123210752ULL),((void*)545125307904ULL),value1);
stats[2738]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139281920ULL)(((void*)545124259328ULL),((void*)545125307904ULL),value1);
stats[2739]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545154023424ULL),((void*)545123210752ULL),((void*)545122419968ULL));
stats[2740]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545154285824ULL),((void*)545124259328ULL),((void*)545122420224ULL));
stats[2741]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002740;}
stats[2742]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,262400ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002741;}
stats[2743]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002742;}
{struct Submit submit={5,6000,0,3,0,0,18446743524205348864ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002742;stats[0]++;stats[1]+=3;}
stats[2744]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545154285824ULL)[r];unsigned b=((const unsigned*)545154285824ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002743;}
{struct Submit submit={5,6000,0,3,0,0,18446743524205350912ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002743;stats[0]++;stats[1]+=3;}
stats[2745]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154548224ULL,393216UL))return 2002744;
stats[2746]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154941440ULL,393216UL))return 2002745;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154941440ULL),393216UL);
stats[2747]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545123210752ULL),((void*)545154548224ULL),((void*)545139855360ULL),((void*)545122419968ULL),((void*)545122420224ULL),((void*)548072157184ULL));
stats[2748]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122419968ULL),((void*)545123210752ULL),value1);
stats[2749]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545123997184ULL),((void*)545122424320ULL),((void*)545123210752ULL),((void*)545122419968ULL),((void*)545122413824ULL),value1);
stats[2750]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545122424320ULL),((void*)545123997184ULL),value1);
stats[2751]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545123210752ULL),((void*)545122424320ULL),((void*)545122410752ULL),((void*)545122136064ULL));
stats[2752]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545154023424ULL),((void*)545123210752ULL),((void*)545122419968ULL));
stats[2753]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002752;}
stats[2754]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002753;}
{struct Submit submit={5,6000,0,6,0,0,18446743524205352960ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002753;stats[0]++;stats[1]+=6;}
stats[2755]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002754;}
{struct Submit submit={5,6000,0,6,0,0,18446743524205355008ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002754;stats[0]++;stats[1]+=6;}
stats[2756]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,6291456UL))return 2002755;
stats[2757]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545160512000ULL,6291456UL))return 2002756;
stats[2758]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545166803456ULL),((void*)545154220544ULL),((void*)545160512000ULL),((void*)545122419968ULL),((void*)548074057728ULL),((void*)545122153984ULL),((void*)545122136064ULL));
stats[2759]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002758;}
stats[2760]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545122419968ULL),((void*)545122136064ULL));
stats[2761]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545122420224ULL),((void*)545122136064ULL));
stats[2762]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545122420480ULL),((void*)545122136064ULL));
stats[2763]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545122420736ULL),((void*)545122136064ULL));
stats[2764]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545122137600ULL),((void*)545122136064ULL));
stats[2765]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545166803456ULL)[r];unsigned b=((const unsigned*)545166803456ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002764;}
{struct Submit submit={5,6000,0,3,0,0,18446743524205357056ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002764;stats[0]++;stats[1]+=3;}
stats[2766]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167065856ULL)[r];unsigned b=((const unsigned*)545167065856ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002765;}
{struct Submit submit={5,6000,0,3,0,0,18446743524205359104ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002765;stats[0]++;stats[1]+=3;}
stats[2767]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167328256ULL)[r];unsigned b=((const unsigned*)545167328256ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002766;}
{struct Submit submit={5,6000,0,3,0,0,18446743524205361152ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002766;stats[0]++;stats[1]+=3;}
stats[2768]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167590656ULL)[r];unsigned b=((const unsigned*)545167590656ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002767;}
{struct Submit submit={5,6000,0,3,0,0,18446743524205363200ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002767;stats[0]++;stats[1]+=3;}
stats[2769]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545167853056ULL)[r];unsigned b=((const unsigned*)545167853056ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002768;}
{struct Submit submit={5,6000,0,3,0,0,18446743524205365248ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002768;stats[0]++;stats[1]+=3;}
stats[2770]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545168115456ULL)[r];unsigned b=((const unsigned*)545168115456ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002769;}
{struct Submit submit={5,6000,0,3,0,0,18446743524205367296ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002769;stats[0]++;stats[1]+=3;}
stats[2771]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154023424ULL,393216UL))return 2002770;
stats[2772]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154416640ULL,393216UL))return 2002771;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140248576ULL),((void*)545154416640ULL),393216UL);
stats[2773]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154809856ULL,393216UL))return 2002772;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140641792ULL),((void*)545154809856ULL),393216UL);
stats[2774]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155203072ULL,393216UL))return 2002773;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141035008ULL),((void*)545155203072ULL),393216UL);
stats[2775]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155596288ULL,393216UL))return 2002774;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141428224ULL),((void*)545155596288ULL),393216UL);
stats[2776]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155989504ULL,393216UL))return 2002775;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545141821440ULL),((void*)545155989504ULL),393216UL);
stats[2777]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545122424320ULL),((void*)545154023424ULL),((void*)545140248576ULL),((void*)545122136064ULL),((void*)545122419968ULL),((void*)548072198144ULL));
stats[2778]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545123210752ULL),((void*)545140641792ULL),((void*)545141035008ULL),((void*)545122420224ULL),((void*)545122420480ULL),((void*)548072189952ULL));
stats[2779]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545124783616ULL),((void*)545141428224ULL),((void*)545141821440ULL),((void*)545122420736ULL),((void*)545122137600ULL),((void*)548072181760ULL));
stats[2780]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138397184ULL)(((void*)545125570048ULL),((void*)545122424320ULL),((void*)545123210752ULL),((void*)545124783616ULL),value1);
stats[2781]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122419968ULL),((void*)545125570048ULL),value1);
stats[2782]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545124783616ULL),((void*)545123997184ULL),((void*)545125570048ULL),((void*)545122419968ULL),((void*)545122416896ULL),value1);
stats[2783]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545122424320ULL),((void*)545124783616ULL),value1);
stats[2784]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545154023424ULL),((void*)545122424320ULL),((void*)545122136064ULL));
stats[2785]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002784;}
stats[2786]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002785;}
{struct Submit submit={5,6000,0,3,0,0,18446743524205369344ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002785;stats[0]++;stats[1]+=3;}
stats[2787]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154220544ULL,131072UL))return 2002786;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139855360ULL),((void*)545154220544ULL),131072UL);
stats[2788]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545122285568ULL),((void*)545139855360ULL),((void*)545122136064ULL),((void*)548072153088ULL));
stats[2789]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122424320ULL),((void*)545122285568ULL),value1);
stats[2790]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545122285568ULL),((void*)545122424320ULL),((void*)545122154496ULL),((void*)545122154240ULL));
stats[2791]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545122136064ULL),((void*)545122285568ULL),value1);
stats[2792]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545154023424ULL),((void*)545122136064ULL),((void*)545122267136ULL));
stats[2793]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002792;}
stats[2794]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002793;}
{struct Submit submit={5,6000,0,3,0,0,18446743524205371392ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002793;stats[0]++;stats[1]+=3;}
stats[2795]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154089472ULL,786432UL))return 2002794;
stats[2796]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545122424320ULL),((void*)545154089472ULL),((void*)545122267136ULL),((void*)548072144896ULL));
stats[2797]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545122136064ULL),((void*)545122424320ULL),value1);
stats[2798]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545123210752ULL),((void*)545124783616ULL),((void*)545122424320ULL),((void*)545122136064ULL),((void*)545122421248ULL),((void*)545122420992ULL),value1);
stats[2799]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545136312320ULL)(((void*)545122136064ULL),((void*)545123210752ULL),value1);
stats[2800]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545136308224ULL)(((void*)545122136320ULL),((void*)545123210752ULL),((void*)545122136064ULL),((void*)538041762176ULL),value1);
stats[2801]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545154023424ULL),((void*)545122136320ULL),((void*)545122136064ULL));
stats[2802]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545154025216ULL),((void*)545122136320ULL),((void*)545122142464ULL));
stats[2803]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545154027008ULL),((void*)545122136320ULL),((void*)545122142720ULL));
stats[2804]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545154028800ULL),((void*)545122136320ULL),((void*)545122142976ULL));
stats[2805]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545154030592ULL),((void*)545122136320ULL),((void*)545122143232ULL));
stats[2806]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545154032384ULL),((void*)545122136320ULL),((void*)545122143488ULL));
stats[2807]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545154034176ULL),((void*)545122136320ULL),((void*)545122143744ULL));
stats[2808]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545154035968ULL),((void*)545122136320ULL),((void*)545122144000ULL));
stats[2809]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545154037760ULL),((void*)545122136320ULL),((void*)545122144256ULL));
stats[2810]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545154039552ULL),((void*)545122136320ULL),((void*)545122144512ULL));
stats[2811]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545154041344ULL),((void*)545122136320ULL),((void*)545122144768ULL));
stats[2812]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002811;}
stats[2813]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,1792ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002812;}
stats[2814]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,3584ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002813;}
stats[2815]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,5376ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002814;}
stats[2816]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,7168ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002815;}
stats[2817]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,8960ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002816;}
stats[2818]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,10752ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002817;}
stats[2819]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,12544ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002818;}
stats[2820]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,14336ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002819;}
stats[2821]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,16128ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002820;}
stats[2822]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743527344482304ULL,17920ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002821;}
stats[2823]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545154023424ULL)[r];unsigned b=((const unsigned*)545154023424ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002822;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373773824ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002822;stats[0]++;stats[1]+=3;}
stats[2824]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545154025216ULL)[r];unsigned b=((const unsigned*)545154025216ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002823;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373775872ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002823;stats[0]++;stats[1]+=3;}
stats[2825]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545154027008ULL)[r];unsigned b=((const unsigned*)545154027008ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002824;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373777920ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002824;stats[0]++;stats[1]+=3;}
stats[2826]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545154028800ULL)[r];unsigned b=((const unsigned*)545154028800ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002825;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373779968ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002825;stats[0]++;stats[1]+=3;}
stats[2827]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545154030592ULL)[r];unsigned b=((const unsigned*)545154030592ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002826;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373782016ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002826;stats[0]++;stats[1]+=3;}
stats[2828]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545154032384ULL)[r];unsigned b=((const unsigned*)545154032384ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002827;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373784064ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002827;stats[0]++;stats[1]+=3;}
stats[2829]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545154034176ULL)[r];unsigned b=((const unsigned*)545154034176ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002828;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373786112ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002828;stats[0]++;stats[1]+=3;}
stats[2830]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545154035968ULL)[r];unsigned b=((const unsigned*)545154035968ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002829;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373788160ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002829;stats[0]++;stats[1]+=3;}
stats[2831]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545154037760ULL)[r];unsigned b=((const unsigned*)545154037760ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002830;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373790208ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002830;stats[0]++;stats[1]+=3;}
stats[2832]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545154039552ULL)[r];unsigned b=((const unsigned*)545154039552ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002831;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373792256ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002831;stats[0]++;stats[1]+=3;}
stats[2833]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545154041344ULL)[r];unsigned b=((const unsigned*)545154041344ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002832;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373794304ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002832;stats[0]++;stats[1]+=3;}
stats[2834]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154043136ULL,98304UL))return 2002833;
stats[2835]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154141440ULL,98304UL))return 2002834;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545139973376ULL),((void*)545154141440ULL),98304UL);
stats[2836]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154239744ULL,98304UL))return 2002835;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140071680ULL),((void*)545154239744ULL),98304UL);
stats[2837]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154338048ULL,98304UL))return 2002836;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140169984ULL),((void*)545154338048ULL),98304UL);
stats[2838]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154436352ULL,98304UL))return 2002837;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140268288ULL),((void*)545154436352ULL),98304UL);
stats[2839]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154534656ULL,98304UL))return 2002838;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140366592ULL),((void*)545154534656ULL),98304UL);
stats[2840]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154632960ULL,98304UL))return 2002839;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140464896ULL),((void*)545154632960ULL),98304UL);
stats[2841]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154731264ULL,98304UL))return 2002840;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140563200ULL),((void*)545154731264ULL),98304UL);
stats[2842]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154829568ULL,98304UL))return 2002841;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140661504ULL),((void*)545154829568ULL),98304UL);
stats[2843]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545154927872ULL,98304UL))return 2002842;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140759808ULL),((void*)545154927872ULL),98304UL);
stats[2844]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545155026176ULL,65536UL))return 2002843;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545140858112ULL),((void*)545155026176ULL),65536UL);
stats[2845]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545122145024ULL),((void*)545154043136ULL),((void*)545122136064ULL),((void*)548071968768ULL));
stats[2846]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545122243328ULL),((void*)545139973376ULL),((void*)545122142464ULL),((void*)548071870464ULL));
stats[2847]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545122341632ULL),((void*)545140071680ULL),((void*)545122142720ULL),((void*)548071772160ULL));
stats[2848]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545122439936ULL),((void*)545140169984ULL),((void*)545122142976ULL),((void*)548069228544ULL));
stats[2849]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545122538240ULL),((void*)545140268288ULL),((void*)545122143232ULL),((void*)548069130240ULL));
stats[2850]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545122636544ULL),((void*)545140366592ULL),((void*)545122143488ULL),((void*)548069031936ULL));
stats[2851]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545122734848ULL),((void*)545140464896ULL),((void*)545122143744ULL),((void*)548068933632ULL));
stats[2852]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545122833152ULL),((void*)545140563200ULL),((void*)545122144000ULL),((void*)548065673216ULL));
stats[2853]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545122931456ULL),((void*)545140661504ULL),((void*)545122144256ULL),((void*)548065574912ULL));
stats[2854]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545123029760ULL),((void*)545140759808ULL),((void*)545122144512ULL),((void*)548065476608ULL));
stats[2855]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))546423812096ULL)(((void*)545123128064ULL),((void*)545140858112ULL),((void*)545122144768ULL),((void*)548071706624ULL));
stats[2856]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*,void*,void*,void*,void*,void*))546423808000ULL)(((void*)545123193600ULL),((void*)545122145024ULL),((void*)545122243328ULL),((void*)545122341632ULL),((void*)545122439936ULL),((void*)545122538240ULL),((void*)545122636544ULL),((void*)545122734848ULL),((void*)545122833152ULL),((void*)545122931456ULL),((void*)545123029760ULL),((void*)545123128064ULL));
stats[2857]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545535815680ULL)(((void*)545122136064ULL),((void*)545123193600ULL));
stats[2858]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))546093142016ULL)(((void*)545136168960ULL),((void*)545122136064ULL));
stats[2859]=now()-begin;}
return 0;}