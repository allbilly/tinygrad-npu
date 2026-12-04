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
}static inline U64 now(void){long ts[2];((int(*)(int,void*))548221634704ULL)(1,ts);return (U64)ts[0]*1000000000ULL+ts[1];}int replay(void *input0,void *input1,long long value0,long long value1,unsigned long long *stats) { stats[0]=stats[1]=0;
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036906496ULL),value1);
stats[2]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036906752ULL),value1);
stats[3]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036907008ULL),value1);
stats[4]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036907264ULL),value1);
stats[5]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036907520ULL),value1);
stats[6]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036907776ULL),value1);
stats[7]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036908032ULL),value1);
stats[8]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036908288ULL),value1);
stats[9]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036908544ULL),value1);
stats[10]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036908800ULL),value1);
stats[11]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036909056ULL),value1);
stats[12]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036909312ULL),value1);
stats[13]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036909568ULL),value1);
stats[14]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036909824ULL),value1);
stats[15]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036910080ULL),value1);
stats[16]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036910336ULL),value1);
stats[17]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036910592ULL),value1);
stats[18]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036910848ULL),value1);
stats[19]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036911104ULL),value1);
stats[20]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036911360ULL),value1);
stats[21]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036911616ULL),value1);
stats[22]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036911872ULL),value1);
stats[23]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036912128ULL),value1);
stats[24]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036912384ULL),value1);
stats[25]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036912640ULL),value1);
stats[26]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036912896ULL),value1);
stats[27]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036913152ULL),value1);
stats[28]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036913408ULL),value1);
stats[29]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036913664ULL),value1);
stats[30]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036913920ULL),value1);
stats[31]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036914176ULL),value1);
stats[32]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036914432ULL),value1);
stats[33]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036914688ULL),value1);
stats[34]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036914944ULL),value1);
stats[35]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036915200ULL),value1);
stats[36]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036915456ULL),value1);
stats[37]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036915712ULL),value1);
stats[38]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036915968ULL),value1);
stats[39]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036916224ULL),value1);
stats[40]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036916480ULL),value1);
stats[41]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036916736ULL),value1);
stats[42]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036916992ULL),value1);
stats[43]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036917248ULL),value1);
stats[44]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036917504ULL),value1);
stats[45]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036917760ULL),value1);
stats[46]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036918016ULL),value1);
stats[47]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036918272ULL),value1);
stats[48]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036918528ULL),value1);
stats[49]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036918784ULL),value1);
stats[50]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036919040ULL),value1);
stats[51]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036919296ULL),value1);
stats[52]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036919552ULL),value1);
stats[53]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036919808ULL),value1);
stats[54]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036920064ULL),value1);
stats[55]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036920320ULL),value1);
stats[56]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036920576ULL),value1);
stats[57]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036920832ULL),value1);
stats[58]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036921088ULL),value1);
stats[59]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036921344ULL),value1);
stats[60]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036921600ULL),value1);
stats[61]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036921856ULL),value1);
stats[62]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036922112ULL),value1);
stats[63]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036922368ULL),value1);
stats[64]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036922624ULL),value1);
stats[65]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036922880ULL),value1);
stats[66]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036923136ULL),value1);
stats[67]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036923392ULL),value1);
stats[68]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036923648ULL),value1);
stats[69]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036923904ULL),value1);
stats[70]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036924160ULL),value1);
stats[71]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036924416ULL),value1);
stats[72]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036924672ULL),value1);
stats[73]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long,long long))545168388096ULL)(((void*)545036924928ULL),((char*)input0+0),value0,value1);
stats[74]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545055223808ULL)(((void*)545929936896ULL));
stats[75]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545036925440ULL),((void*)541508294432ULL));
stats[76]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545036928512ULL),((void*)541535458080ULL));
stats[77]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545036931584ULL),((void*)541545909056ULL));
stats[78]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545036934656ULL),((void*)541545915200ULL));
stats[79]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545036937728ULL),((void*)541514985248ULL));
stats[80]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545036938240ULL),((void*)541508293408ULL));
stats[81]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545036938752ULL),((void*)541545909024ULL));
stats[82]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545036939008ULL),((void*)541545921344ULL));
stats[83]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545036942080ULL),((void*)541469824768ULL));
stats[84]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545036945152ULL),((void*)541496988416ULL));
stats[85]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545036948224ULL),((void*)541507439392ULL));
stats[86]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545036951296ULL),((void*)541507445536ULL));
stats[87]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545036954368ULL),((void*)541476515584ULL));
stats[88]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545036954880ULL),((void*)541469823744ULL));
stats[89]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545036955392ULL),((void*)541507439360ULL));
stats[90]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545036955648ULL),((void*)541507451680ULL));
stats[91]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545036958720ULL),((void*)541431355104ULL));
stats[92]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545036961792ULL),((void*)541458518752ULL));
stats[93]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545036964864ULL),((void*)541468969728ULL));
stats[94]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545036967936ULL),((void*)541468975872ULL));
stats[95]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545036971008ULL),((void*)541438045920ULL));
stats[96]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545036971520ULL),((void*)541431354080ULL));
stats[97]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545036972032ULL),((void*)541468969696ULL));
stats[98]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545036972288ULL),((void*)541468982016ULL));
stats[99]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545036975360ULL),((void*)541392885440ULL));
stats[100]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545036978432ULL),((void*)541420049088ULL));
stats[101]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545036981504ULL),((void*)541430500064ULL));
stats[102]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545036984576ULL),((void*)541430506208ULL));
stats[103]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545036987648ULL),((void*)541399576256ULL));
stats[104]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545036988160ULL),((void*)541392884416ULL));
stats[105]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545036988672ULL),((void*)541430500032ULL));
stats[106]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545036988928ULL),((void*)541430512352ULL));
stats[107]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545036992000ULL),((void*)541347312288ULL));
stats[108]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545036995072ULL),((void*)541381579424ULL));
stats[109]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545036998144ULL),((void*)541392030400ULL));
stats[110]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037001216ULL),((void*)541392036544ULL));
stats[111]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545037004288ULL),((void*)541360687776ULL));
stats[112]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545037005312ULL),((void*)541347310240ULL));
stats[113]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545037006336ULL),((void*)541392030368ULL));
stats[114]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037006592ULL),((void*)541392042688ULL));
stats[115]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037009664ULL),((void*)541308423808ULL));
stats[116]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037012736ULL),((void*)541335587456ULL));
stats[117]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037015808ULL),((void*)541346038432ULL));
stats[118]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037018880ULL),((void*)541346044576ULL));
stats[119]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545037021952ULL),((void*)541315114624ULL));
stats[120]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545037022464ULL),((void*)541308422784ULL));
stats[121]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545037022976ULL),((void*)541346038400ULL));
stats[122]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037023232ULL),((void*)541346050720ULL));
stats[123]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037026304ULL),((void*)541269954144ULL));
stats[124]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037029376ULL),((void*)541297117792ULL));
stats[125]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037032448ULL),((void*)541307568768ULL));
stats[126]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037035520ULL),((void*)541307574912ULL));
stats[127]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545037038592ULL),((void*)541276644960ULL));
stats[128]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545037039104ULL),((void*)541269953120ULL));
stats[129]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545037039616ULL),((void*)541307568736ULL));
stats[130]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037039872ULL),((void*)541307581056ULL));
stats[131]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037042944ULL),((void*)541231484480ULL));
stats[132]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037046016ULL),((void*)541258648128ULL));
stats[133]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037049088ULL),((void*)541269099104ULL));
stats[134]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037052160ULL),((void*)541269105248ULL));
stats[135]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545037055232ULL),((void*)541238175296ULL));
stats[136]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545037055744ULL),((void*)541231483456ULL));
stats[137]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545037056256ULL),((void*)541269099072ULL));
stats[138]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037056512ULL),((void*)541269111392ULL));
stats[139]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037059584ULL),((void*)541193014816ULL));
stats[140]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037062656ULL),((void*)541220178464ULL));
stats[141]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037065728ULL),((void*)541230629440ULL));
stats[142]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037068800ULL),((void*)541230635584ULL));
stats[143]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545037071872ULL),((void*)541199705632ULL));
stats[144]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545037072384ULL),((void*)541193013792ULL));
stats[145]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545037072896ULL),((void*)541230629408ULL));
stats[146]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037073152ULL),((void*)541230641728ULL));
stats[147]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037076224ULL),((void*)541147441664ULL));
stats[148]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037079296ULL),((void*)541181708800ULL));
stats[149]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037082368ULL),((void*)541192159776ULL));
stats[150]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037085440ULL),((void*)541192165920ULL));
stats[151]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545037088512ULL),((void*)541160817152ULL));
stats[152]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545037089536ULL),((void*)541147439616ULL));
stats[153]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545037090560ULL),((void*)541192159744ULL));
stats[154]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037090816ULL),((void*)541192172064ULL));
stats[155]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037093888ULL),((void*)541108553184ULL));
stats[156]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037096960ULL),((void*)541135716832ULL));
stats[157]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037100032ULL),((void*)541146167808ULL));
stats[158]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037103104ULL),((void*)541146173952ULL));
stats[159]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545037106176ULL),((void*)541115244000ULL));
stats[160]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545037106688ULL),((void*)541108552160ULL));
stats[161]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545037107200ULL),((void*)541146167776ULL));
stats[162]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037107456ULL),((void*)541146180096ULL));
stats[163]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037110528ULL),((void*)541070083520ULL));
stats[164]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037113600ULL),((void*)541097247168ULL));
stats[165]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037116672ULL),((void*)541107698144ULL));
stats[166]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037119744ULL),((void*)541107704288ULL));
stats[167]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545037122816ULL),((void*)541076774336ULL));
stats[168]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545037123328ULL),((void*)541070082496ULL));
stats[169]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545037123840ULL),((void*)541107698112ULL));
stats[170]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037124096ULL),((void*)541107710432ULL));
stats[171]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037127168ULL),((void*)541031613856ULL));
stats[172]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037130240ULL),((void*)541058777504ULL));
stats[173]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037133312ULL),((void*)541069228480ULL));
stats[174]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037136384ULL),((void*)541069234624ULL));
stats[175]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545037139456ULL),((void*)541038304672ULL));
stats[176]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545037139968ULL),((void*)541031612832ULL));
stats[177]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545037140480ULL),((void*)541069228448ULL));
stats[178]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037140736ULL),((void*)541069240768ULL));
stats[179]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037143808ULL),((void*)540993144192ULL));
stats[180]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037146880ULL),((void*)541020307840ULL));
stats[181]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037149952ULL),((void*)541030758816ULL));
stats[182]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037153024ULL),((void*)541030764960ULL));
stats[183]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545037156096ULL),((void*)540999835008ULL));
stats[184]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545037156608ULL),((void*)540993143168ULL));
stats[185]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545037157120ULL),((void*)541030758784ULL));
stats[186]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037157376ULL),((void*)541030771104ULL));
stats[187]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037160448ULL),((void*)541547182912ULL));
stats[188]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037163520ULL),((void*)541581450048ULL));
stats[189]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037166592ULL),((void*)541591901024ULL));
stats[190]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037169664ULL),((void*)541591907168ULL));
stats[191]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545037172736ULL),((void*)541560558400ULL));
stats[192]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545037173760ULL),((void*)541547180864ULL));
stats[193]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545037174784ULL),((void*)541591900992ULL));
stats[194]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037175040ULL),((void*)541591913312ULL));
stats[195]=now()-begin;}
{U64 begin=now();
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)548224057344ULL),8UL);
stats[196]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037178112ULL),((void*)542918204864ULL));
stats[197]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037181184ULL),((void*)542972526016ULL));
stats[198]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037184256ULL),((void*)542993004000ULL));
stats[199]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037187328ULL),((void*)542993010144ULL));
stats[200]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545037190400ULL),((void*)542931580352ULL));
stats[201]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545037191424ULL),((void*)542993003968ULL));
stats[202]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037191680ULL),((void*)542993016288ULL));
stats[203]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037194752ULL),((void*)542849235360ULL));
stats[204]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037197824ULL),((void*)542896453024ULL));
stats[205]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037200896ULL),((void*)542916931008ULL));
stats[206]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037203968ULL),((void*)542916937152ULL));
stats[207]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545037207040ULL),((void*)542855926176ULL));
stats[208]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545037207552ULL),((void*)542916930976ULL));
stats[209]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037207808ULL),((void*)542916943296ULL));
stats[210]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037210880ULL),((void*)542780684672ULL));
stats[211]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037213952ULL),((void*)542827902336ULL));
stats[212]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037217024ULL),((void*)542848380320ULL));
stats[213]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037220096ULL),((void*)542848386464ULL));
stats[214]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545037223168ULL),((void*)542787375488ULL));
stats[215]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545037223680ULL),((void*)542848380288ULL));
stats[216]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037223936ULL),((void*)542848392608ULL));
stats[217]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037227008ULL),((void*)542712133984ULL));
stats[218]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037230080ULL),((void*)542759351648ULL));
stats[219]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037233152ULL),((void*)542779829632ULL));
stats[220]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037236224ULL),((void*)542779835776ULL));
stats[221]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545037239296ULL),((void*)542718824800ULL));
stats[222]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545037239808ULL),((void*)542779829600ULL));
stats[223]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037240064ULL),((void*)542779841920ULL));
stats[224]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037243136ULL),((void*)542643583296ULL));
stats[225]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037246208ULL),((void*)542690800960ULL));
stats[226]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037249280ULL),((void*)542711278944ULL));
stats[227]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037252352ULL),((void*)542711285088ULL));
stats[228]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545037255424ULL),((void*)542650274112ULL));
stats[229]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545037255936ULL),((void*)542711278912ULL));
stats[230]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037256192ULL),((void*)542711291232ULL));
stats[231]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037259264ULL),((void*)542567929120ULL));
stats[232]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037262336ULL),((void*)542622250272ULL));
stats[233]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037265408ULL),((void*)542642728256ULL));
stats[234]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037268480ULL),((void*)542642734400ULL));
stats[235]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545037271552ULL),((void*)542581304608ULL));
stats[236]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545037272576ULL),((void*)542642728224ULL));
stats[237]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037272832ULL),((void*)542642740544ULL));
stats[238]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037275904ULL),((void*)542498959616ULL));
stats[239]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037278976ULL),((void*)542546177280ULL));
stats[240]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037282048ULL),((void*)542566655264ULL));
stats[241]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037285120ULL),((void*)542566661408ULL));
stats[242]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545037288192ULL),((void*)542505650432ULL));
stats[243]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545037288704ULL),((void*)542566655232ULL));
stats[244]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037288960ULL),((void*)542566667552ULL));
stats[245]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037292032ULL),((void*)542430408928ULL));
stats[246]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037295104ULL),((void*)542477626592ULL));
stats[247]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037298176ULL),((void*)542498104576ULL));
stats[248]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037301248ULL),((void*)542498110720ULL));
stats[249]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545037304320ULL),((void*)542437099744ULL));
stats[250]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545037304832ULL),((void*)542498104544ULL));
stats[251]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037305088ULL),((void*)542498116864ULL));
stats[252]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037308160ULL),((void*)542361858240ULL));
stats[253]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037311232ULL),((void*)542409075904ULL));
stats[254]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037314304ULL),((void*)542429553888ULL));
stats[255]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037317376ULL),((void*)542429560032ULL));
stats[256]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545037320448ULL),((void*)542368549056ULL));
stats[257]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545037320960ULL),((void*)542429553856ULL));
stats[258]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037321216ULL),((void*)542429566176ULL));
stats[259]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037324288ULL),((void*)542293307552ULL));
stats[260]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037327360ULL),((void*)542340525216ULL));
stats[261]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037330432ULL),((void*)542361003200ULL));
stats[262]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037333504ULL),((void*)542361009344ULL));
stats[263]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545037336576ULL),((void*)542299998368ULL));
stats[264]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545037337088ULL),((void*)542361003168ULL));
stats[265]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037337344ULL),((void*)542361015488ULL));
stats[266]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037340416ULL),((void*)542217653376ULL));
stats[267]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037343488ULL),((void*)542271974528ULL));
stats[268]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037346560ULL),((void*)542292452512ULL));
stats[269]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037349632ULL),((void*)542292458656ULL));
stats[270]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545037352704ULL),((void*)542231028864ULL));
stats[271]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545037353728ULL),((void*)542292452480ULL));
stats[272]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037353984ULL),((void*)542292464800ULL));
stats[273]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037357056ULL),((void*)542148683872ULL));
stats[274]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037360128ULL),((void*)542195901536ULL));
stats[275]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037363200ULL),((void*)542216379520ULL));
stats[276]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037366272ULL),((void*)542216385664ULL));
stats[277]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545037369344ULL),((void*)542155374688ULL));
stats[278]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545037369856ULL),((void*)542216379488ULL));
stats[279]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037370112ULL),((void*)542216391808ULL));
stats[280]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037373184ULL),((void*)542080133184ULL));
stats[281]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037376256ULL),((void*)542127350848ULL));
stats[282]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037379328ULL),((void*)542147828832ULL));
stats[283]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037382400ULL),((void*)542147834976ULL));
stats[284]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545037385472ULL),((void*)542086824000ULL));
stats[285]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545037385984ULL),((void*)542147828800ULL));
stats[286]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037386240ULL),((void*)542147841120ULL));
stats[287]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037389312ULL),((void*)542011582496ULL));
stats[288]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037392384ULL),((void*)542058800160ULL));
stats[289]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037395456ULL),((void*)542079278144ULL));
stats[290]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037398528ULL),((void*)542079284288ULL));
stats[291]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545037401600ULL),((void*)542018273312ULL));
stats[292]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545037402112ULL),((void*)542079278112ULL));
stats[293]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037402368ULL),((void*)542079290432ULL));
stats[294]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037405440ULL),((void*)541943031808ULL));
stats[295]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037408512ULL),((void*)541990249472ULL));
stats[296]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037411584ULL),((void*)542010727456ULL));
stats[297]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037414656ULL),((void*)542010733600ULL));
stats[298]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545037417728ULL),((void*)541949722624ULL));
stats[299]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545037418240ULL),((void*)542010727424ULL));
stats[300]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037418496ULL),((void*)542010739744ULL));
stats[301]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037421568ULL),((void*)541867377632ULL));
stats[302]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037424640ULL),((void*)541921698784ULL));
stats[303]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037427712ULL),((void*)541942176768ULL));
stats[304]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037430784ULL),((void*)541942182912ULL));
stats[305]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545037433856ULL),((void*)541880753120ULL));
stats[306]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545037434880ULL),((void*)541942176736ULL));
stats[307]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037435136ULL),((void*)541942189056ULL));
stats[308]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037438208ULL),((void*)541798408128ULL));
stats[309]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037441280ULL),((void*)541845625792ULL));
stats[310]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037444352ULL),((void*)541866103776ULL));
stats[311]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037447424ULL),((void*)541866109920ULL));
stats[312]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545037450496ULL),((void*)541805098944ULL));
stats[313]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545037451008ULL),((void*)541866103744ULL));
stats[314]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037451264ULL),((void*)541866116064ULL));
stats[315]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037454336ULL),((void*)541729857440ULL));
stats[316]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037457408ULL),((void*)541777075104ULL));
stats[317]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037460480ULL),((void*)541797553088ULL));
stats[318]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037463552ULL),((void*)541797559232ULL));
stats[319]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545037466624ULL),((void*)541736548256ULL));
stats[320]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545037467136ULL),((void*)541797553056ULL));
stats[321]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037467392ULL),((void*)541797565376ULL));
stats[322]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037470464ULL),((void*)541661306752ULL));
stats[323]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037473536ULL),((void*)541708524416ULL));
stats[324]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037476608ULL),((void*)541729002400ULL));
stats[325]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037479680ULL),((void*)541729008544ULL));
stats[326]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545037482752ULL),((void*)541667997568ULL));
stats[327]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545037483264ULL),((void*)541729002368ULL));
stats[328]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037483520ULL),((void*)541729014688ULL));
stats[329]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037486592ULL),((void*)541592756064ULL));
stats[330]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037489664ULL),((void*)541639973728ULL));
stats[331]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037492736ULL),((void*)541660451712ULL));
stats[332]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037495808ULL),((void*)541660457856ULL));
stats[333]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545037498880ULL),((void*)541599446880ULL));
stats[334]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545037499392ULL),((void*)541660451680ULL));
stats[335]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545037499648ULL),((void*)541660464000ULL));
stats[336]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545272078336ULL)(((void*)545037502720ULL),((void*)523148709248ULL),((void*)545036924928ULL),((void*)545036906752ULL));
stats[337]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545274376192ULL)(((void*)545039796480ULL),((void*)530611818880ULL),((void*)545036924928ULL),((void*)545036906496ULL));
stats[338]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545054171136ULL)(((void*)545040189696ULL),((void*)545929936896ULL),((void*)545022746624ULL));
stats[339]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545168384000ULL)(((void*)545041238272ULL),((void*)545039796480ULL),value1);
stats[340]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545168379904ULL)(((void*)545042024704ULL),((void*)545039796480ULL),value1);
stats[341]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545041238272ULL),((void*)545036906496ULL));
stats[342]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000341;}
stats[343]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000342;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344651264ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000342;stats[0]++;stats[1]+=3;}
stats[344]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,4587520UL))return 2000343;
stats[345]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545234161664ULL)(((void*)545042811136ULL),((void*)545063682560ULL),((void*)545036906496ULL),((void*)548065439744ULL));
stats[346]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139851264ULL)(((void*)545039796480ULL),((void*)545042811136ULL),value1);
stats[347]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139847168ULL)(((void*)545047398656ULL),((void*)545042811136ULL),((void*)545039796480ULL),((void*)538069293440ULL),((void*)545037502720ULL),value1);
stats[348]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139843072ULL)(((void*)545041238272ULL),((void*)545047398656ULL),value1);
stats[349]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139838976ULL)(((void*)545041369344ULL),((void*)545047398656ULL),value1);
stats[350]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139834880ULL)(((void*)545041500416ULL),((void*)545047398656ULL),value1);
stats[351]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139830784ULL)(((void*)545041631488ULL),((void*)545047398656ULL),value1);
stats[352]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139826688ULL)(((void*)545041762560ULL),((void*)545047398656ULL),value1);
stats[353]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139822592ULL)(((void*)545041893632ULL),((void*)545047398656ULL),value1);
stats[354]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139818496ULL)(((void*)545037502720ULL),((void*)545047398656ULL),value1);
stats[355]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139814400ULL)(((void*)545037633792ULL),((void*)545047398656ULL),value1);
stats[356]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139810304ULL)(((void*)545037764864ULL),((void*)545047398656ULL),value1);
stats[357]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139806208ULL)(((void*)545037895936ULL),((void*)545047398656ULL),value1);
stats[358]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139802112ULL)(((void*)545038027008ULL),((void*)545047398656ULL),value1);
stats[359]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139798016ULL)(((void*)545038158080ULL),((void*)545047398656ULL),value1);
stats[360]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139793920ULL)(((void*)545038289152ULL),((void*)545047398656ULL),value1);
stats[361]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139789824ULL)(((void*)545038420224ULL),((void*)545047398656ULL),value1);
stats[362]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139785728ULL)(((void*)545038551296ULL),((void*)545047398656ULL),value1);
stats[363]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139781632ULL)(((void*)545038682368ULL),((void*)545047398656ULL),value1);
stats[364]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139777536ULL)(((void*)545038813440ULL),((void*)545047398656ULL),value1);
stats[365]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139773440ULL)(((void*)545038944512ULL),((void*)545047398656ULL),value1);
stats[366]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139769344ULL)(((void*)545039075584ULL),((void*)545047398656ULL),value1);
stats[367]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139765248ULL)(((void*)545039206656ULL),((void*)545047398656ULL),value1);
stats[368]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139761152ULL)(((void*)545039337728ULL),((void*)545047398656ULL),value1);
stats[369]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139757056ULL)(((void*)545039468800ULL),((void*)545047398656ULL),value1);
stats[370]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139752960ULL)(((void*)545039599872ULL),((void*)545047398656ULL),value1);
stats[371]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139748864ULL)(((void*)545039730944ULL),((void*)545047398656ULL),value1);
stats[372]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139744768ULL)(((void*)545039862016ULL),((void*)545047398656ULL),value1);
stats[373]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139740672ULL)(((void*)545039993088ULL),((void*)545047398656ULL),value1);
stats[374]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139736576ULL)(((void*)545042811136ULL),((void*)545047398656ULL),value1);
stats[375]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139732480ULL)(((void*)545042942208ULL),((void*)545047398656ULL),value1);
stats[376]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139728384ULL)(((void*)545043073280ULL),((void*)545047398656ULL),value1);
stats[377]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139724288ULL)(((void*)545043204352ULL),((void*)545047398656ULL),value1);
stats[378]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139720192ULL)(((void*)545043335424ULL),((void*)545047398656ULL),value1);
stats[379]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139716096ULL)(((void*)545043466496ULL),((void*)545047398656ULL),value1);
stats[380]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139712000ULL)(((void*)545043597568ULL),((void*)545047398656ULL),value1);
stats[381]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139707904ULL)(((void*)545043728640ULL),((void*)545047398656ULL),value1);
stats[382]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139703808ULL)(((void*)545043859712ULL),((void*)545047398656ULL),value1);
stats[383]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545043990784ULL),((void*)545042024704ULL),value1);
stats[384]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036924928ULL),value1);
stats[385]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545036925184ULL),value0,value1);
stats[386]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545044777216ULL),((void*)545041238272ULL),value1);
stats[387]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545044908288ULL),((void*)545043990784ULL),((void*)545037143808ULL),((void*)545036924928ULL));
stats[388]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545044908288ULL),((void*)545036906496ULL));
stats[389]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000388;}
stats[390]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000389;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373799424ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000389;stats[0]++;stats[1]+=3;}
stats[391]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,1310720UL))return 2000390;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022944000ULL),((void*)545063682560ULL),1310720UL);
stats[392]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233993728ULL)(((void*)545044908288ULL),((void*)545022944000ULL),((void*)545036906496ULL),((void*)548223934464ULL));
stats[393]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139675136ULL)(((void*)545040124160ULL),((void*)545044908288ULL),value1);
stats[394]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139671040ULL)(((void*)545036906496ULL),((void*)545044908288ULL),value1);
stats[395]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139666944ULL)(((void*)545037143808ULL),((void*)545044908288ULL),value1);
stats[396]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139662848ULL)(((void*)545046219008ULL),((void*)545044908288ULL),((void*)545040124160ULL),((void*)545037156096ULL),value1);
stats[397]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139658752ULL)(((void*)545041238272ULL),((void*)545044908288ULL),((void*)545036906496ULL),((void*)545037156608ULL),value1);
stats[398]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545047267584ULL),((void*)545046219008ULL),((void*)545930379264ULL),value1,value0);
stats[399]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long,long long))545139650560ULL)(((void*)547496861696ULL),((void*)545041238272ULL),((void*)545930379264ULL),((void*)545044908288ULL),((void*)545037143808ULL),value0,value1);
stats[400]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545044908288ULL),((void*)545047267584ULL),((void*)547496861696ULL),((void*)545036925184ULL),((void*)545036924928ULL));
stats[401]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545045956864ULL),((void*)545044908288ULL),value1);
stats[402]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545063485440ULL),((void*)545045956864ULL),((void*)545036906496ULL));
stats[403]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000402;}
stats[404]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000403;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373801472ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000403;stats[0]++;stats[1]+=3;}
stats[405]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063748096ULL,786432UL))return 2000404;
stats[406]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545043990784ULL),((void*)545063748096ULL),((void*)545036906496ULL),((void*)548208164864ULL));
stats[407]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545036906496ULL),((void*)545043990784ULL),value1);
stats[408]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545044908288ULL),((void*)545042024704ULL),((void*)545043990784ULL),((void*)545036906496ULL),((void*)545037149952ULL),value1);
stats[409]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545042024704ULL),((void*)545044908288ULL),value1);
stats[410]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545043990784ULL),((void*)545042024704ULL),((void*)545037146880ULL),((void*)545036924928ULL));
stats[411]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545063485440ULL),((void*)545043990784ULL),((void*)545036906496ULL));
stats[412]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000411;}
stats[413]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000412;}
{struct Submit submit={5,6000,0,6,0,0,18446743525373803520ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000412;stats[0]++;stats[1]+=6;}
stats[414]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,6291456UL))return 2000413;
stats[415]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545069974016ULL),((void*)545063682560ULL),((void*)545036906496ULL),((void*)548223664128ULL),((void*)545036907008ULL),((void*)545037156096ULL));
stats[416]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000415;}
stats[417]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545036924928ULL),((void*)545037156096ULL));
stats[418]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545036906496ULL),((void*)545037156096ULL));
stats[419]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545069974016ULL)[r];unsigned b=((const unsigned*)545069974016ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000418;}
{struct Submit submit={5,6000,0,3,0,0,18446743528410350592ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000418;stats[0]++;stats[1]+=3;}
stats[420]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545070236416ULL)[r];unsigned b=((const unsigned*)545070236416ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000419;}
{struct Submit submit={5,6000,0,3,0,0,18446743528410352640ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000419;stats[0]++;stats[1]+=3;}
stats[421]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545070498816ULL)[r];unsigned b=((const unsigned*)545070498816ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000420;}
{struct Submit submit={5,6000,0,3,0,0,18446743528410354688ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000420;stats[0]++;stats[1]+=3;}
stats[422]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063485440ULL,393216UL))return 2000421;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746880ULL),((void*)545063485440ULL),393216UL);
stats[423]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063878656ULL,393216UL))return 2000422;
stats[424]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064271872ULL,786432UL))return 2000423;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023533312ULL),((void*)545064271872ULL),786432UL);
stats[425]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545042024704ULL),((void*)545022746880ULL),((void*)545063878656ULL),((void*)545037156096ULL),((void*)545036924928ULL),((void*)548208558080ULL));
stats[426]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545043990784ULL),((void*)545023533312ULL),((void*)545036906496ULL),((void*)548208336896ULL));
stats[427]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long))545139576832ULL)(((void*)545036924928ULL),((void*)545042024704ULL),((void*)545043990784ULL),value1);
stats[428]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139572736ULL)(((void*)545045694720ULL),((void*)545044908288ULL),((void*)545042024704ULL),((void*)545043990784ULL),((void*)545036924928ULL),((void*)545037153024ULL),value1);
stats[429]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545044908288ULL),((void*)545045694720ULL),value1);
stats[430]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545044908288ULL),((void*)545036924928ULL));
stats[431]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000430;}
stats[432]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000431;}
{struct Submit submit={5,6000,0,3,0,0,18446743528410356736ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000431;stats[0]++;stats[1]+=3;}
stats[433]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,131072UL))return 2000432;
stats[434]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545041238272ULL),((void*)545063682560ULL),((void*)545036924928ULL),((void*)548208156672ULL));
stats[435]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545042024704ULL),((void*)545041238272ULL),value1);
stats[436]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545041238272ULL),((void*)545042024704ULL),((void*)545044777216ULL),((void*)545036907264ULL));
stats[437]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545042024704ULL),((void*)545041238272ULL),value1);
stats[438]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545063485440ULL),((void*)545042024704ULL),((void*)545036924928ULL));
stats[439]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000438;}
stats[440]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000439;}
{struct Submit submit={5,6000,0,3,0,0,18446743528410358784ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000439;stats[0]++;stats[1]+=3;}
stats[441]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063551488ULL,786432UL))return 2000440;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022812928ULL),((void*)545063551488ULL),786432UL);
stats[442]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545042024704ULL),((void*)545022812928ULL),((void*)545036924928ULL),((void*)548113764352ULL));
stats[443]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545036924928ULL),((void*)545042024704ULL),value1);
stats[444]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545043990784ULL),((void*)545045694720ULL),((void*)545042024704ULL),((void*)545036924928ULL),((void*)545037157376ULL),((void*)545037157120ULL),value1);
stats[445]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545042024704ULL),((void*)545043990784ULL),value1);
stats[446]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545043990784ULL),((void*)545042024704ULL),value1);
stats[447]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036924928ULL),value1);
stats[448]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545036925184ULL),value0,value1);
stats[449]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545041238272ULL),((void*)545041369344ULL),value1);
stats[450]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545044777216ULL),((void*)545043990784ULL),((void*)545037127168ULL),((void*)545036924928ULL));
stats[451]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545044777216ULL),((void*)545036906496ULL));
stats[452]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000451;}
stats[453]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000452;}
{struct Submit submit={5,6000,0,3,0,0,18446743528410360832ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000452;stats[0]++;stats[1]+=3;}
stats[454]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,1310720UL))return 2000453;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022944000ULL),((void*)545063682560ULL),1310720UL);
stats[455]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233993728ULL)(((void*)545043990784ULL),((void*)545022944000ULL),((void*)545036906496ULL),((void*)548223791104ULL));
stats[456]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139675136ULL)(((void*)545037143808ULL),((void*)545043990784ULL),value1);
stats[457]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139671040ULL)(((void*)545036906496ULL),((void*)545043990784ULL),value1);
stats[458]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139666944ULL)(((void*)545036907008ULL),((void*)545043990784ULL),value1);
stats[459]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139662848ULL)(((void*)545045301504ULL),((void*)545043990784ULL),((void*)545037143808ULL),((void*)545037139456ULL),value1);
stats[460]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139658752ULL)(((void*)545041369344ULL),((void*)545043990784ULL),((void*)545036906496ULL),((void*)545037139968ULL),value1);
stats[461]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545046350080ULL),((void*)545045301504ULL),((void*)545930379264ULL),value1,value0);
stats[462]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long,long long))545139650560ULL)(((void*)547400916992ULL),((void*)545041369344ULL),((void*)545930379264ULL),((void*)545043990784ULL),((void*)545036907008ULL),value0,value1);
stats[463]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545043990784ULL),((void*)545046350080ULL),((void*)547400916992ULL),((void*)545036925184ULL),((void*)545036924928ULL));
stats[464]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545045039360ULL),((void*)545043990784ULL),value1);
stats[465]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545063485440ULL),((void*)545045039360ULL),((void*)545037139456ULL));
stats[466]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000465;}
stats[467]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000466;}
{struct Submit submit={5,6000,0,3,0,0,18446743528410362880ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000466;stats[0]++;stats[1]+=3;}
stats[468]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063748096ULL,786432UL))return 2000467;
stats[469]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545043990784ULL),((void*)545063748096ULL),((void*)545037139456ULL),((void*)548112867328ULL));
stats[470]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545036906496ULL),((void*)545043990784ULL),value1);
stats[471]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545044777216ULL),((void*)545042024704ULL),((void*)545043990784ULL),((void*)545036906496ULL),((void*)545037133312ULL),value1);
stats[472]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545042024704ULL),((void*)545044777216ULL),value1);
stats[473]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545043990784ULL),((void*)545042024704ULL),((void*)545037130240ULL),((void*)545036924928ULL));
stats[474]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545063485440ULL),((void*)545043990784ULL),((void*)545036924928ULL));
stats[475]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000474;}
stats[476]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000475;}
{struct Submit submit={5,6000,0,6,0,0,18446743528410364928ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000475;stats[0]++;stats[1]+=6;}
stats[477]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,6291456UL))return 2000476;
stats[478]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545069974016ULL),((void*)545063682560ULL),((void*)545036924928ULL),((void*)548223533056ULL),((void*)545036907520ULL),((void*)545037139456ULL));
stats[479]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000478;}
stats[480]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545036924928ULL),((void*)545037139456ULL));
stats[481]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545036906496ULL),((void*)545037139456ULL));
stats[482]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545069974016ULL)[r];unsigned b=((const unsigned*)545069974016ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000481;}
{struct Submit submit={5,6000,0,3,0,0,18446743528410366976ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000481;stats[0]++;stats[1]+=3;}
stats[483]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545070236416ULL)[r];unsigned b=((const unsigned*)545070236416ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000482;}
{struct Submit submit={5,6000,0,3,0,0,18446743528410369024ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000482;stats[0]++;stats[1]+=3;}
stats[484]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545070498816ULL)[r];unsigned b=((const unsigned*)545070498816ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000483;}
{struct Submit submit={5,6000,0,3,0,0,18446743528410371072ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000483;stats[0]++;stats[1]+=3;}
stats[485]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063485440ULL,393216UL))return 2000484;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545063485440ULL),393216UL);
stats[486]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063878656ULL,393216UL))return 2000485;
stats[487]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064271872ULL,786432UL))return 2000486;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023533056ULL),((void*)545064271872ULL),786432UL);
stats[488]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545042024704ULL),((void*)545022746624ULL),((void*)545063878656ULL),((void*)545037139456ULL),((void*)545036924928ULL),((void*)548112883712ULL));
stats[489]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545043990784ULL),((void*)545023533056ULL),((void*)545036906496ULL),((void*)548112875520ULL));
stats[490]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long))545139576832ULL)(((void*)545036924928ULL),((void*)545042024704ULL),((void*)545043990784ULL),value1);
stats[491]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139572736ULL)(((void*)545045563648ULL),((void*)545044777216ULL),((void*)545042024704ULL),((void*)545043990784ULL),((void*)545036924928ULL),((void*)545037136384ULL),value1);
stats[492]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545042024704ULL),((void*)545045563648ULL),value1);
stats[493]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545042024704ULL),((void*)545036924928ULL));
stats[494]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000493;}
stats[495]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000494;}
{struct Submit submit={5,6000,0,3,0,0,18446743528410373120ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000494;stats[0]++;stats[1]+=3;}
stats[496]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,131072UL))return 2000495;
stats[497]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545041369344ULL),((void*)545063682560ULL),((void*)545036924928ULL),((void*)548112863232ULL));
stats[498]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545042024704ULL),((void*)545041369344ULL),value1);
stats[499]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545041369344ULL),((void*)545042024704ULL),((void*)545041238272ULL),((void*)545036907776ULL));
stats[500]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545041238272ULL),((void*)545041369344ULL),value1);
stats[501]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545063485440ULL),((void*)545041238272ULL),((void*)545036924928ULL));
stats[502]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000501;}
stats[503]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000502;}
{struct Submit submit={5,6000,0,3,0,0,18446743528410375168ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000502;stats[0]++;stats[1]+=3;}
stats[504]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063551488ULL,786432UL))return 2000503;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022812672ULL),((void*)545063551488ULL),786432UL);
stats[505]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545042024704ULL),((void*)545022812672ULL),((void*)545036924928ULL),((void*)548112855040ULL));
stats[506]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545036924928ULL),((void*)545042024704ULL),value1);
stats[507]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545043990784ULL),((void*)545045563648ULL),((void*)545042024704ULL),((void*)545036924928ULL),((void*)545037140736ULL),((void*)545037140480ULL),value1);
stats[508]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545042024704ULL),((void*)545043990784ULL),value1);
stats[509]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545043990784ULL),((void*)545042024704ULL),value1);
stats[510]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036924928ULL),value1);
stats[511]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545036925184ULL),value0,value1);
stats[512]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545041238272ULL),((void*)545041500416ULL),value1);
stats[513]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545044777216ULL),((void*)545043990784ULL),((void*)545037110528ULL),((void*)545036924928ULL));
stats[514]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545044777216ULL),((void*)545036906496ULL));
stats[515]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000514;}
stats[516]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000515;}
{struct Submit submit={5,6000,0,3,0,0,18446743528410377216ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000515;stats[0]++;stats[1]+=3;}
stats[517]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,1310720UL))return 2000516;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022943744ULL),((void*)545063682560ULL),1310720UL);
stats[518]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233993728ULL)(((void*)545043990784ULL),((void*)545022943744ULL),((void*)545036906496ULL),((void*)548223438848ULL));
stats[519]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139675136ULL)(((void*)545037127168ULL),((void*)545043990784ULL),value1);
stats[520]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139671040ULL)(((void*)545036906496ULL),((void*)545043990784ULL),value1);
stats[521]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139666944ULL)(((void*)545036907008ULL),((void*)545043990784ULL),value1);
stats[522]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139662848ULL)(((void*)545045301504ULL),((void*)545043990784ULL),((void*)545037127168ULL),((void*)545037122816ULL),value1);
stats[523]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139658752ULL)(((void*)545041369344ULL),((void*)545043990784ULL),((void*)545036906496ULL),((void*)545037123328ULL),value1);
stats[524]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545046350080ULL),((void*)545045301504ULL),((void*)545930379264ULL),value1,value0);
stats[525]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long,long long))545139650560ULL)(((void*)546498789376ULL),((void*)545041369344ULL),((void*)545930379264ULL),((void*)545043990784ULL),((void*)545036907008ULL),value0,value1);
stats[526]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545043990784ULL),((void*)545046350080ULL),((void*)546498789376ULL),((void*)545036925184ULL),((void*)545036924928ULL));
stats[527]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545045039360ULL),((void*)545043990784ULL),value1);
stats[528]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545063485440ULL),((void*)545045039360ULL),((void*)545037122816ULL));
stats[529]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000528;}
stats[530]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000529;}
{struct Submit submit={5,6000,0,3,0,0,18446743528410379264ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000529;stats[0]++;stats[1]+=3;}
stats[531]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063748096ULL,786432UL))return 2000530;
stats[532]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545043990784ULL),((void*)545063748096ULL),((void*)545037122816ULL),((void*)548112830464ULL));
stats[533]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037122816ULL),((void*)545043990784ULL),value1);
stats[534]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545044777216ULL),((void*)545042024704ULL),((void*)545043990784ULL),((void*)545037122816ULL),((void*)545037116672ULL),value1);
stats[535]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545042024704ULL),((void*)545044777216ULL),value1);
stats[536]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545043990784ULL),((void*)545042024704ULL),((void*)545037113600ULL),((void*)545036924928ULL));
stats[537]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545063485440ULL),((void*)545043990784ULL),((void*)545036924928ULL));
stats[538]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000537;}
stats[539]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000538;}
{struct Submit submit={5,6000,0,6,0,0,18446743528410381312ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000538;stats[0]++;stats[1]+=6;}
stats[540]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,6291456UL))return 2000539;
stats[541]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545069974016ULL),((void*)545063682560ULL),((void*)545036924928ULL),((void*)548214247424ULL),((void*)545036908032ULL),((void*)545037122816ULL));
stats[542]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000541;}
stats[543]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545036924928ULL),((void*)545037122816ULL));
stats[544]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545036906496ULL),((void*)545037122816ULL));
stats[545]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545069974016ULL)[r];unsigned b=((const unsigned*)545069974016ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000544;}
{struct Submit submit={5,6000,0,3,0,0,18446743539793560576ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000544;stats[0]++;stats[1]+=3;}
stats[546]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545070236416ULL)[r];unsigned b=((const unsigned*)545070236416ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000545;}
{struct Submit submit={5,6000,0,3,0,0,18446743539793562624ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000545;stats[0]++;stats[1]+=3;}
stats[547]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545070498816ULL)[r];unsigned b=((const unsigned*)545070498816ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000546;}
{struct Submit submit={5,6000,0,3,0,0,18446743539793564672ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000546;stats[0]++;stats[1]+=3;}
stats[548]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063485440ULL,393216UL))return 2000547;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545063485440ULL),393216UL);
stats[549]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063878656ULL,393216UL))return 2000548;
stats[550]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064271872ULL,786432UL))return 2000549;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023533056ULL),((void*)545064271872ULL),786432UL);
stats[551]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545042024704ULL),((void*)545022746624ULL),((void*)545063878656ULL),((void*)545037122816ULL),((void*)545036924928ULL),((void*)548112846848ULL));
stats[552]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545043990784ULL),((void*)545023533056ULL),((void*)545036906496ULL),((void*)548112838656ULL));
stats[553]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long))545139576832ULL)(((void*)545036924928ULL),((void*)545042024704ULL),((void*)545043990784ULL),value1);
stats[554]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139572736ULL)(((void*)545045563648ULL),((void*)545044777216ULL),((void*)545042024704ULL),((void*)545043990784ULL),((void*)545036924928ULL),((void*)545037119744ULL),value1);
stats[555]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545042024704ULL),((void*)545045563648ULL),value1);
stats[556]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545042024704ULL),((void*)545036924928ULL));
stats[557]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000556;}
stats[558]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000557;}
{struct Submit submit={5,6000,0,3,0,0,18446743539793566720ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000557;stats[0]++;stats[1]+=3;}
stats[559]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,131072UL))return 2000558;
stats[560]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545041369344ULL),((void*)545063682560ULL),((void*)545036924928ULL),((void*)548112826368ULL));
stats[561]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545041500416ULL),((void*)545041369344ULL),value1);
stats[562]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545041369344ULL),((void*)545041500416ULL),((void*)545041238272ULL),((void*)545036908288ULL));
stats[563]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545041238272ULL),((void*)545041369344ULL),value1);
stats[564]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545063485440ULL),((void*)545041238272ULL),((void*)545036924928ULL));
stats[565]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000564;}
stats[566]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000565;}
{struct Submit submit={5,6000,0,3,0,0,18446743539793568768ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000565;stats[0]++;stats[1]+=3;}
stats[567]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063551488ULL,786432UL))return 2000566;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022812672ULL),((void*)545063551488ULL),786432UL);
stats[568]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545042024704ULL),((void*)545022812672ULL),((void*)545036924928ULL),((void*)548112818176ULL));
stats[569]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545036924928ULL),((void*)545042024704ULL),value1);
stats[570]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545043990784ULL),((void*)545045563648ULL),((void*)545042024704ULL),((void*)545036924928ULL),((void*)545037124096ULL),((void*)545037123840ULL),value1);
stats[571]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545042024704ULL),((void*)545043990784ULL),value1);
stats[572]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545043990784ULL),((void*)545042024704ULL),value1);
stats[573]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036924928ULL),value1);
stats[574]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545036925184ULL),value0,value1);
stats[575]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545041238272ULL),((void*)545041631488ULL),value1);
stats[576]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545044777216ULL),((void*)545043990784ULL),((void*)545037093888ULL),((void*)545036924928ULL));
stats[577]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545044777216ULL),((void*)545036906496ULL));
stats[578]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000577;}
stats[579]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000578;}
{struct Submit submit={5,6000,0,3,0,0,18446743539793570816ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000578;stats[0]++;stats[1]+=3;}
stats[580]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,1310720UL))return 2000579;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022943744ULL),((void*)545063682560ULL),1310720UL);
stats[581]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233993728ULL)(((void*)545043990784ULL),((void*)545022943744ULL),((void*)545036906496ULL),((void*)548223426560ULL));
stats[582]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139675136ULL)(((void*)545037110528ULL),((void*)545043990784ULL),value1);
stats[583]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139671040ULL)(((void*)545036906496ULL),((void*)545043990784ULL),value1);
stats[584]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139666944ULL)(((void*)545036907008ULL),((void*)545043990784ULL),value1);
stats[585]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139662848ULL)(((void*)545045301504ULL),((void*)545043990784ULL),((void*)545037110528ULL),((void*)545037106176ULL),value1);
stats[586]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139658752ULL)(((void*)545041369344ULL),((void*)545043990784ULL),((void*)545036906496ULL),((void*)545037106688ULL),value1);
stats[587]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545046350080ULL),((void*)545045301504ULL),((void*)545930379264ULL),value1,value0);
stats[588]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long,long long))545139650560ULL)(((void*)546486992896ULL),((void*)545041369344ULL),((void*)545930379264ULL),((void*)545043990784ULL),((void*)545036907008ULL),value0,value1);
stats[589]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545043990784ULL),((void*)545046350080ULL),((void*)546486992896ULL),((void*)545036925184ULL),((void*)545036924928ULL));
stats[590]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545045039360ULL),((void*)545043990784ULL),value1);
stats[591]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545063485440ULL),((void*)545045039360ULL),((void*)545037106176ULL));
stats[592]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000591;}
stats[593]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000592;}
{struct Submit submit={5,6000,0,3,0,0,18446743539793572864ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000592;stats[0]++;stats[1]+=3;}
stats[594]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063748096ULL,786432UL))return 2000593;
stats[595]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545043990784ULL),((void*)545063748096ULL),((void*)545037106176ULL),((void*)548111745024ULL));
stats[596]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037106176ULL),((void*)545043990784ULL),value1);
stats[597]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545044777216ULL),((void*)545042024704ULL),((void*)545043990784ULL),((void*)545037106176ULL),((void*)545037100032ULL),value1);
stats[598]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545042024704ULL),((void*)545044777216ULL),value1);
stats[599]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545043990784ULL),((void*)545042024704ULL),((void*)545037096960ULL),((void*)545036924928ULL));
stats[600]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545063485440ULL),((void*)545043990784ULL),((void*)545036924928ULL));
stats[601]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000600;}
stats[602]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000601;}
{struct Submit submit={5,6000,0,6,0,0,18446743539793574912ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000601;stats[0]++;stats[1]+=6;}
stats[603]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,6291456UL))return 2000602;
stats[604]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545069974016ULL),((void*)545063682560ULL),((void*)545036924928ULL),((void*)548214198272ULL),((void*)545036908544ULL),((void*)545037106176ULL));
stats[605]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000604;}
stats[606]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545036924928ULL),((void*)545037106176ULL));
stats[607]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545036906496ULL),((void*)545037106176ULL));
stats[608]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545069974016ULL)[r];unsigned b=((const unsigned*)545069974016ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000607;}
{struct Submit submit={5,6000,0,3,0,0,18446743539793576960ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000607;stats[0]++;stats[1]+=3;}
stats[609]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545070236416ULL)[r];unsigned b=((const unsigned*)545070236416ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000608;}
{struct Submit submit={5,6000,0,3,0,0,18446743539793579008ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000608;stats[0]++;stats[1]+=3;}
stats[610]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545070498816ULL)[r];unsigned b=((const unsigned*)545070498816ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000609;}
{struct Submit submit={5,6000,0,3,0,0,18446743539793581056ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000609;stats[0]++;stats[1]+=3;}
stats[611]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063485440ULL,393216UL))return 2000610;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545063485440ULL),393216UL);
stats[612]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063878656ULL,393216UL))return 2000611;
stats[613]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064271872ULL,786432UL))return 2000612;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023533056ULL),((void*)545064271872ULL),786432UL);
stats[614]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545042024704ULL),((void*)545022746624ULL),((void*)545063878656ULL),((void*)545037106176ULL),((void*)545036924928ULL),((void*)548112809984ULL));
stats[615]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545043990784ULL),((void*)545023533056ULL),((void*)545036906496ULL),((void*)548111753216ULL));
stats[616]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long))545139576832ULL)(((void*)545036924928ULL),((void*)545042024704ULL),((void*)545043990784ULL),value1);
stats[617]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139572736ULL)(((void*)545045563648ULL),((void*)545044777216ULL),((void*)545042024704ULL),((void*)545043990784ULL),((void*)545036924928ULL),((void*)545037103104ULL),value1);
stats[618]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545042024704ULL),((void*)545045563648ULL),value1);
stats[619]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545042024704ULL),((void*)545036924928ULL));
stats[620]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000619;}
stats[621]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000620;}
{struct Submit submit={5,6000,0,3,0,0,18446743539793583104ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000620;stats[0]++;stats[1]+=3;}
stats[622]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,131072UL))return 2000621;
stats[623]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545041369344ULL),((void*)545063682560ULL),((void*)545036924928ULL),((void*)548111740928ULL));
stats[624]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545041500416ULL),((void*)545041369344ULL),value1);
stats[625]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545041631488ULL),((void*)545041500416ULL),((void*)545041238272ULL),((void*)545036908800ULL));
stats[626]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545041238272ULL),((void*)545041631488ULL),value1);
stats[627]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545063485440ULL),((void*)545041238272ULL),((void*)545036924928ULL));
stats[628]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000627;}
stats[629]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000628;}
{struct Submit submit={5,6000,0,3,0,0,18446743539793585152ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000628;stats[0]++;stats[1]+=3;}
stats[630]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063551488ULL,786432UL))return 2000629;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022812672ULL),((void*)545063551488ULL),786432UL);
stats[631]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545042024704ULL),((void*)545022812672ULL),((void*)545036924928ULL),((void*)548111732736ULL));
stats[632]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545036924928ULL),((void*)545042024704ULL),value1);
stats[633]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545043990784ULL),((void*)545045563648ULL),((void*)545042024704ULL),((void*)545036924928ULL),((void*)545037107456ULL),((void*)545037107200ULL),value1);
stats[634]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545042024704ULL),((void*)545043990784ULL),value1);
stats[635]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545043990784ULL),((void*)545042024704ULL),value1);
stats[636]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036924928ULL),value1);
stats[637]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545036925184ULL),value0,value1);
stats[638]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545041238272ULL),((void*)545041762560ULL),value1);
stats[639]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545044777216ULL),((void*)545043990784ULL),((void*)545037076224ULL),((void*)545036924928ULL));
stats[640]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545044777216ULL),((void*)545036906496ULL));
stats[641]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000640;}
stats[642]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000641;}
{struct Submit submit={5,6000,0,3,0,0,18446743539793587200ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000641;stats[0]++;stats[1]+=3;}
stats[643]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,2621440UL))return 2000642;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022943744ULL),((void*)545063682560ULL),2621440UL);
stats[644]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233596416ULL)(((void*)545043990784ULL),((void*)545022943744ULL),((void*)545036906496ULL),((void*)548223406080ULL));
stats[645]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139326976ULL)(((void*)545040124160ULL),((void*)545043990784ULL),value1);
stats[646]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139322880ULL)(((void*)545036906496ULL),((void*)545043990784ULL),value1);
stats[647]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139318784ULL)(((void*)545036907008ULL),((void*)545043990784ULL),value1);
stats[648]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139314688ULL)(((void*)545046612224ULL),((void*)545043990784ULL),((void*)545040124160ULL),((void*)545037088512ULL),value1);
stats[649]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139310592ULL)(((void*)545041369344ULL),((void*)545043990784ULL),((void*)545036906496ULL),((void*)545037089536ULL),value1);
stats[650]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139306496ULL)(((void*)545048709376ULL),((void*)545046612224ULL),((void*)545546043392ULL),value1,value0);
stats[651]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long,long long))545139302400ULL)(((void*)545997291520ULL),((void*)545041369344ULL),((void*)545546043392ULL),((void*)545043990784ULL),((void*)545036907008ULL),value0,value1);
stats[652]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139290112ULL)(((void*)545043990784ULL),((void*)545048709376ULL),((void*)545997291520ULL),((void*)545036925184ULL),((void*)545036924928ULL));
stats[653]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139286016ULL)(((void*)545046087936ULL),((void*)545043990784ULL),value1);
stats[654]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139281920ULL)(((void*)545047136512ULL),((void*)545043990784ULL),value1);
stats[655]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545063485440ULL),((void*)545046087936ULL),((void*)545036925184ULL));
stats[656]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545063747840ULL),((void*)545047136512ULL),((void*)545037088512ULL));
stats[657]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000656;}
stats[658]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,262400ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000657;}
stats[659]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000658;}
{struct Submit submit={5,6000,0,3,0,0,18446743539793589248ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000658;stats[0]++;stats[1]+=3;}
stats[660]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545063747840ULL)[r];unsigned b=((const unsigned*)545063747840ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000659;}
{struct Submit submit={5,6000,0,3,0,0,18446743539793591296ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000659;stats[0]++;stats[1]+=3;}
stats[661]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064010240ULL,393216UL))return 2000660;
stats[662]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064403456ULL,393216UL))return 2000661;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545064403456ULL),393216UL);
stats[663]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545043990784ULL),((void*)545064010240ULL),((void*)545022746624ULL),((void*)545036925184ULL),((void*)545037088512ULL),((void*)548074041344ULL));
stats[664]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037088512ULL),((void*)545043990784ULL),value1);
stats[665]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545044777216ULL),((void*)545042024704ULL),((void*)545043990784ULL),((void*)545037088512ULL),((void*)545037082368ULL),value1);
stats[666]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545042024704ULL),((void*)545044777216ULL),value1);
stats[667]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545043990784ULL),((void*)545042024704ULL),((void*)545037079296ULL),((void*)545036924928ULL));
stats[668]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545063485440ULL),((void*)545043990784ULL),((void*)545036924928ULL));
stats[669]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000668;}
stats[670]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000669;}
{struct Submit submit={5,6000,0,6,0,0,18446743538696225792ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000669;stats[0]++;stats[1]+=6;}
stats[671]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,6291456UL))return 2000670;
stats[672]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545069974016ULL),((void*)545063682560ULL),((void*)545036924928ULL),((void*)548212785152ULL),((void*)545036909056ULL),((void*)545037088512ULL));
stats[673]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000672;}
stats[674]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545036924928ULL),((void*)545037088512ULL));
stats[675]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545037089536ULL),((void*)545037088512ULL));
stats[676]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545069974016ULL)[r];unsigned b=((const unsigned*)545069974016ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000675;}
{struct Submit submit={5,6000,0,3,0,0,18446743538696227840ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000675;stats[0]++;stats[1]+=3;}
stats[677]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545070236416ULL)[r];unsigned b=((const unsigned*)545070236416ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000676;}
{struct Submit submit={5,6000,0,3,0,0,18446743538696229888ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000676;stats[0]++;stats[1]+=3;}
stats[678]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545070498816ULL)[r];unsigned b=((const unsigned*)545070498816ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000677;}
{struct Submit submit={5,6000,0,3,0,0,18446743538696231936ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000677;stats[0]++;stats[1]+=3;}
stats[679]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063485440ULL,393216UL))return 2000678;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545063485440ULL),393216UL);
stats[680]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063878656ULL,393216UL))return 2000679;
stats[681]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064271872ULL,786432UL))return 2000680;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023533056ULL),((void*)545064271872ULL),786432UL);
stats[682]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545042024704ULL),((void*)545022746624ULL),((void*)545063878656ULL),((void*)545037088512ULL),((void*)545036924928ULL),((void*)548111724544ULL));
stats[683]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545043990784ULL),((void*)545023533056ULL),((void*)545037089536ULL),((void*)548074049536ULL));
stats[684]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long))545139576832ULL)(((void*)545036924928ULL),((void*)545042024704ULL),((void*)545043990784ULL),value1);
stats[685]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139572736ULL)(((void*)545045563648ULL),((void*)545044777216ULL),((void*)545042024704ULL),((void*)545043990784ULL),((void*)545036924928ULL),((void*)545037085440ULL),value1);
stats[686]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545042024704ULL),((void*)545045563648ULL),value1);
stats[687]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545042024704ULL),((void*)545036924928ULL));
stats[688]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000687;}
stats[689]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000688;}
{struct Submit submit={5,6000,0,3,0,0,18446743538696233984ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000688;stats[0]++;stats[1]+=3;}
stats[690]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,131072UL))return 2000689;
stats[691]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545041369344ULL),((void*)545063682560ULL),((void*)545036924928ULL),((void*)548072067072ULL));
stats[692]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545041500416ULL),((void*)545041369344ULL),value1);
stats[693]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545041369344ULL),((void*)545041500416ULL),((void*)545041238272ULL),((void*)545036909312ULL));
stats[694]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545041238272ULL),((void*)545041369344ULL),value1);
stats[695]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545063485440ULL),((void*)545041238272ULL),((void*)545036924928ULL));
stats[696]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000695;}
stats[697]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000696;}
{struct Submit submit={5,6000,0,3,0,0,18446743538696236032ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000696;stats[0]++;stats[1]+=3;}
stats[698]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063551488ULL,786432UL))return 2000697;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022812672ULL),((void*)545063551488ULL),786432UL);
stats[699]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545042024704ULL),((void*)545022812672ULL),((void*)545036924928ULL),((void*)548072460288ULL));
stats[700]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545036924928ULL),((void*)545042024704ULL),value1);
stats[701]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545043990784ULL),((void*)545045563648ULL),((void*)545042024704ULL),((void*)545036924928ULL),((void*)545037090816ULL),((void*)545037090560ULL),value1);
stats[702]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545042024704ULL),((void*)545043990784ULL),value1);
stats[703]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545043990784ULL),((void*)545042024704ULL),value1);
stats[704]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036924928ULL),value1);
stats[705]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545036925184ULL),value0,value1);
stats[706]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545041238272ULL),((void*)545041893632ULL),value1);
stats[707]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545044777216ULL),((void*)545043990784ULL),((void*)545037059584ULL),((void*)545036924928ULL));
stats[708]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545044777216ULL),((void*)545036906496ULL));
stats[709]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000708;}
stats[710]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000709;}
{struct Submit submit={5,6000,0,3,0,0,18446743538696238080ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000709;stats[0]++;stats[1]+=3;}
stats[711]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,1310720UL))return 2000710;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022943744ULL),((void*)545063682560ULL),1310720UL);
stats[712]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233993728ULL)(((void*)545043990784ULL),((void*)545022943744ULL),((void*)545036906496ULL),((void*)548223393792ULL));
stats[713]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139675136ULL)(((void*)545040124160ULL),((void*)545043990784ULL),value1);
stats[714]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139671040ULL)(((void*)545037059584ULL),((void*)545043990784ULL),value1);
stats[715]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139666944ULL)(((void*)545037060096ULL),((void*)545043990784ULL),value1);
stats[716]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139662848ULL)(((void*)545045301504ULL),((void*)545043990784ULL),((void*)545040124160ULL),((void*)545037071872ULL),value1);
stats[717]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139658752ULL)(((void*)545041369344ULL),((void*)545043990784ULL),((void*)545037059584ULL),((void*)545037072384ULL),value1);
stats[718]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545046350080ULL),((void*)545045301504ULL),((void*)545930379264ULL),value1,value0);
stats[719]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long,long long))545139650560ULL)(((void*)545996767232ULL),((void*)545041369344ULL),((void*)545930379264ULL),((void*)545043990784ULL),((void*)545037060096ULL),value0,value1);
stats[720]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545043990784ULL),((void*)545046350080ULL),((void*)545996767232ULL),((void*)545036925184ULL),((void*)545036924928ULL));
stats[721]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545045039360ULL),((void*)545043990784ULL),value1);
stats[722]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545063485440ULL),((void*)545045039360ULL),((void*)545037071872ULL));
stats[723]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000722;}
stats[724]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000723;}
{struct Submit submit={5,6000,0,3,0,0,18446743538696240128ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000723;stats[0]++;stats[1]+=3;}
stats[725]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063748096ULL,786432UL))return 2000724;
stats[726]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545043990784ULL),((void*)545063748096ULL),((void*)545037071872ULL),((void*)548074016768ULL));
stats[727]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037071872ULL),((void*)545043990784ULL),value1);
stats[728]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545044777216ULL),((void*)545042024704ULL),((void*)545043990784ULL),((void*)545037071872ULL),((void*)545037065728ULL),value1);
stats[729]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545043990784ULL),((void*)545044777216ULL),value1);
stats[730]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545041369344ULL),((void*)545043990784ULL),((void*)545037062656ULL),((void*)545036924928ULL));
stats[731]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545063485440ULL),((void*)545041369344ULL),((void*)545036924928ULL));
stats[732]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000731;}
stats[733]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000732;}
{struct Submit submit={5,6000,0,6,0,0,18446743538696242176ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000732;stats[0]++;stats[1]+=6;}
stats[734]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,6291456UL))return 2000733;
stats[735]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545069974016ULL),((void*)545063682560ULL),((void*)545036924928ULL),((void*)548113629184ULL),((void*)545036909568ULL),((void*)545037071872ULL));
stats[736]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000735;}
stats[737]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545036924928ULL),((void*)545037071872ULL));
stats[738]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545036906496ULL),((void*)545037071872ULL));
stats[739]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545069974016ULL)[r];unsigned b=((const unsigned*)545069974016ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000738;}
{struct Submit submit={5,6000,0,3,0,0,18446743538696244224ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000738;stats[0]++;stats[1]+=3;}
stats[740]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545070236416ULL)[r];unsigned b=((const unsigned*)545070236416ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000739;}
{struct Submit submit={5,6000,0,3,0,0,18446743538696246272ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000739;stats[0]++;stats[1]+=3;}
stats[741]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545070498816ULL)[r];unsigned b=((const unsigned*)545070498816ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000740;}
{struct Submit submit={5,6000,0,3,0,0,18446743538696248320ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000740;stats[0]++;stats[1]+=3;}
stats[742]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063485440ULL,393216UL))return 2000741;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545063485440ULL),393216UL);
stats[743]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063878656ULL,393216UL))return 2000742;
stats[744]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064271872ULL,786432UL))return 2000743;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023533056ULL),((void*)545064271872ULL),786432UL);
stats[745]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545043990784ULL),((void*)545022746624ULL),((void*)545063878656ULL),((void*)545037071872ULL),((void*)545036924928ULL),((void*)548074033152ULL));
stats[746]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545041369344ULL),((void*)545023533056ULL),((void*)545036906496ULL),((void*)548074024960ULL));
stats[747]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long))545139576832ULL)(((void*)545036924928ULL),((void*)545043990784ULL),((void*)545041369344ULL),value1);
stats[748]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139572736ULL)(((void*)545045563648ULL),((void*)545044777216ULL),((void*)545043990784ULL),((void*)545041369344ULL),((void*)545036924928ULL),((void*)545037068800ULL),value1);
stats[749]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545041369344ULL),((void*)545045563648ULL),value1);
stats[750]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545041369344ULL),((void*)545036924928ULL));
stats[751]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000750;}
stats[752]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000751;}
{struct Submit submit={5,6000,0,3,0,0,18446743538696250368ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000751;stats[0]++;stats[1]+=3;}
stats[753]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,131072UL))return 2000752;
stats[754]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545041369344ULL),((void*)545063682560ULL),((void*)545036924928ULL),((void*)548073615360ULL));
stats[755]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545041500416ULL),((void*)545041369344ULL),value1);
stats[756]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545041369344ULL),((void*)545041500416ULL),((void*)545041238272ULL),((void*)545036909824ULL));
stats[757]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545041238272ULL),((void*)545041369344ULL),value1);
stats[758]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545063485440ULL),((void*)545041238272ULL),((void*)545036924928ULL));
stats[759]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000758;}
stats[760]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000759;}
{struct Submit submit={5,6000,0,3,0,0,18446743538696252416ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000759;stats[0]++;stats[1]+=3;}
stats[761]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063551488ULL,786432UL))return 2000760;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022812672ULL),((void*)545063551488ULL),786432UL);
stats[762]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545043990784ULL),((void*)545022812672ULL),((void*)545036924928ULL),((void*)548074008576ULL));
stats[763]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545036924928ULL),((void*)545043990784ULL),value1);
stats[764]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545044777216ULL),((void*)545045563648ULL),((void*)545043990784ULL),((void*)545036924928ULL),((void*)545037073152ULL),((void*)545037072896ULL),value1);
stats[765]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545043990784ULL),((void*)545044777216ULL),value1);
stats[766]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545041238272ULL),((void*)545043990784ULL),value1);
stats[767]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036924928ULL),value1);
stats[768]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545036925184ULL),value0,value1);
stats[769]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545042024704ULL),((void*)545037502720ULL),value1);
stats[770]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545044777216ULL),((void*)545041238272ULL),((void*)545037042944ULL),((void*)545036924928ULL));
stats[771]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545044777216ULL),((void*)545037042944ULL));
stats[772]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000771;}
stats[773]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000772;}
{struct Submit submit={5,6000,0,3,0,0,18446743538696254464ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000772;stats[0]++;stats[1]+=3;}
stats[774]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,1310720UL))return 2000773;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022943744ULL),((void*)545063682560ULL),1310720UL);
stats[775]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233993728ULL)(((void*)545044777216ULL),((void*)545022943744ULL),((void*)545037042944ULL),((void*)548223307776ULL));
stats[776]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139675136ULL)(((void*)545040124160ULL),((void*)545044777216ULL),value1);
stats[777]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139671040ULL)(((void*)545037042944ULL),((void*)545044777216ULL),value1);
stats[778]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139666944ULL)(((void*)545037043456ULL),((void*)545044777216ULL),value1);
stats[779]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139662848ULL)(((void*)545046087936ULL),((void*)545044777216ULL),((void*)545040124160ULL),((void*)545037055232ULL),value1);
stats[780]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139658752ULL)(((void*)545037502720ULL),((void*)545044777216ULL),((void*)545037042944ULL),((void*)545037055744ULL),value1);
stats[781]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545047136512ULL),((void*)545046087936ULL),((void*)545930379264ULL),value1,value0);
stats[782]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long,long long))545139650560ULL)(((void*)545995194368ULL),((void*)545037502720ULL),((void*)545930379264ULL),((void*)545044777216ULL),((void*)545037043456ULL),value0,value1);
stats[783]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545044777216ULL),((void*)545047136512ULL),((void*)545995194368ULL),((void*)545036925184ULL),((void*)545036924928ULL));
stats[784]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545045825792ULL),((void*)545044777216ULL),value1);
stats[785]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545063485440ULL),((void*)545045825792ULL),((void*)545037055232ULL));
stats[786]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000785;}
stats[787]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000786;}
{struct Submit submit={5,6000,0,3,0,0,18446743538696256512ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000786;stats[0]++;stats[1]+=3;}
stats[788]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063748096ULL,786432UL))return 2000787;
stats[789]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545041238272ULL),((void*)545063748096ULL),((void*)545037055232ULL),((void*)548073984000ULL));
stats[790]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037055232ULL),((void*)545041238272ULL),value1);
stats[791]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545044777216ULL),((void*)545043990784ULL),((void*)545041238272ULL),((void*)545037055232ULL),((void*)545037049088ULL),value1);
stats[792]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545043990784ULL),((void*)545044777216ULL),value1);
stats[793]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545041238272ULL),((void*)545043990784ULL),((void*)545037046016ULL),((void*)545036924928ULL));
stats[794]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545063485440ULL),((void*)545041238272ULL),((void*)545036924928ULL));
stats[795]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000794;}
stats[796]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000795;}
{struct Submit submit={5,6000,0,6,0,0,18446743536664183808ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000795;stats[0]++;stats[1]+=6;}
stats[797]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,6291456UL))return 2000796;
stats[798]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545069974016ULL),((void*)545063682560ULL),((void*)545036924928ULL),((void*)548113580032ULL),((void*)545036910080ULL),((void*)545037055232ULL));
stats[799]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000798;}
stats[800]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545036924928ULL),((void*)545037055232ULL));
stats[801]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545036906496ULL),((void*)545037055232ULL));
stats[802]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545069974016ULL)[r];unsigned b=((const unsigned*)545069974016ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000801;}
{struct Submit submit={5,6000,0,3,0,0,18446743536664185856ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000801;stats[0]++;stats[1]+=3;}
stats[803]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545070236416ULL)[r];unsigned b=((const unsigned*)545070236416ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000802;}
{struct Submit submit={5,6000,0,3,0,0,18446743536664187904ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000802;stats[0]++;stats[1]+=3;}
stats[804]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545070498816ULL)[r];unsigned b=((const unsigned*)545070498816ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000803;}
{struct Submit submit={5,6000,0,3,0,0,18446743536664189952ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000803;stats[0]++;stats[1]+=3;}
stats[805]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063485440ULL,393216UL))return 2000804;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545063485440ULL),393216UL);
stats[806]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063878656ULL,393216UL))return 2000805;
stats[807]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064271872ULL,786432UL))return 2000806;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023533056ULL),((void*)545064271872ULL),786432UL);
stats[808]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545043990784ULL),((void*)545022746624ULL),((void*)545063878656ULL),((void*)545037055232ULL),((void*)545036924928ULL),((void*)548074000384ULL));
stats[809]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545041238272ULL),((void*)545023533056ULL),((void*)545036906496ULL),((void*)548073992192ULL));
stats[810]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long))545139576832ULL)(((void*)545036924928ULL),((void*)545043990784ULL),((void*)545041238272ULL),value1);
stats[811]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139572736ULL)(((void*)545045563648ULL),((void*)545044777216ULL),((void*)545043990784ULL),((void*)545041238272ULL),((void*)545036924928ULL),((void*)545037052160ULL),value1);
stats[812]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545041238272ULL),((void*)545045563648ULL),value1);
stats[813]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545041238272ULL),((void*)545036924928ULL));
stats[814]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000813;}
stats[815]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000814;}
{struct Submit submit={5,6000,0,3,0,0,18446743536664192000ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000814;stats[0]++;stats[1]+=3;}
stats[816]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,131072UL))return 2000815;
stats[817]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545037502720ULL),((void*)545063682560ULL),((void*)545036924928ULL),((void*)548073979904ULL));
stats[818]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545042155776ULL),((void*)545037502720ULL),value1);
stats[819]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545037502720ULL),((void*)545042155776ULL),((void*)545042024704ULL),((void*)545036910336ULL));
stats[820]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545043990784ULL),((void*)545037502720ULL),value1);
stats[821]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545063485440ULL),((void*)545043990784ULL),((void*)545036924928ULL));
stats[822]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000821;}
stats[823]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000822;}
{struct Submit submit={5,6000,0,3,0,0,18446743536664194048ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000822;stats[0]++;stats[1]+=3;}
stats[824]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063551488ULL,786432UL))return 2000823;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022812672ULL),((void*)545063551488ULL),786432UL);
stats[825]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545041238272ULL),((void*)545022812672ULL),((void*)545036924928ULL),((void*)548073971712ULL));
stats[826]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545036924928ULL),((void*)545041238272ULL),value1);
stats[827]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545042024704ULL),((void*)545045563648ULL),((void*)545041238272ULL),((void*)545036924928ULL),((void*)545037056512ULL),((void*)545037056256ULL),value1);
stats[828]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545041238272ULL),((void*)545042024704ULL),value1);
stats[829]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545042024704ULL),((void*)545041238272ULL),value1);
stats[830]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036924928ULL),value1);
stats[831]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545036925184ULL),value0,value1);
stats[832]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545037502720ULL),((void*)545037633792ULL),value1);
stats[833]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545043990784ULL),((void*)545042024704ULL),((void*)545037026304ULL),((void*)545036924928ULL));
stats[834]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545043990784ULL),((void*)545037026304ULL));
stats[835]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000834;}
stats[836]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000835;}
{struct Submit submit={5,6000,0,3,0,0,18446743536664196096ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000835;stats[0]++;stats[1]+=3;}
stats[837]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,1310720UL))return 2000836;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022943744ULL),((void*)545063682560ULL),1310720UL);
stats[838]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233993728ULL)(((void*)545043990784ULL),((void*)545022943744ULL),((void*)545037026304ULL),((void*)548223295488ULL));
stats[839]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139675136ULL)(((void*)545036906496ULL),((void*)545043990784ULL),value1);
stats[840]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139671040ULL)(((void*)545037026304ULL),((void*)545043990784ULL),value1);
stats[841]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139666944ULL)(((void*)545037026816ULL),((void*)545043990784ULL),value1);
stats[842]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139662848ULL)(((void*)545045301504ULL),((void*)545043990784ULL),((void*)545036906496ULL),((void*)545037038592ULL),value1);
stats[843]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139658752ULL)(((void*)545037633792ULL),((void*)545043990784ULL),((void*)545037026304ULL),((void*)545037039104ULL),value1);
stats[844]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545046350080ULL),((void*)545045301504ULL),((void*)545930379264ULL),value1,value0);
stats[845]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long,long long))545139650560ULL)(((void*)545994670080ULL),((void*)545037633792ULL),((void*)545930379264ULL),((void*)545043990784ULL),((void*)545037026816ULL),value0,value1);
stats[846]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545043990784ULL),((void*)545046350080ULL),((void*)545994670080ULL),((void*)545036925184ULL),((void*)545036924928ULL));
stats[847]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545045039360ULL),((void*)545043990784ULL),value1);
stats[848]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545063485440ULL),((void*)545045039360ULL),((void*)545037038592ULL));
stats[849]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000848;}
stats[850]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000849;}
{struct Submit submit={5,6000,0,3,0,0,18446743536664198144ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000849;stats[0]++;stats[1]+=3;}
stats[851]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063748096ULL,786432UL))return 2000850;
stats[852]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545042024704ULL),((void*)545063748096ULL),((void*)545037038592ULL),((void*)548073947136ULL));
stats[853]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037038592ULL),((void*)545042024704ULL),value1);
stats[854]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545043990784ULL),((void*)545041238272ULL),((void*)545042024704ULL),((void*)545037038592ULL),((void*)545037032448ULL),value1);
stats[855]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545041238272ULL),((void*)545043990784ULL),value1);
stats[856]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545042024704ULL),((void*)545041238272ULL),((void*)545037029376ULL),((void*)545036924928ULL));
stats[857]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545063485440ULL),((void*)545042024704ULL),((void*)545036924928ULL));
stats[858]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000857;}
stats[859]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000858;}
{struct Submit submit={5,6000,0,6,0,0,18446743536664200192ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000858;stats[0]++;stats[1]+=6;}
stats[860]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,6291456UL))return 2000859;
stats[861]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545069974016ULL),((void*)545063682560ULL),((void*)545036924928ULL),((void*)548113530880ULL),((void*)545036910592ULL),((void*)545037038592ULL));
stats[862]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000861;}
stats[863]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545036924928ULL),((void*)545037038592ULL));
stats[864]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545036906496ULL),((void*)545037038592ULL));
stats[865]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545069974016ULL)[r];unsigned b=((const unsigned*)545069974016ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000864;}
{struct Submit submit={5,6000,0,3,0,0,18446743536664202240ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000864;stats[0]++;stats[1]+=3;}
stats[866]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545070236416ULL)[r];unsigned b=((const unsigned*)545070236416ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000865;}
{struct Submit submit={5,6000,0,3,0,0,18446743536664204288ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000865;stats[0]++;stats[1]+=3;}
stats[867]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545070498816ULL)[r];unsigned b=((const unsigned*)545070498816ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000866;}
{struct Submit submit={5,6000,0,3,0,0,18446743536664206336ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000866;stats[0]++;stats[1]+=3;}
stats[868]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063485440ULL,393216UL))return 2000867;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545063485440ULL),393216UL);
stats[869]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063878656ULL,393216UL))return 2000868;
stats[870]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064271872ULL,786432UL))return 2000869;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023533056ULL),((void*)545064271872ULL),786432UL);
stats[871]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545041238272ULL),((void*)545022746624ULL),((void*)545063878656ULL),((void*)545037038592ULL),((void*)545036924928ULL),((void*)548073963520ULL));
stats[872]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545042024704ULL),((void*)545023533056ULL),((void*)545036906496ULL),((void*)548073955328ULL));
stats[873]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long))545139576832ULL)(((void*)545036924928ULL),((void*)545041238272ULL),((void*)545042024704ULL),value1);
stats[874]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139572736ULL)(((void*)545044777216ULL),((void*)545043990784ULL),((void*)545041238272ULL),((void*)545042024704ULL),((void*)545036924928ULL),((void*)545037035520ULL),value1);
stats[875]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545043990784ULL),((void*)545044777216ULL),value1);
stats[876]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545043990784ULL),((void*)545036924928ULL));
stats[877]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000876;}
stats[878]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000877;}
{struct Submit submit={5,6000,0,3,0,0,18446743536664208384ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000877;stats[0]++;stats[1]+=3;}
stats[879]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,131072UL))return 2000878;
stats[880]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545037633792ULL),((void*)545063682560ULL),((void*)545036924928ULL),((void*)548073943040ULL));
stats[881]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545043990784ULL),((void*)545037633792ULL),value1);
stats[882]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545037633792ULL),((void*)545043990784ULL),((void*)545037502720ULL),((void*)545036910848ULL));
stats[883]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545037502720ULL),((void*)545037633792ULL),value1);
stats[884]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545063485440ULL),((void*)545037502720ULL),((void*)545036924928ULL));
stats[885]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000884;}
stats[886]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000885;}
{struct Submit submit={5,6000,0,3,0,0,18446743536664210432ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000885;stats[0]++;stats[1]+=3;}
stats[887]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063551488ULL,786432UL))return 2000886;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022812672ULL),((void*)545063551488ULL),786432UL);
stats[888]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545043990784ULL),((void*)545022812672ULL),((void*)545036924928ULL),((void*)548073934848ULL));
stats[889]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545036924928ULL),((void*)545043990784ULL),value1);
stats[890]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545041238272ULL),((void*)545044777216ULL),((void*)545043990784ULL),((void*)545036924928ULL),((void*)545037039872ULL),((void*)545037039616ULL),value1);
stats[891]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545042024704ULL),((void*)545041238272ULL),value1);
stats[892]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545041238272ULL),((void*)545042024704ULL),value1);
stats[893]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036924928ULL),value1);
stats[894]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545036925184ULL),value0,value1);
stats[895]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545037026304ULL),((void*)545037764864ULL),value1);
stats[896]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545043990784ULL),((void*)545041238272ULL),((void*)545037009664ULL),((void*)545036924928ULL));
stats[897]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545043990784ULL),((void*)545037157376ULL));
stats[898]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000897;}
stats[899]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000898;}
{struct Submit submit={5,6000,0,3,0,0,18446743536664212480ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000898;stats[0]++;stats[1]+=3;}
stats[900]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,1310720UL))return 2000899;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022943744ULL),((void*)545063682560ULL),1310720UL);
stats[901]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233993728ULL)(((void*)545043990784ULL),((void*)545022943744ULL),((void*)545037157376ULL),((void*)548223283200ULL));
stats[902]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139675136ULL)(((void*)545036906496ULL),((void*)545043990784ULL),value1);
stats[903]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139671040ULL)(((void*)545036910592ULL),((void*)545043990784ULL),value1);
stats[904]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139666944ULL)(((void*)545037009664ULL),((void*)545043990784ULL),value1);
stats[905]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139662848ULL)(((void*)545045301504ULL),((void*)545043990784ULL),((void*)545036906496ULL),((void*)545037021952ULL),value1);
stats[906]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139658752ULL)(((void*)545037502720ULL),((void*)545043990784ULL),((void*)545036910592ULL),((void*)545037022464ULL),value1);
stats[907]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545046350080ULL),((void*)545045301504ULL),((void*)545930379264ULL),value1,value0);
stats[908]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long,long long))545139650560ULL)(((void*)545994145792ULL),((void*)545037502720ULL),((void*)545930379264ULL),((void*)545043990784ULL),((void*)545037009664ULL),value0,value1);
stats[909]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545043990784ULL),((void*)545046350080ULL),((void*)545994145792ULL),((void*)545036925184ULL),((void*)545036924928ULL));
stats[910]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545045039360ULL),((void*)545043990784ULL),value1);
stats[911]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545063485440ULL),((void*)545045039360ULL),((void*)545037021952ULL));
stats[912]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000911;}
stats[913]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000912;}
{struct Submit submit={5,6000,0,3,0,0,18446743536664214528ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000912;stats[0]++;stats[1]+=3;}
stats[914]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063748096ULL,786432UL))return 2000913;
stats[915]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545041238272ULL),((void*)545063748096ULL),((void*)545037021952ULL),((void*)548073910272ULL));
stats[916]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037021952ULL),((void*)545041238272ULL),value1);
stats[917]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545043990784ULL),((void*)545042024704ULL),((void*)545041238272ULL),((void*)545037021952ULL),((void*)545037015808ULL),value1);
stats[918]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545041238272ULL),((void*)545043990784ULL),value1);
stats[919]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545042024704ULL),((void*)545041238272ULL),((void*)545037012736ULL),((void*)545036924928ULL));
stats[920]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545063485440ULL),((void*)545042024704ULL),((void*)545036924928ULL));
stats[921]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000920;}
stats[922]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000921;}
{struct Submit submit={5,6000,0,6,0,0,18446743545349506048ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000921;stats[0]++;stats[1]+=6;}
stats[923]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,6291456UL))return 2000922;
stats[924]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545069974016ULL),((void*)545063682560ULL),((void*)545036924928ULL),((void*)548113481728ULL),((void*)545036911104ULL),((void*)545037021952ULL));
stats[925]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000924;}
stats[926]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545036924928ULL),((void*)545037021952ULL));
stats[927]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545037157376ULL),((void*)545037021952ULL));
stats[928]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545069974016ULL)[r];unsigned b=((const unsigned*)545069974016ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000927;}
{struct Submit submit={5,6000,0,3,0,0,18446743545349508096ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000927;stats[0]++;stats[1]+=3;}
stats[929]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545070236416ULL)[r];unsigned b=((const unsigned*)545070236416ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000928;}
{struct Submit submit={5,6000,0,3,0,0,18446743545349510144ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000928;stats[0]++;stats[1]+=3;}
stats[930]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545070498816ULL)[r];unsigned b=((const unsigned*)545070498816ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000929;}
{struct Submit submit={5,6000,0,3,0,0,18446743545349512192ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000929;stats[0]++;stats[1]+=3;}
stats[931]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063485440ULL,393216UL))return 2000930;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545063485440ULL),393216UL);
stats[932]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063878656ULL,393216UL))return 2000931;
stats[933]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064271872ULL,786432UL))return 2000932;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023533056ULL),((void*)545064271872ULL),786432UL);
stats[934]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545041238272ULL),((void*)545022746624ULL),((void*)545063878656ULL),((void*)545037021952ULL),((void*)545036924928ULL),((void*)548073926656ULL));
stats[935]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545042024704ULL),((void*)545023533056ULL),((void*)545037157376ULL),((void*)548073918464ULL));
stats[936]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long))545139576832ULL)(((void*)545036924928ULL),((void*)545041238272ULL),((void*)545042024704ULL),value1);
stats[937]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139572736ULL)(((void*)545044777216ULL),((void*)545043990784ULL),((void*)545041238272ULL),((void*)545042024704ULL),((void*)545036924928ULL),((void*)545037018880ULL),value1);
stats[938]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545043990784ULL),((void*)545044777216ULL),value1);
stats[939]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545043990784ULL),((void*)545036924928ULL));
stats[940]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000939;}
stats[941]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000940;}
{struct Submit submit={5,6000,0,3,0,0,18446743545349514240ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000940;stats[0]++;stats[1]+=3;}
stats[942]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,131072UL))return 2000941;
stats[943]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545037502720ULL),((void*)545063682560ULL),((void*)545036924928ULL),((void*)548073906176ULL));
stats[944]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545037633792ULL),((void*)545037502720ULL),value1);
stats[945]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545037764864ULL),((void*)545037633792ULL),((void*)545037026304ULL),((void*)545036911360ULL));
stats[946]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545037026304ULL),((void*)545037764864ULL),value1);
stats[947]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545063485440ULL),((void*)545037026304ULL),((void*)545036924928ULL));
stats[948]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000947;}
stats[949]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000948;}
{struct Submit submit={5,6000,0,3,0,0,18446743545349516288ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000948;stats[0]++;stats[1]+=3;}
stats[950]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063551488ULL,786432UL))return 2000949;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022812672ULL),((void*)545063551488ULL),786432UL);
stats[951]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545043990784ULL),((void*)545022812672ULL),((void*)545036924928ULL),((void*)548073897984ULL));
stats[952]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545036924928ULL),((void*)545043990784ULL),value1);
stats[953]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545041238272ULL),((void*)545044777216ULL),((void*)545043990784ULL),((void*)545036924928ULL),((void*)545037023232ULL),((void*)545037022976ULL),value1);
stats[954]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545042024704ULL),((void*)545041238272ULL),value1);
stats[955]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545041238272ULL),((void*)545042024704ULL),value1);
stats[956]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036924928ULL),value1);
stats[957]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545036925184ULL),value0,value1);
stats[958]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545037009664ULL),((void*)545037895936ULL),value1);
stats[959]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545043990784ULL),((void*)545041238272ULL),((void*)545036992000ULL),((void*)545036924928ULL));
stats[960]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545043990784ULL),((void*)545036992000ULL));
stats[961]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000960;}
stats[962]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000961;}
{struct Submit submit={5,6000,0,3,0,0,18446743545349518336ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000961;stats[0]++;stats[1]+=3;}
stats[963]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,2621440UL))return 2000962;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022943744ULL),((void*)545063682560ULL),2621440UL);
stats[964]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233596416ULL)(((void*)545043990784ULL),((void*)545022943744ULL),((void*)545036992000ULL),((void*)548214177792ULL));
stats[965]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139326976ULL)(((void*)545036906496ULL),((void*)545043990784ULL),value1);
stats[966]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139322880ULL)(((void*)545036910592ULL),((void*)545043990784ULL),value1);
stats[967]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139318784ULL)(((void*)545036911104ULL),((void*)545043990784ULL),value1);
stats[968]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139314688ULL)(((void*)545046612224ULL),((void*)545043990784ULL),((void*)545036906496ULL),((void*)545037004288ULL),value1);
stats[969]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139310592ULL)(((void*)545037502720ULL),((void*)545043990784ULL),((void*)545036910592ULL),((void*)545037005312ULL),value1);
stats[970]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139306496ULL)(((void*)545048709376ULL),((void*)545046612224ULL),((void*)545546043392ULL),value1,value0);
stats[971]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long,long long))545139302400ULL)(((void*)545966555136ULL),((void*)545037502720ULL),((void*)545546043392ULL),((void*)545043990784ULL),((void*)545036911104ULL),value0,value1);
stats[972]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139290112ULL)(((void*)545043990784ULL),((void*)545048709376ULL),((void*)545966555136ULL),((void*)545036925184ULL),((void*)545036924928ULL));
stats[973]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139286016ULL)(((void*)545046087936ULL),((void*)545043990784ULL),value1);
stats[974]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139281920ULL)(((void*)545047136512ULL),((void*)545043990784ULL),value1);
stats[975]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545063485440ULL),((void*)545046087936ULL),((void*)545036925184ULL));
stats[976]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545063747840ULL),((void*)545047136512ULL),((void*)545037004288ULL));
stats[977]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000976;}
stats[978]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,262400ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000977;}
stats[979]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000978;}
{struct Submit submit={5,6000,0,3,0,0,18446743545349520384ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000978;stats[0]++;stats[1]+=3;}
stats[980]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545063747840ULL)[r];unsigned b=((const unsigned*)545063747840ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000979;}
{struct Submit submit={5,6000,0,3,0,0,18446743545349522432ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000979;stats[0]++;stats[1]+=3;}
stats[981]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064010240ULL,393216UL))return 2000980;
stats[982]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064403456ULL,393216UL))return 2000981;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545064403456ULL),393216UL);
stats[983]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545041238272ULL),((void*)545064010240ULL),((void*)545022746624ULL),((void*)545036925184ULL),((void*)545037004288ULL),((void*)548073873408ULL));
stats[984]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037004288ULL),((void*)545041238272ULL),value1);
stats[985]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545043990784ULL),((void*)545042024704ULL),((void*)545041238272ULL),((void*)545037004288ULL),((void*)545036998144ULL),value1);
stats[986]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545041238272ULL),((void*)545043990784ULL),value1);
stats[987]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545042024704ULL),((void*)545041238272ULL),((void*)545036995072ULL),((void*)545036924928ULL));
stats[988]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545063485440ULL),((void*)545042024704ULL),((void*)545036924928ULL));
stats[989]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000988;}
stats[990]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000989;}
{struct Submit submit={5,6000,0,6,0,0,18446743545349524480ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000989;stats[0]++;stats[1]+=6;}
stats[991]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,6291456UL))return 2000990;
stats[992]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545069974016ULL),((void*)545063682560ULL),((void*)545036924928ULL),((void*)548113432576ULL),((void*)545036911616ULL),((void*)545037004288ULL));
stats[993]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000992;}
stats[994]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545036924928ULL),((void*)545037004288ULL));
stats[995]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545037005312ULL),((void*)545037004288ULL));
stats[996]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545069974016ULL)[r];unsigned b=((const unsigned*)545069974016ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000995;}
{struct Submit submit={5,6000,0,3,0,0,18446743545349526528ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000995;stats[0]++;stats[1]+=3;}
stats[997]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545070236416ULL)[r];unsigned b=((const unsigned*)545070236416ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000996;}
{struct Submit submit={5,6000,0,3,0,0,18446743545349528576ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000996;stats[0]++;stats[1]+=3;}
stats[998]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545070498816ULL)[r];unsigned b=((const unsigned*)545070498816ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000997;}
{struct Submit submit={5,6000,0,3,0,0,18446743545349530624ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000997;stats[0]++;stats[1]+=3;}
stats[999]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063485440ULL,393216UL))return 2000998;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545063485440ULL),393216UL);
stats[1000]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063878656ULL,393216UL))return 2000999;
stats[1001]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064271872ULL,786432UL))return 2001000;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023533056ULL),((void*)545064271872ULL),786432UL);
stats[1002]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545041238272ULL),((void*)545022746624ULL),((void*)545063878656ULL),((void*)545037004288ULL),((void*)545036924928ULL),((void*)548073889792ULL));
stats[1003]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545042024704ULL),((void*)545023533056ULL),((void*)545037005312ULL),((void*)548073881600ULL));
stats[1004]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long))545139576832ULL)(((void*)545036924928ULL),((void*)545041238272ULL),((void*)545042024704ULL),value1);
stats[1005]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139572736ULL)(((void*)545044777216ULL),((void*)545043990784ULL),((void*)545041238272ULL),((void*)545042024704ULL),((void*)545036924928ULL),((void*)545037001216ULL),value1);
stats[1006]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545043990784ULL),((void*)545044777216ULL),value1);
stats[1007]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545043990784ULL),((void*)545036924928ULL));
stats[1008]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001007;}
stats[1009]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001008;}
{struct Submit submit={5,6000,0,3,0,0,18446743545349532672ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001008;stats[0]++;stats[1]+=3;}
stats[1010]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,131072UL))return 2001009;
stats[1011]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545037502720ULL),((void*)545063682560ULL),((void*)545036924928ULL),((void*)548073869312ULL));
stats[1012]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545037633792ULL),((void*)545037502720ULL),value1);
stats[1013]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545037502720ULL),((void*)545037633792ULL),((void*)545037009664ULL),((void*)545036911872ULL));
stats[1014]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545037009664ULL),((void*)545037502720ULL),value1);
stats[1015]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545063485440ULL),((void*)545037009664ULL),((void*)545036924928ULL));
stats[1016]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001015;}
stats[1017]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001016;}
{struct Submit submit={5,6000,0,3,0,0,18446743545349534720ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001016;stats[0]++;stats[1]+=3;}
stats[1018]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063551488ULL,786432UL))return 2001017;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022812672ULL),((void*)545063551488ULL),786432UL);
stats[1019]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545043990784ULL),((void*)545022812672ULL),((void*)545036924928ULL),((void*)548073861120ULL));
stats[1020]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545036924928ULL),((void*)545043990784ULL),value1);
stats[1021]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545041238272ULL),((void*)545044777216ULL),((void*)545043990784ULL),((void*)545036924928ULL),((void*)545037006592ULL),((void*)545037006336ULL),value1);
stats[1022]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545042024704ULL),((void*)545041238272ULL),value1);
stats[1023]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545041238272ULL),((void*)545042024704ULL),value1);
stats[1024]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036924928ULL),value1);
stats[1025]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545036925184ULL),value0,value1);
stats[1026]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036992000ULL),((void*)545038027008ULL),value1);
stats[1027]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545043990784ULL),((void*)545041238272ULL),((void*)545036975360ULL),((void*)545036924928ULL));
stats[1028]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545043990784ULL),((void*)545036975360ULL));
stats[1029]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001028;}
stats[1030]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001029;}
{struct Submit submit={5,6000,0,3,0,0,18446743545349536768ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001029;stats[0]++;stats[1]+=3;}
stats[1031]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,1310720UL))return 2001030;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022943744ULL),((void*)545063682560ULL),1310720UL);
stats[1032]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233993728ULL)(((void*)545043990784ULL),((void*)545022943744ULL),((void*)545036975360ULL),((void*)548214165504ULL));
stats[1033]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139675136ULL)(((void*)545036906496ULL),((void*)545043990784ULL),value1);
stats[1034]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139671040ULL)(((void*)545036910592ULL),((void*)545043990784ULL),value1);
stats[1035]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139666944ULL)(((void*)545036911104ULL),((void*)545043990784ULL),value1);
stats[1036]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139662848ULL)(((void*)545045301504ULL),((void*)545043990784ULL),((void*)545036906496ULL),((void*)545036987648ULL),value1);
stats[1037]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139658752ULL)(((void*)545037502720ULL),((void*)545043990784ULL),((void*)545036910592ULL),((void*)545036988160ULL),value1);
stats[1038]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545046350080ULL),((void*)545045301504ULL),((void*)545930379264ULL),value1,value0);
stats[1039]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long,long long))545139650560ULL)(((void*)545966030848ULL),((void*)545037502720ULL),((void*)545930379264ULL),((void*)545043990784ULL),((void*)545036911104ULL),value0,value1);
stats[1040]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545043990784ULL),((void*)545046350080ULL),((void*)545966030848ULL),((void*)545036925184ULL),((void*)545036924928ULL));
stats[1041]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545045039360ULL),((void*)545043990784ULL),value1);
stats[1042]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545063485440ULL),((void*)545045039360ULL),((void*)545036987648ULL));
stats[1043]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001042;}
stats[1044]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001043;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561537024ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001043;stats[0]++;stats[1]+=3;}
stats[1045]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063748096ULL,786432UL))return 2001044;
stats[1046]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545041238272ULL),((void*)545063748096ULL),((void*)545036987648ULL),((void*)548073836544ULL));
stats[1047]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545036987648ULL),((void*)545041238272ULL),value1);
stats[1048]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545043990784ULL),((void*)545042024704ULL),((void*)545041238272ULL),((void*)545036987648ULL),((void*)545036981504ULL),value1);
stats[1049]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545041238272ULL),((void*)545043990784ULL),value1);
stats[1050]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545042024704ULL),((void*)545041238272ULL),((void*)545036978432ULL),((void*)545036924928ULL));
stats[1051]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545063485440ULL),((void*)545042024704ULL),((void*)545036924928ULL));
stats[1052]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001051;}
stats[1053]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001052;}
{struct Submit submit={5,6000,0,6,0,0,18446743530561539072ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001052;stats[0]++;stats[1]+=6;}
stats[1054]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,6291456UL))return 2001053;
stats[1055]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545069974016ULL),((void*)545063682560ULL),((void*)545036924928ULL),((void*)548113383424ULL),((void*)545036912128ULL),((void*)545036987648ULL));
stats[1056]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001055;}
stats[1057]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545036924928ULL),((void*)545036987648ULL));
stats[1058]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545036906496ULL),((void*)545036987648ULL));
stats[1059]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545069974016ULL)[r];unsigned b=((const unsigned*)545069974016ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001058;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561541120ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001058;stats[0]++;stats[1]+=3;}
stats[1060]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545070236416ULL)[r];unsigned b=((const unsigned*)545070236416ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001059;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561543168ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001059;stats[0]++;stats[1]+=3;}
stats[1061]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545070498816ULL)[r];unsigned b=((const unsigned*)545070498816ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001060;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561545216ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001060;stats[0]++;stats[1]+=3;}
stats[1062]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063485440ULL,393216UL))return 2001061;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545063485440ULL),393216UL);
stats[1063]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063878656ULL,393216UL))return 2001062;
stats[1064]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064271872ULL,786432UL))return 2001063;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023533056ULL),((void*)545064271872ULL),786432UL);
stats[1065]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545041238272ULL),((void*)545022746624ULL),((void*)545063878656ULL),((void*)545036987648ULL),((void*)545036924928ULL),((void*)548073852928ULL));
stats[1066]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545042024704ULL),((void*)545023533056ULL),((void*)545036906496ULL),((void*)548073844736ULL));
stats[1067]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long))545139576832ULL)(((void*)545036924928ULL),((void*)545041238272ULL),((void*)545042024704ULL),value1);
stats[1068]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139572736ULL)(((void*)545044777216ULL),((void*)545043990784ULL),((void*)545041238272ULL),((void*)545042024704ULL),((void*)545036924928ULL),((void*)545036984576ULL),value1);
stats[1069]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545043990784ULL),((void*)545044777216ULL),value1);
stats[1070]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545043990784ULL),((void*)545036924928ULL));
stats[1071]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001070;}
stats[1072]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001071;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561547264ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001071;stats[0]++;stats[1]+=3;}
stats[1073]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,131072UL))return 2001072;
stats[1074]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545037502720ULL),((void*)545063682560ULL),((void*)545036924928ULL),((void*)548073832448ULL));
stats[1075]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545037633792ULL),((void*)545037502720ULL),value1);
stats[1076]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545037502720ULL),((void*)545037633792ULL),((void*)545036992000ULL),((void*)545036912384ULL));
stats[1077]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036992000ULL),((void*)545037502720ULL),value1);
stats[1078]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545063485440ULL),((void*)545036992000ULL),((void*)545036924928ULL));
stats[1079]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001078;}
stats[1080]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001079;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561549312ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001079;stats[0]++;stats[1]+=3;}
stats[1081]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063551488ULL,786432UL))return 2001080;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022812672ULL),((void*)545063551488ULL),786432UL);
stats[1082]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545043990784ULL),((void*)545022812672ULL),((void*)545036924928ULL),((void*)548073824256ULL));
stats[1083]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545036924928ULL),((void*)545043990784ULL),value1);
stats[1084]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545041238272ULL),((void*)545044777216ULL),((void*)545043990784ULL),((void*)545036924928ULL),((void*)545036988928ULL),((void*)545036988672ULL),value1);
stats[1085]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545042024704ULL),((void*)545041238272ULL),value1);
stats[1086]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545041238272ULL),((void*)545042024704ULL),value1);
stats[1087]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036924928ULL),value1);
stats[1088]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545036925184ULL),value0,value1);
stats[1089]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036975360ULL),((void*)545038158080ULL),value1);
stats[1090]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545037502720ULL),((void*)545041238272ULL),((void*)545036958720ULL),((void*)545036924928ULL));
stats[1091]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545037502720ULL),((void*)545036958720ULL));
stats[1092]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001091;}
stats[1093]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001092;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561551360ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001092;stats[0]++;stats[1]+=3;}
stats[1094]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,1310720UL))return 2001093;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022943744ULL),((void*)545063682560ULL),1310720UL);
stats[1095]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233993728ULL)(((void*)545043990784ULL),((void*)545022943744ULL),((void*)545036958720ULL),((void*)548213100544ULL));
stats[1096]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139675136ULL)(((void*)545036906496ULL),((void*)545043990784ULL),value1);
stats[1097]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139671040ULL)(((void*)545036910592ULL),((void*)545043990784ULL),value1);
stats[1098]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139666944ULL)(((void*)545036911104ULL),((void*)545043990784ULL),value1);
stats[1099]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139662848ULL)(((void*)545045301504ULL),((void*)545043990784ULL),((void*)545036906496ULL),((void*)545036971008ULL),value1);
stats[1100]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139658752ULL)(((void*)545041238272ULL),((void*)545043990784ULL),((void*)545036910592ULL),((void*)545036971520ULL),value1);
stats[1101]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545046350080ULL),((void*)545045301504ULL),((void*)545930379264ULL),value1,value0);
stats[1102]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long,long long))545139650560ULL)(((void*)545965506560ULL),((void*)545041238272ULL),((void*)545930379264ULL),((void*)545043990784ULL),((void*)545036911104ULL),value0,value1);
stats[1103]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545043990784ULL),((void*)545046350080ULL),((void*)545965506560ULL),((void*)545036925184ULL),((void*)545036924928ULL));
stats[1104]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545045039360ULL),((void*)545043990784ULL),value1);
stats[1105]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545063485440ULL),((void*)545045039360ULL),((void*)545036971008ULL));
stats[1106]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001105;}
stats[1107]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001106;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561553408ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001106;stats[0]++;stats[1]+=3;}
stats[1108]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063748096ULL,786432UL))return 2001107;
stats[1109]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545037502720ULL),((void*)545063748096ULL),((void*)545036971008ULL),((void*)548073799680ULL));
stats[1110]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545036971008ULL),((void*)545037502720ULL),value1);
stats[1111]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545041238272ULL),((void*)545042024704ULL),((void*)545037502720ULL),((void*)545036971008ULL),((void*)545036964864ULL),value1);
stats[1112]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545042024704ULL),((void*)545041238272ULL),value1);
stats[1113]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545037502720ULL),((void*)545042024704ULL),((void*)545036961792ULL),((void*)545036924928ULL));
stats[1114]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545063485440ULL),((void*)545037502720ULL),((void*)545036924928ULL));
stats[1115]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001114;}
stats[1116]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001115;}
{struct Submit submit={5,6000,0,6,0,0,18446743530561555456ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001115;stats[0]++;stats[1]+=6;}
stats[1117]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,6291456UL))return 2001116;
stats[1118]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545069974016ULL),((void*)545063682560ULL),((void*)545036924928ULL),((void*)548113334272ULL),((void*)545036912640ULL),((void*)545036971008ULL));
stats[1119]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001118;}
stats[1120]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545036924928ULL),((void*)545036971008ULL));
stats[1121]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545036906496ULL),((void*)545036971008ULL));
stats[1122]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545069974016ULL)[r];unsigned b=((const unsigned*)545069974016ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001121;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561557504ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001121;stats[0]++;stats[1]+=3;}
stats[1123]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545070236416ULL)[r];unsigned b=((const unsigned*)545070236416ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001122;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561559552ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001122;stats[0]++;stats[1]+=3;}
stats[1124]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545070498816ULL)[r];unsigned b=((const unsigned*)545070498816ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001123;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561561600ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001123;stats[0]++;stats[1]+=3;}
stats[1125]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063485440ULL,393216UL))return 2001124;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545063485440ULL),393216UL);
stats[1126]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063878656ULL,393216UL))return 2001125;
stats[1127]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064271872ULL,786432UL))return 2001126;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023533056ULL),((void*)545064271872ULL),786432UL);
stats[1128]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545042024704ULL),((void*)545022746624ULL),((void*)545063878656ULL),((void*)545036971008ULL),((void*)545036924928ULL),((void*)548073816064ULL));
stats[1129]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545037502720ULL),((void*)545023533056ULL),((void*)545036906496ULL),((void*)548073807872ULL));
stats[1130]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long))545139576832ULL)(((void*)545036924928ULL),((void*)545042024704ULL),((void*)545037502720ULL),value1);
stats[1131]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139572736ULL)(((void*)545043990784ULL),((void*)545041238272ULL),((void*)545042024704ULL),((void*)545037502720ULL),((void*)545036924928ULL),((void*)545036967936ULL),value1);
stats[1132]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545037502720ULL),((void*)545043990784ULL),value1);
stats[1133]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545037502720ULL),((void*)545036924928ULL));
stats[1134]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001133;}
stats[1135]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001134;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561563648ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001134;stats[0]++;stats[1]+=3;}
stats[1136]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,131072UL))return 2001135;
stats[1137]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545037502720ULL),((void*)545063682560ULL),((void*)545036924928ULL),((void*)548073795584ULL));
stats[1138]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545037633792ULL),((void*)545037502720ULL),value1);
stats[1139]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545037502720ULL),((void*)545037633792ULL),((void*)545036975360ULL),((void*)545036912896ULL));
stats[1140]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036975360ULL),((void*)545037502720ULL),value1);
stats[1141]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545063485440ULL),((void*)545036975360ULL),((void*)545036924928ULL));
stats[1142]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001141;}
stats[1143]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001142;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561565696ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001142;stats[0]++;stats[1]+=3;}
stats[1144]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063551488ULL,786432UL))return 2001143;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022812672ULL),((void*)545063551488ULL),786432UL);
stats[1145]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545037502720ULL),((void*)545022812672ULL),((void*)545036924928ULL),((void*)548073787392ULL));
stats[1146]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545036924928ULL),((void*)545037502720ULL),value1);
stats[1147]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545041238272ULL),((void*)545043990784ULL),((void*)545037502720ULL),((void*)545036924928ULL),((void*)545036972288ULL),((void*)545036972032ULL),value1);
stats[1148]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545042024704ULL),((void*)545041238272ULL),value1);
stats[1149]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545037502720ULL),((void*)545042024704ULL),value1);
stats[1150]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036924928ULL),value1);
stats[1151]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545036925184ULL),value0,value1);
stats[1152]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036958720ULL),((void*)545038289152ULL),value1);
stats[1153]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545041238272ULL),((void*)545037502720ULL),((void*)545036942080ULL),((void*)545036924928ULL));
stats[1154]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545041238272ULL),((void*)545036942080ULL));
stats[1155]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001154;}
stats[1156]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001155;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561567744ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001155;stats[0]++;stats[1]+=3;}
stats[1157]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,1310720UL))return 2001156;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022943744ULL),((void*)545063682560ULL),1310720UL);
stats[1158]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233993728ULL)(((void*)545043990784ULL),((void*)545022943744ULL),((void*)545036942080ULL),((void*)548212772864ULL));
stats[1159]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139675136ULL)(((void*)545036906496ULL),((void*)545043990784ULL),value1);
stats[1160]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139671040ULL)(((void*)545036910592ULL),((void*)545043990784ULL),value1);
stats[1161]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139666944ULL)(((void*)545036911104ULL),((void*)545043990784ULL),value1);
stats[1162]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139662848ULL)(((void*)545045301504ULL),((void*)545043990784ULL),((void*)545036906496ULL),((void*)545036954368ULL),value1);
stats[1163]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139658752ULL)(((void*)545041238272ULL),((void*)545043990784ULL),((void*)545036910592ULL),((void*)545036954880ULL),value1);
stats[1164]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545046350080ULL),((void*)545045301504ULL),((void*)545930379264ULL),value1,value0);
stats[1165]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long,long long))545139650560ULL)(((void*)545964982272ULL),((void*)545041238272ULL),((void*)545930379264ULL),((void*)545043990784ULL),((void*)545036911104ULL),value0,value1);
stats[1166]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545043990784ULL),((void*)545046350080ULL),((void*)545964982272ULL),((void*)545036925184ULL),((void*)545036924928ULL));
stats[1167]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545045039360ULL),((void*)545043990784ULL),value1);
stats[1168]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545063485440ULL),((void*)545045039360ULL),((void*)545036954368ULL));
stats[1169]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001168;}
stats[1170]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001169;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561668096ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001169;stats[0]++;stats[1]+=3;}
stats[1171]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063748096ULL,786432UL))return 2001170;
stats[1172]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545041238272ULL),((void*)545063748096ULL),((void*)545036954368ULL),((void*)548073762816ULL));
stats[1173]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545036954368ULL),((void*)545041238272ULL),value1);
stats[1174]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545037502720ULL),((void*)545042024704ULL),((void*)545041238272ULL),((void*)545036954368ULL),((void*)545036948224ULL),value1);
stats[1175]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545041238272ULL),((void*)545037502720ULL),value1);
stats[1176]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545042024704ULL),((void*)545041238272ULL),((void*)545036945152ULL),((void*)545036924928ULL));
stats[1177]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545063485440ULL),((void*)545042024704ULL),((void*)545036924928ULL));
stats[1178]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001177;}
stats[1179]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001178;}
{struct Submit submit={5,6000,0,6,0,0,18446743530561670144ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001178;stats[0]++;stats[1]+=6;}
stats[1180]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,6291456UL))return 2001179;
stats[1181]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545069974016ULL),((void*)545063682560ULL),((void*)545036924928ULL),((void*)548113285120ULL),((void*)545036913152ULL),((void*)545036954368ULL));
stats[1182]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001181;}
stats[1183]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545036924928ULL),((void*)545036954368ULL));
stats[1184]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545036906496ULL),((void*)545036954368ULL));
stats[1185]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545069974016ULL)[r];unsigned b=((const unsigned*)545069974016ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001184;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561672192ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001184;stats[0]++;stats[1]+=3;}
stats[1186]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545070236416ULL)[r];unsigned b=((const unsigned*)545070236416ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001185;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561674240ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001185;stats[0]++;stats[1]+=3;}
stats[1187]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545070498816ULL)[r];unsigned b=((const unsigned*)545070498816ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001186;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561676288ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001186;stats[0]++;stats[1]+=3;}
stats[1188]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063485440ULL,393216UL))return 2001187;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545063485440ULL),393216UL);
stats[1189]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063878656ULL,393216UL))return 2001188;
stats[1190]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064271872ULL,786432UL))return 2001189;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023533056ULL),((void*)545064271872ULL),786432UL);
stats[1191]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545041238272ULL),((void*)545022746624ULL),((void*)545063878656ULL),((void*)545036954368ULL),((void*)545036924928ULL),((void*)548073779200ULL));
stats[1192]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545042024704ULL),((void*)545023533056ULL),((void*)545036906496ULL),((void*)548073771008ULL));
stats[1193]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long))545139576832ULL)(((void*)545036924928ULL),((void*)545041238272ULL),((void*)545042024704ULL),value1);
stats[1194]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139572736ULL)(((void*)545043990784ULL),((void*)545037502720ULL),((void*)545041238272ULL),((void*)545042024704ULL),((void*)545036924928ULL),((void*)545036951296ULL),value1);
stats[1195]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545037502720ULL),((void*)545043990784ULL),value1);
stats[1196]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545037502720ULL),((void*)545036924928ULL));
stats[1197]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001196;}
stats[1198]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001197;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561678336ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001197;stats[0]++;stats[1]+=3;}
stats[1199]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,131072UL))return 2001198;
stats[1200]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545037502720ULL),((void*)545063682560ULL),((void*)545036924928ULL),((void*)548073758720ULL));
stats[1201]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545037633792ULL),((void*)545037502720ULL),value1);
stats[1202]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545037502720ULL),((void*)545037633792ULL),((void*)545036958720ULL),((void*)545036913408ULL));
stats[1203]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036958720ULL),((void*)545037502720ULL),value1);
stats[1204]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545063485440ULL),((void*)545036958720ULL),((void*)545036924928ULL));
stats[1205]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001204;}
stats[1206]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001205;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561680384ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001205;stats[0]++;stats[1]+=3;}
stats[1207]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063551488ULL,786432UL))return 2001206;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022812672ULL),((void*)545063551488ULL),786432UL);
stats[1208]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545037502720ULL),((void*)545022812672ULL),((void*)545036924928ULL),((void*)548073750528ULL));
stats[1209]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545036924928ULL),((void*)545037502720ULL),value1);
stats[1210]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545041238272ULL),((void*)545043990784ULL),((void*)545037502720ULL),((void*)545036924928ULL),((void*)545036955648ULL),((void*)545036955392ULL),value1);
stats[1211]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545042024704ULL),((void*)545041238272ULL),value1);
stats[1212]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545041238272ULL),((void*)545042024704ULL),value1);
stats[1213]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036924928ULL),value1);
stats[1214]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545036925184ULL),value0,value1);
stats[1215]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036942080ULL),((void*)545038420224ULL),value1);
stats[1216]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545037502720ULL),((void*)545041238272ULL),((void*)545036925440ULL),((void*)545036924928ULL));
stats[1217]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545037502720ULL),((void*)545036925440ULL));
stats[1218]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001217;}
stats[1219]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001218;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561682432ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001218;stats[0]++;stats[1]+=3;}
stats[1220]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,1310720UL))return 2001219;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022943744ULL),((void*)545063682560ULL),1310720UL);
stats[1221]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233993728ULL)(((void*)545043990784ULL),((void*)545022943744ULL),((void*)545036925440ULL),((void*)548212760576ULL));
stats[1222]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139675136ULL)(((void*)545036906496ULL),((void*)545043990784ULL),value1);
stats[1223]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139671040ULL)(((void*)545036925440ULL),((void*)545043990784ULL),value1);
stats[1224]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139666944ULL)(((void*)545036925952ULL),((void*)545043990784ULL),value1);
stats[1225]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139662848ULL)(((void*)545037502720ULL),((void*)545043990784ULL),((void*)545036906496ULL),((void*)545036937728ULL),value1);
stats[1226]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139658752ULL)(((void*)545041238272ULL),((void*)545043990784ULL),((void*)545036925440ULL),((void*)545036938240ULL),value1);
stats[1227]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545045301504ULL),((void*)545037502720ULL),((void*)545930379264ULL),value1,value0);
stats[1228]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long,long long))545139650560ULL)(((void*)545963409408ULL),((void*)545041238272ULL),((void*)545930379264ULL),((void*)545043990784ULL),((void*)545036925952ULL),value0,value1);
stats[1229]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545037502720ULL),((void*)545045301504ULL),((void*)545963409408ULL),((void*)545036925184ULL),((void*)545036924928ULL));
stats[1230]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545043990784ULL),((void*)545037502720ULL),value1);
stats[1231]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545063485440ULL),((void*)545043990784ULL),((void*)545036937728ULL));
stats[1232]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001231;}
stats[1233]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001232;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561684480ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001232;stats[0]++;stats[1]+=3;}
stats[1234]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063748096ULL,786432UL))return 2001233;
stats[1235]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545041238272ULL),((void*)545063748096ULL),((void*)545036937728ULL),((void*)548073725952ULL));
stats[1236]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545036937728ULL),((void*)545041238272ULL),value1);
stats[1237]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545037502720ULL),((void*)545042024704ULL),((void*)545041238272ULL),((void*)545036937728ULL),((void*)545036931584ULL),value1);
stats[1238]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545041238272ULL),((void*)545037502720ULL),value1);
stats[1239]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545042024704ULL),((void*)545041238272ULL),((void*)545036928512ULL),((void*)545036924928ULL));
stats[1240]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545063485440ULL),((void*)545042024704ULL),((void*)545036937728ULL));
stats[1241]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001240;}
stats[1242]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001241;}
{struct Submit submit={5,6000,0,6,0,0,18446743530561686528ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001241;stats[0]++;stats[1]+=6;}
stats[1243]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,6291456UL))return 2001242;
stats[1244]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545069974016ULL),((void*)545063682560ULL),((void*)545036937728ULL),((void*)548113235968ULL),((void*)545036913664ULL),((void*)545036906496ULL));
stats[1245]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001244;}
stats[1246]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545036937728ULL),((void*)545036906496ULL));
stats[1247]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545036937984ULL),((void*)545036906496ULL));
stats[1248]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545069974016ULL)[r];unsigned b=((const unsigned*)545069974016ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001247;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561688576ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001247;stats[0]++;stats[1]+=3;}
stats[1249]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545070236416ULL)[r];unsigned b=((const unsigned*)545070236416ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001248;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561690624ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001248;stats[0]++;stats[1]+=3;}
stats[1250]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545070498816ULL)[r];unsigned b=((const unsigned*)545070498816ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001249;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561692672ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001249;stats[0]++;stats[1]+=3;}
stats[1251]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063485440ULL,393216UL))return 2001250;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545063485440ULL),393216UL);
stats[1252]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063878656ULL,393216UL))return 2001251;
stats[1253]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064271872ULL,786432UL))return 2001252;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023533056ULL),((void*)545064271872ULL),786432UL);
stats[1254]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545041238272ULL),((void*)545022746624ULL),((void*)545063878656ULL),((void*)545036906496ULL),((void*)545036937728ULL),((void*)548073742336ULL));
stats[1255]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545042024704ULL),((void*)545023533056ULL),((void*)545036937984ULL),((void*)548073734144ULL));
stats[1256]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long))545139576832ULL)(((void*)545036937728ULL),((void*)545041238272ULL),((void*)545042024704ULL),value1);
stats[1257]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139572736ULL)(((void*)545043990784ULL),((void*)545037502720ULL),((void*)545041238272ULL),((void*)545042024704ULL),((void*)545036937728ULL),((void*)545036934656ULL),value1);
stats[1258]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545037502720ULL),((void*)545043990784ULL),value1);
stats[1259]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545037502720ULL),((void*)545036906496ULL));
stats[1260]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001259;}
stats[1261]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001260;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561694720ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001260;stats[0]++;stats[1]+=3;}
stats[1262]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,131072UL))return 2001261;
stats[1263]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545037502720ULL),((void*)545063682560ULL),((void*)545036906496ULL),((void*)548073721856ULL));
stats[1264]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545037633792ULL),((void*)545037502720ULL),value1);
stats[1265]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545037502720ULL),((void*)545037633792ULL),((void*)545036942080ULL),((void*)545036913920ULL));
stats[1266]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036942080ULL),((void*)545037502720ULL),value1);
stats[1267]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545063485440ULL),((void*)545036942080ULL),((void*)545036906496ULL));
stats[1268]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001267;}
stats[1269]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001268;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561696768ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001268;stats[0]++;stats[1]+=3;}
stats[1270]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063551488ULL,786432UL))return 2001269;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022812672ULL),((void*)545063551488ULL),786432UL);
stats[1271]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545037502720ULL),((void*)545022812672ULL),((void*)545036906496ULL),((void*)548073713664ULL));
stats[1272]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545036906496ULL),((void*)545037502720ULL),value1);
stats[1273]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545041238272ULL),((void*)545043990784ULL),((void*)545037502720ULL),((void*)545036906496ULL),((void*)545036939008ULL),((void*)545036938752ULL),value1);
stats[1274]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545042024704ULL),((void*)545041238272ULL),value1);
stats[1275]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545041238272ULL),((void*)545042024704ULL),value1);
stats[1276]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036906496ULL),value1);
stats[1277]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545036906752ULL),value0,value1);
stats[1278]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036924928ULL),((void*)545038551296ULL),value1);
stats[1279]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545037502720ULL),((void*)545041238272ULL),((void*)545037160448ULL),((void*)545036906496ULL));
stats[1280]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545037502720ULL),((void*)545036907008ULL));
stats[1281]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001280;}
stats[1282]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001281;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561698816ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001281;stats[0]++;stats[1]+=3;}
stats[1283]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,2621440UL))return 2001282;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022943744ULL),((void*)545063682560ULL),2621440UL);
stats[1284]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233596416ULL)(((void*)545043990784ULL),((void*)545022943744ULL),((void*)545036907008ULL),((void*)548208357376ULL));
stats[1285]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139326976ULL)(((void*)545036907008ULL),((void*)545043990784ULL),value1);
stats[1286]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139322880ULL)(((void*)545036911104ULL),((void*)545043990784ULL),value1);
stats[1287]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139318784ULL)(((void*)545036911616ULL),((void*)545043990784ULL),value1);
stats[1288]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139314688ULL)(((void*)545046612224ULL),((void*)545043990784ULL),((void*)545036907008ULL),((void*)545037172736ULL),value1);
stats[1289]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545139310592ULL)(((void*)545041238272ULL),((void*)545043990784ULL),((void*)545036911104ULL),((void*)545037173760ULL),value1);
stats[1290]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139306496ULL)(((void*)545048709376ULL),((void*)545046612224ULL),((void*)545546043392ULL),value1,value0);
stats[1291]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long,long long))545139302400ULL)(((void*)545962360832ULL),((void*)545041238272ULL),((void*)545546043392ULL),((void*)545043990784ULL),((void*)545036911616ULL),value0,value1);
stats[1292]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139290112ULL)(((void*)545043990784ULL),((void*)545048709376ULL),((void*)545962360832ULL),((void*)545036906752ULL),((void*)545036906496ULL));
stats[1293]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139286016ULL)(((void*)545037502720ULL),((void*)545043990784ULL),value1);
stats[1294]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139281920ULL)(((void*)545046087936ULL),((void*)545043990784ULL),value1);
stats[1295]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545063485440ULL),((void*)545037502720ULL),((void*)545037172736ULL));
stats[1296]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545063747840ULL),((void*)545046087936ULL),((void*)545037172992ULL));
stats[1297]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001296;}
stats[1298]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,262400ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001297;}
stats[1299]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001298;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561700864ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001298;stats[0]++;stats[1]+=3;}
stats[1300]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545063747840ULL)[r];unsigned b=((const unsigned*)545063747840ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001299;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561702912ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001299;stats[0]++;stats[1]+=3;}
stats[1301]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064010240ULL,393216UL))return 2001300;
stats[1302]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064403456ULL,393216UL))return 2001301;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545064403456ULL),393216UL);
stats[1303]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545041238272ULL),((void*)545064010240ULL),((void*)545022746624ULL),((void*)545037172736ULL),((void*)545037172992ULL),((void*)548073689088ULL));
stats[1304]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037172736ULL),((void*)545041238272ULL),value1);
stats[1305]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545037502720ULL),((void*)545042024704ULL),((void*)545041238272ULL),((void*)545037172736ULL),((void*)545037166592ULL),value1);
stats[1306]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545041238272ULL),((void*)545037502720ULL),value1);
stats[1307]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545042024704ULL),((void*)545041238272ULL),((void*)545037163520ULL),((void*)545036906496ULL));
stats[1308]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545063485440ULL),((void*)545042024704ULL),((void*)545037172736ULL));
stats[1309]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001308;}
stats[1310]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001309;}
{struct Submit submit={5,6000,0,6,0,0,18446743530561704960ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001309;stats[0]++;stats[1]+=6;}
stats[1311]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,6291456UL))return 2001310;
stats[1312]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545069974016ULL),((void*)545063682560ULL),((void*)545037172736ULL),((void*)548113186816ULL),((void*)545036914176ULL),((void*)545037173248ULL));
stats[1313]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001312;}
stats[1314]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545037174272ULL),((void*)545037173248ULL));
stats[1315]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545037172736ULL),((void*)545037173248ULL));
stats[1316]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545069974016ULL)[r];unsigned b=((const unsigned*)545069974016ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001315;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561707008ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001315;stats[0]++;stats[1]+=3;}
stats[1317]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545070236416ULL)[r];unsigned b=((const unsigned*)545070236416ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001316;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561709056ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001316;stats[0]++;stats[1]+=3;}
stats[1318]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545070498816ULL)[r];unsigned b=((const unsigned*)545070498816ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001317;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561711104ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001317;stats[0]++;stats[1]+=3;}
stats[1319]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063485440ULL,393216UL))return 2001318;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545063485440ULL),393216UL);
stats[1320]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063878656ULL,393216UL))return 2001319;
stats[1321]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064271872ULL,786432UL))return 2001320;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023533056ULL),((void*)545064271872ULL),786432UL);
stats[1322]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545041238272ULL),((void*)545022746624ULL),((void*)545063878656ULL),((void*)545037173248ULL),((void*)545037174272ULL),((void*)548073705472ULL));
stats[1323]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545042024704ULL),((void*)545023533056ULL),((void*)545037172736ULL),((void*)548073697280ULL));
stats[1324]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long))545139576832ULL)(((void*)545037172736ULL),((void*)545041238272ULL),((void*)545042024704ULL),value1);
stats[1325]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139572736ULL)(((void*)545043990784ULL),((void*)545037502720ULL),((void*)545041238272ULL),((void*)545042024704ULL),((void*)545037172736ULL),((void*)545037169664ULL),value1);
stats[1326]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545037502720ULL),((void*)545043990784ULL),value1);
stats[1327]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545037502720ULL),((void*)545036906496ULL));
stats[1328]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001327;}
stats[1329]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001328;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561713152ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001328;stats[0]++;stats[1]+=3;}
stats[1330]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,131072UL))return 2001329;
stats[1331]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545037502720ULL),((void*)545063682560ULL),((void*)545036906496ULL),((void*)548073684992ULL));
stats[1332]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545037633792ULL),((void*)545037502720ULL),value1);
stats[1333]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545037502720ULL),((void*)545037633792ULL),((void*)545036924928ULL),((void*)545036914432ULL));
stats[1334]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036924928ULL),((void*)545037502720ULL),value1);
stats[1335]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545063485440ULL),((void*)545036924928ULL),((void*)545036906496ULL));
stats[1336]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001335;}
stats[1337]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001336;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561715200ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001336;stats[0]++;stats[1]+=3;}
stats[1338]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063551488ULL,786432UL))return 2001337;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022812672ULL),((void*)545063551488ULL),786432UL);
stats[1339]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545037502720ULL),((void*)545022812672ULL),((void*)545036906496ULL),((void*)548073676800ULL));
stats[1340]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545036906496ULL),((void*)545037502720ULL),value1);
stats[1341]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545041238272ULL),((void*)545043990784ULL),((void*)545037502720ULL),((void*)545036906496ULL),((void*)545037175040ULL),((void*)545037174784ULL),value1);
stats[1342]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545042024704ULL),((void*)545041238272ULL),value1);
stats[1343]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545041238272ULL),((void*)545042024704ULL),value1);
stats[1344]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036906496ULL),value1);
stats[1345]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545036906752ULL),value0,value1);
stats[1346]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036924928ULL),((void*)545038682368ULL),value1);
stats[1347]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545037502720ULL),((void*)545041238272ULL),((void*)545037486592ULL),((void*)545036906496ULL));
stats[1348]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545037502720ULL),((void*)545037486592ULL));
stats[1349]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001348;}
stats[1350]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001349;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561717248ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001349;stats[0]++;stats[1]+=3;}
stats[1351]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,1048576UL))return 2001350;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022943744ULL),((void*)545063682560ULL),1048576UL);
stats[1352]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545037502720ULL),((void*)545022943744ULL),((void*)545037486592ULL),((void*)548073631744ULL));
stats[1353]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545138487296ULL)(((void*)545036907008ULL),((void*)545037502720ULL),value1);
stats[1354]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138483200ULL)(((void*)545043990784ULL),((void*)545037502720ULL),((void*)545036907008ULL),((void*)545037498880ULL),value1);
stats[1355]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545037502720ULL),((void*)545043990784ULL),((void*)545930379264ULL),value1,value0);
stats[1356]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545043990784ULL),((void*)545037502720ULL),((void*)545963409408ULL),((void*)545036906752ULL),((void*)545036906496ULL));
stats[1357]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545037502720ULL),((void*)545043990784ULL),value1);
stats[1358]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545063485440ULL),((void*)545037502720ULL),((void*)545037498880ULL));
stats[1359]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001358;}
stats[1360]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001359;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561719296ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001359;stats[0]++;stats[1]+=3;}
stats[1361]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063748096ULL,786432UL))return 2001360;
stats[1362]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545041238272ULL),((void*)545063748096ULL),((void*)545037498880ULL),((void*)548073607168ULL));
stats[1363]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037498880ULL),((void*)545041238272ULL),value1);
stats[1364]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545037502720ULL),((void*)545042024704ULL),((void*)545041238272ULL),((void*)545037498880ULL),((void*)545037492736ULL),value1);
stats[1365]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545041238272ULL),((void*)545037502720ULL),value1);
stats[1366]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545042024704ULL),((void*)545041238272ULL),((void*)545037489664ULL),((void*)545036906496ULL));
stats[1367]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545063485440ULL),((void*)545042024704ULL),((void*)545037498880ULL));
stats[1368]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001367;}
stats[1369]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001368;}
{struct Submit submit={5,6000,0,6,0,0,18446743530561721344ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001368;stats[0]++;stats[1]+=6;}
stats[1370]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001369;}
{struct Submit submit={5,6000,0,6,0,0,18446743530561723392ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001369;stats[0]++;stats[1]+=6;}
stats[1371]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,6291456UL))return 2001370;
stats[1372]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545069974016ULL,6291456UL))return 2001371;
stats[1373]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545076265472ULL),((void*)545063682560ULL),((void*)545069974016ULL),((void*)545037498880ULL),((void*)548113088512ULL),((void*)545036914688ULL),((void*)545036906496ULL));
stats[1374]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001373;}
stats[1375]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545037498880ULL),((void*)545036906496ULL));
stats[1376]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545037499136ULL),((void*)545036906496ULL));
stats[1377]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545036908032ULL),((void*)545036906496ULL));
stats[1378]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545036908288ULL),((void*)545036906496ULL));
stats[1379]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545036908544ULL),((void*)545036906496ULL));
stats[1380]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076265472ULL)[r];unsigned b=((const unsigned*)545076265472ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001379;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561725440ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001379;stats[0]++;stats[1]+=3;}
stats[1381]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076527872ULL)[r];unsigned b=((const unsigned*)545076527872ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001380;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561727488ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001380;stats[0]++;stats[1]+=3;}
stats[1382]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076790272ULL)[r];unsigned b=((const unsigned*)545076790272ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001381;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561729536ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001381;stats[0]++;stats[1]+=3;}
stats[1383]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077052672ULL)[r];unsigned b=((const unsigned*)545077052672ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001382;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561731584ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001382;stats[0]++;stats[1]+=3;}
stats[1384]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077315072ULL)[r];unsigned b=((const unsigned*)545077315072ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001383;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561733632ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001383;stats[0]++;stats[1]+=3;}
stats[1385]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077577472ULL)[r];unsigned b=((const unsigned*)545077577472ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001384;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561735680ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001384;stats[0]++;stats[1]+=3;}
stats[1386]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063485440ULL,393216UL))return 2001385;
stats[1387]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063878656ULL,393216UL))return 2001386;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023139840ULL),((void*)545063878656ULL),393216UL);
stats[1388]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064271872ULL,393216UL))return 2001387;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023533056ULL),((void*)545064271872ULL),393216UL);
stats[1389]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064665088ULL,393216UL))return 2001388;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023926272ULL),((void*)545064665088ULL),393216UL);
stats[1390]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545065058304ULL,393216UL))return 2001389;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545024319488ULL),((void*)545065058304ULL),393216UL);
stats[1391]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545065451520ULL,393216UL))return 2001390;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545024712704ULL),((void*)545065451520ULL),393216UL);
stats[1392]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545041238272ULL),((void*)545063485440ULL),((void*)545023139840ULL),((void*)545036906496ULL),((void*)545037498880ULL),((void*)548073664512ULL));
stats[1393]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545042024704ULL),((void*)545023533056ULL),((void*)545023926272ULL),((void*)545037499136ULL),((void*)545036908032ULL),((void*)548073652224ULL));
stats[1394]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545043990784ULL),((void*)545024319488ULL),((void*)545024712704ULL),((void*)545036908288ULL),((void*)545036908544ULL),((void*)548073639936ULL));
stats[1395]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138397184ULL)(((void*)545044777216ULL),((void*)545041238272ULL),((void*)545042024704ULL),((void*)545043990784ULL),value1);
stats[1396]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037498880ULL),((void*)545044777216ULL),value1);
stats[1397]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545043990784ULL),((void*)545037502720ULL),((void*)545044777216ULL),((void*)545037498880ULL),((void*)545037495808ULL),value1);
stats[1398]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545037502720ULL),((void*)545043990784ULL),value1);
stats[1399]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545037502720ULL),((void*)545036906496ULL));
stats[1400]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001399;}
stats[1401]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001400;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561737728ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001400;stats[0]++;stats[1]+=3;}
stats[1402]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,131072UL))return 2001401;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545063682560ULL),131072UL);
stats[1403]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545037502720ULL),((void*)545022746624ULL),((void*)545036906496ULL),((void*)548073619456ULL));
stats[1404]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545037633792ULL),((void*)545037502720ULL),value1);
stats[1405]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545037502720ULL),((void*)545037633792ULL),((void*)545036924928ULL),((void*)545036914944ULL));
stats[1406]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036924928ULL),((void*)545037502720ULL),value1);
stats[1407]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545063485440ULL),((void*)545036924928ULL),((void*)545036906496ULL));
stats[1408]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001407;}
stats[1409]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001408;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561739776ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001408;stats[0]++;stats[1]+=3;}
stats[1410]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063551488ULL,786432UL))return 2001409;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022812672ULL),((void*)545063551488ULL),786432UL);
stats[1411]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545037502720ULL),((void*)545022812672ULL),((void*)545036906496ULL),((void*)548073598976ULL));
stats[1412]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545036906496ULL),((void*)545037502720ULL),value1);
stats[1413]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545041238272ULL),((void*)545043990784ULL),((void*)545037502720ULL),((void*)545036906496ULL),((void*)545037499648ULL),((void*)545037499392ULL),value1);
stats[1414]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545042024704ULL),((void*)545041238272ULL),value1);
stats[1415]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545041238272ULL),((void*)545042024704ULL),value1);
stats[1416]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036906496ULL),value1);
stats[1417]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545036906752ULL),value0,value1);
stats[1418]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036924928ULL),((void*)545038813440ULL),value1);
stats[1419]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545037486592ULL),((void*)545041238272ULL),((void*)545037470464ULL),((void*)545036906496ULL));
stats[1420]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545037486592ULL),((void*)545037470464ULL));
stats[1421]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001420;}
stats[1422]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001421;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561741824ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001421;stats[0]++;stats[1]+=3;}
stats[1423]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,1048576UL))return 2001422;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022943744ULL),((void*)545063682560ULL),1048576UL);
stats[1424]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545037486592ULL),((void*)545022943744ULL),((void*)545037470464ULL),((void*)548073566208ULL));
stats[1425]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545138487296ULL)(((void*)545036907008ULL),((void*)545037486592ULL),value1);
stats[1426]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138483200ULL)(((void*)545043990784ULL),((void*)545037486592ULL),((void*)545036907008ULL),((void*)545037482752ULL),value1);
stats[1427]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545037486592ULL),((void*)545043990784ULL),((void*)545930379264ULL),value1,value0);
stats[1428]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545043990784ULL),((void*)545037486592ULL),((void*)545963409408ULL),((void*)545036906752ULL),((void*)545036906496ULL));
stats[1429]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545037486592ULL),((void*)545043990784ULL),value1);
stats[1430]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545063485440ULL),((void*)545037486592ULL),((void*)545037482752ULL));
stats[1431]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001430;}
stats[1432]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001431;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561743872ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001431;stats[0]++;stats[1]+=3;}
stats[1433]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063748096ULL,786432UL))return 2001432;
stats[1434]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545041238272ULL),((void*)545063748096ULL),((void*)545037482752ULL),((void*)548073558016ULL));
stats[1435]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037482752ULL),((void*)545041238272ULL),value1);
stats[1436]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545037486592ULL),((void*)545042024704ULL),((void*)545041238272ULL),((void*)545037482752ULL),((void*)545037476608ULL),value1);
stats[1437]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545041238272ULL),((void*)545037486592ULL),value1);
stats[1438]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545042024704ULL),((void*)545041238272ULL),((void*)545037473536ULL),((void*)545036906496ULL));
stats[1439]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545063485440ULL),((void*)545042024704ULL),((void*)545037482752ULL));
stats[1440]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001439;}
stats[1441]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001440;}
{struct Submit submit={5,6000,0,6,0,0,18446743530561745920ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001440;stats[0]++;stats[1]+=6;}
stats[1442]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001441;}
{struct Submit submit={5,6000,0,6,0,0,18446743530561747968ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001441;stats[0]++;stats[1]+=6;}
stats[1443]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,6291456UL))return 2001442;
stats[1444]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545069974016ULL,6291456UL))return 2001443;
stats[1445]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545076265472ULL),((void*)545063682560ULL),((void*)545069974016ULL),((void*)545037482752ULL),((void*)548112990208ULL),((void*)545036915200ULL),((void*)545036906496ULL));
stats[1446]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001445;}
stats[1447]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545037482752ULL),((void*)545036906496ULL));
stats[1448]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545037483008ULL),((void*)545036906496ULL));
stats[1449]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545036908032ULL),((void*)545036906496ULL));
stats[1450]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545036908288ULL),((void*)545036906496ULL));
stats[1451]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545036908544ULL),((void*)545036906496ULL));
stats[1452]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076265472ULL)[r];unsigned b=((const unsigned*)545076265472ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001451;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561750016ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001451;stats[0]++;stats[1]+=3;}
stats[1453]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076527872ULL)[r];unsigned b=((const unsigned*)545076527872ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001452;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561752064ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001452;stats[0]++;stats[1]+=3;}
stats[1454]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076790272ULL)[r];unsigned b=((const unsigned*)545076790272ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001453;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561754112ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001453;stats[0]++;stats[1]+=3;}
stats[1455]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077052672ULL)[r];unsigned b=((const unsigned*)545077052672ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001454;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561756160ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001454;stats[0]++;stats[1]+=3;}
stats[1456]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077315072ULL)[r];unsigned b=((const unsigned*)545077315072ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001455;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561758208ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001455;stats[0]++;stats[1]+=3;}
stats[1457]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077577472ULL)[r];unsigned b=((const unsigned*)545077577472ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001456;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561760256ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001456;stats[0]++;stats[1]+=3;}
stats[1458]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063485440ULL,393216UL))return 2001457;
stats[1459]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063878656ULL,393216UL))return 2001458;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023139840ULL),((void*)545063878656ULL),393216UL);
stats[1460]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064271872ULL,393216UL))return 2001459;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023533056ULL),((void*)545064271872ULL),393216UL);
stats[1461]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064665088ULL,393216UL))return 2001460;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023926272ULL),((void*)545064665088ULL),393216UL);
stats[1462]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545065058304ULL,393216UL))return 2001461;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545024319488ULL),((void*)545065058304ULL),393216UL);
stats[1463]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545065451520ULL,393216UL))return 2001462;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545024712704ULL),((void*)545065451520ULL),393216UL);
stats[1464]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545041238272ULL),((void*)545063485440ULL),((void*)545023139840ULL),((void*)545036906496ULL),((void*)545037482752ULL),((void*)548073590784ULL));
stats[1465]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545042024704ULL),((void*)545023533056ULL),((void*)545023926272ULL),((void*)545037483008ULL),((void*)545036908032ULL),((void*)548073582592ULL));
stats[1466]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545043990784ULL),((void*)545024319488ULL),((void*)545024712704ULL),((void*)545036908288ULL),((void*)545036908544ULL),((void*)548073574400ULL));
stats[1467]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138397184ULL)(((void*)545044777216ULL),((void*)545041238272ULL),((void*)545042024704ULL),((void*)545043990784ULL),value1);
stats[1468]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037482752ULL),((void*)545044777216ULL),value1);
stats[1469]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545043990784ULL),((void*)545037486592ULL),((void*)545044777216ULL),((void*)545037482752ULL),((void*)545037479680ULL),value1);
stats[1470]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545037486592ULL),((void*)545043990784ULL),value1);
stats[1471]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545037486592ULL),((void*)545036906496ULL));
stats[1472]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001471;}
stats[1473]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001472;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561762304ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001472;stats[0]++;stats[1]+=3;}
stats[1474]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,131072UL))return 2001473;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545063682560ULL),131072UL);
stats[1475]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545037486592ULL),((void*)545022746624ULL),((void*)545036906496ULL),((void*)548073553920ULL));
stats[1476]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545037617664ULL),((void*)545037486592ULL),value1);
stats[1477]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545037486592ULL),((void*)545037617664ULL),((void*)545036924928ULL),((void*)545036915456ULL));
stats[1478]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036924928ULL),((void*)545037486592ULL),value1);
stats[1479]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545063485440ULL),((void*)545036924928ULL),((void*)545036906496ULL));
stats[1480]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001479;}
stats[1481]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001480;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561764352ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001480;stats[0]++;stats[1]+=3;}
stats[1482]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063551488ULL,786432UL))return 2001481;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022812672ULL),((void*)545063551488ULL),786432UL);
stats[1483]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545037486592ULL),((void*)545022812672ULL),((void*)545036906496ULL),((void*)548073545728ULL));
stats[1484]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545036906496ULL),((void*)545037486592ULL),value1);
stats[1485]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545041238272ULL),((void*)545043990784ULL),((void*)545037486592ULL),((void*)545036906496ULL),((void*)545037483520ULL),((void*)545037483264ULL),value1);
stats[1486]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545042024704ULL),((void*)545041238272ULL),value1);
stats[1487]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545041238272ULL),((void*)545042024704ULL),value1);
stats[1488]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036906496ULL),value1);
stats[1489]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545036906752ULL),value0,value1);
stats[1490]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036924928ULL),((void*)545038944512ULL),value1);
stats[1491]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545037470464ULL),((void*)545041238272ULL),((void*)545037454336ULL),((void*)545036906496ULL));
stats[1492]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545037470464ULL),((void*)545037454336ULL));
stats[1493]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001492;}
stats[1494]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001493;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561766400ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001493;stats[0]++;stats[1]+=3;}
stats[1495]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,1048576UL))return 2001494;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022943744ULL),((void*)545063682560ULL),1048576UL);
stats[1496]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545037470464ULL),((void*)545022943744ULL),((void*)545037454336ULL),((void*)548073512960ULL));
stats[1497]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545138487296ULL)(((void*)545036907008ULL),((void*)545037470464ULL),value1);
stats[1498]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138483200ULL)(((void*)545043990784ULL),((void*)545037470464ULL),((void*)545036907008ULL),((void*)545037466624ULL),value1);
stats[1499]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545037470464ULL),((void*)545043990784ULL),((void*)545930379264ULL),value1,value0);
stats[1500]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545043990784ULL),((void*)545037470464ULL),((void*)545963409408ULL),((void*)545036906752ULL),((void*)545036906496ULL));
stats[1501]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545037470464ULL),((void*)545043990784ULL),value1);
stats[1502]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545063485440ULL),((void*)545037470464ULL),((void*)545037466624ULL));
stats[1503]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001502;}
stats[1504]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001503;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561768448ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001503;stats[0]++;stats[1]+=3;}
stats[1505]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063748096ULL,786432UL))return 2001504;
stats[1506]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545041238272ULL),((void*)545063748096ULL),((void*)545037466624ULL),((void*)548073504768ULL));
stats[1507]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037466624ULL),((void*)545041238272ULL),value1);
stats[1508]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545037470464ULL),((void*)545042024704ULL),((void*)545041238272ULL),((void*)545037466624ULL),((void*)545037460480ULL),value1);
stats[1509]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545038256896ULL),((void*)545037470464ULL),value1);
stats[1510]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545041238272ULL),((void*)545038256896ULL),((void*)545037457408ULL),((void*)545036906496ULL));
stats[1511]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545063485440ULL),((void*)545041238272ULL),((void*)545037466624ULL));
stats[1512]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001511;}
stats[1513]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001512;}
{struct Submit submit={5,6000,0,6,0,0,18446743530561770496ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001512;stats[0]++;stats[1]+=6;}
stats[1514]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001513;}
{struct Submit submit={5,6000,0,6,0,0,18446743530561772544ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001513;stats[0]++;stats[1]+=6;}
stats[1515]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,6291456UL))return 2001514;
stats[1516]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545069974016ULL,6291456UL))return 2001515;
stats[1517]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545076265472ULL),((void*)545063682560ULL),((void*)545069974016ULL),((void*)545037466624ULL),((void*)548112891904ULL),((void*)545036915712ULL),((void*)545037454336ULL));
stats[1518]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001517;}
stats[1519]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545037466624ULL),((void*)545037454336ULL));
stats[1520]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545037466880ULL),((void*)545037454336ULL));
stats[1521]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545037455872ULL),((void*)545037454336ULL));
stats[1522]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545037456128ULL),((void*)545037454336ULL));
stats[1523]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545037456384ULL),((void*)545037454336ULL));
stats[1524]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076265472ULL)[r];unsigned b=((const unsigned*)545076265472ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001523;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561774592ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001523;stats[0]++;stats[1]+=3;}
stats[1525]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076527872ULL)[r];unsigned b=((const unsigned*)545076527872ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001524;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561776640ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001524;stats[0]++;stats[1]+=3;}
stats[1526]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076790272ULL)[r];unsigned b=((const unsigned*)545076790272ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001525;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561778688ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001525;stats[0]++;stats[1]+=3;}
stats[1527]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077052672ULL)[r];unsigned b=((const unsigned*)545077052672ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001526;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561780736ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001526;stats[0]++;stats[1]+=3;}
stats[1528]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077315072ULL)[r];unsigned b=((const unsigned*)545077315072ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001527;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561782784ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001527;stats[0]++;stats[1]+=3;}
stats[1529]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077577472ULL)[r];unsigned b=((const unsigned*)545077577472ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001528;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561784832ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001528;stats[0]++;stats[1]+=3;}
stats[1530]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063485440ULL,393216UL))return 2001529;
stats[1531]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063878656ULL,393216UL))return 2001530;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023139840ULL),((void*)545063878656ULL),393216UL);
stats[1532]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064271872ULL,393216UL))return 2001531;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023533056ULL),((void*)545064271872ULL),393216UL);
stats[1533]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064665088ULL,393216UL))return 2001532;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023926272ULL),((void*)545064665088ULL),393216UL);
stats[1534]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545065058304ULL,393216UL))return 2001533;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545024319488ULL),((void*)545065058304ULL),393216UL);
stats[1535]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545065451520ULL,393216UL))return 2001534;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545024712704ULL),((void*)545065451520ULL),393216UL);
stats[1536]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545038256896ULL),((void*)545063485440ULL),((void*)545023139840ULL),((void*)545037454336ULL),((void*)545037466624ULL),((void*)548073537536ULL));
stats[1537]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545041238272ULL),((void*)545023533056ULL),((void*)545023926272ULL),((void*)545037466880ULL),((void*)545037455872ULL),((void*)548073529344ULL));
stats[1538]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545042024704ULL),((void*)545024319488ULL),((void*)545024712704ULL),((void*)545037456128ULL),((void*)545037456384ULL),((void*)548073521152ULL));
stats[1539]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138397184ULL)(((void*)545043990784ULL),((void*)545038256896ULL),((void*)545041238272ULL),((void*)545042024704ULL),value1);
stats[1540]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037466624ULL),((void*)545043990784ULL),value1);
stats[1541]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545038256896ULL),((void*)545037470464ULL),((void*)545043990784ULL),((void*)545037466624ULL),((void*)545037463552ULL),value1);
stats[1542]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545037470464ULL),((void*)545038256896ULL),value1);
stats[1543]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545037470464ULL),((void*)545036906496ULL));
stats[1544]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001543;}
stats[1545]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001544;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561786880ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001544;stats[0]++;stats[1]+=3;}
stats[1546]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,131072UL))return 2001545;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545063682560ULL),131072UL);
stats[1547]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545037470464ULL),((void*)545022746624ULL),((void*)545036906496ULL),((void*)548073500672ULL));
stats[1548]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545037601536ULL),((void*)545037470464ULL),value1);
stats[1549]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545037470464ULL),((void*)545037601536ULL),((void*)545036924928ULL),((void*)545036915968ULL));
stats[1550]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036924928ULL),((void*)545037470464ULL),value1);
stats[1551]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545063485440ULL),((void*)545036924928ULL),((void*)545036906496ULL));
stats[1552]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001551;}
stats[1553]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001552;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561788928ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001552;stats[0]++;stats[1]+=3;}
stats[1554]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063551488ULL,786432UL))return 2001553;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022812672ULL),((void*)545063551488ULL),786432UL);
stats[1555]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545037470464ULL),((void*)545022812672ULL),((void*)545036906496ULL),((void*)548073492480ULL));
stats[1556]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545036906496ULL),((void*)545037470464ULL),value1);
stats[1557]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545041238272ULL),((void*)545038256896ULL),((void*)545037470464ULL),((void*)545036906496ULL),((void*)545037467392ULL),((void*)545037467136ULL),value1);
stats[1558]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545042024704ULL),((void*)545041238272ULL),value1);
stats[1559]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545041238272ULL),((void*)545042024704ULL),value1);
stats[1560]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036906496ULL),value1);
stats[1561]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545036906752ULL),value0,value1);
stats[1562]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036924928ULL),((void*)545039075584ULL),value1);
stats[1563]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545037454336ULL),((void*)545041238272ULL),((void*)545037438208ULL),((void*)545036906496ULL));
stats[1564]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545037454336ULL),((void*)545037438208ULL));
stats[1565]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001564;}
stats[1566]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001565;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561790976ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001565;stats[0]++;stats[1]+=3;}
stats[1567]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,1048576UL))return 2001566;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022943744ULL),((void*)545063682560ULL),1048576UL);
stats[1568]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545037454336ULL),((void*)545022943744ULL),((void*)545037438208ULL),((void*)548073459712ULL));
stats[1569]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545138487296ULL)(((void*)545036907008ULL),((void*)545037454336ULL),value1);
stats[1570]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138483200ULL)(((void*)545043990784ULL),((void*)545037454336ULL),((void*)545036907008ULL),((void*)545037450496ULL),value1);
stats[1571]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545037454336ULL),((void*)545043990784ULL),((void*)545930379264ULL),value1,value0);
stats[1572]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545043990784ULL),((void*)545037454336ULL),((void*)545963409408ULL),((void*)545036906752ULL),((void*)545036906496ULL));
stats[1573]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545037454336ULL),((void*)545043990784ULL),value1);
stats[1574]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545063485440ULL),((void*)545037454336ULL),((void*)545037450496ULL));
stats[1575]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001574;}
stats[1576]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001575;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561793024ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001575;stats[0]++;stats[1]+=3;}
stats[1577]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063748096ULL,786432UL))return 2001576;
stats[1578]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545041238272ULL),((void*)545063748096ULL),((void*)545037450496ULL),((void*)548073451520ULL));
stats[1579]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037450496ULL),((void*)545041238272ULL),value1);
stats[1580]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545037454336ULL),((void*)545042024704ULL),((void*)545041238272ULL),((void*)545037450496ULL),((void*)545037444352ULL),value1);
stats[1581]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545038240768ULL),((void*)545037454336ULL),value1);
stats[1582]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545041238272ULL),((void*)545038240768ULL),((void*)545037441280ULL),((void*)545036906496ULL));
stats[1583]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545063485440ULL),((void*)545041238272ULL),((void*)545037450496ULL));
stats[1584]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001583;}
stats[1585]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001584;}
{struct Submit submit={5,6000,0,6,0,0,18446743530561795072ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001584;stats[0]++;stats[1]+=6;}
stats[1586]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001585;}
{struct Submit submit={5,6000,0,6,0,0,18446743530561797120ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001585;stats[0]++;stats[1]+=6;}
stats[1587]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,6291456UL))return 2001586;
stats[1588]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545069974016ULL,6291456UL))return 2001587;
stats[1589]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545076265472ULL),((void*)545063682560ULL),((void*)545069974016ULL),((void*)545037450496ULL),((void*)548111548416ULL),((void*)545036916224ULL),((void*)545037438208ULL));
stats[1590]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001589;}
stats[1591]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545037450496ULL),((void*)545037438208ULL));
stats[1592]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545037450752ULL),((void*)545037438208ULL));
stats[1593]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545037439744ULL),((void*)545037438208ULL));
stats[1594]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545037440000ULL),((void*)545037438208ULL));
stats[1595]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545037440256ULL),((void*)545037438208ULL));
stats[1596]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076265472ULL)[r];unsigned b=((const unsigned*)545076265472ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001595;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561799168ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001595;stats[0]++;stats[1]+=3;}
stats[1597]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076527872ULL)[r];unsigned b=((const unsigned*)545076527872ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001596;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561801216ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001596;stats[0]++;stats[1]+=3;}
stats[1598]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076790272ULL)[r];unsigned b=((const unsigned*)545076790272ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001597;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561803264ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001597;stats[0]++;stats[1]+=3;}
stats[1599]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077052672ULL)[r];unsigned b=((const unsigned*)545077052672ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001598;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561805312ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001598;stats[0]++;stats[1]+=3;}
stats[1600]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077315072ULL)[r];unsigned b=((const unsigned*)545077315072ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001599;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561807360ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001599;stats[0]++;stats[1]+=3;}
stats[1601]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077577472ULL)[r];unsigned b=((const unsigned*)545077577472ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001600;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561809408ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001600;stats[0]++;stats[1]+=3;}
stats[1602]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063485440ULL,393216UL))return 2001601;
stats[1603]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063878656ULL,393216UL))return 2001602;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023139840ULL),((void*)545063878656ULL),393216UL);
stats[1604]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064271872ULL,393216UL))return 2001603;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023533056ULL),((void*)545064271872ULL),393216UL);
stats[1605]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064665088ULL,393216UL))return 2001604;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023926272ULL),((void*)545064665088ULL),393216UL);
stats[1606]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545065058304ULL,393216UL))return 2001605;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545024319488ULL),((void*)545065058304ULL),393216UL);
stats[1607]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545065451520ULL,393216UL))return 2001606;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545024712704ULL),((void*)545065451520ULL),393216UL);
stats[1608]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545038240768ULL),((void*)545063485440ULL),((void*)545023139840ULL),((void*)545037438208ULL),((void*)545037450496ULL),((void*)548073484288ULL));
stats[1609]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545041238272ULL),((void*)545023533056ULL),((void*)545023926272ULL),((void*)545037450752ULL),((void*)545037439744ULL),((void*)548073476096ULL));
stats[1610]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545042024704ULL),((void*)545024319488ULL),((void*)545024712704ULL),((void*)545037440000ULL),((void*)545037440256ULL),((void*)548073467904ULL));
stats[1611]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138397184ULL)(((void*)545043990784ULL),((void*)545038240768ULL),((void*)545041238272ULL),((void*)545042024704ULL),value1);
stats[1612]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037450496ULL),((void*)545043990784ULL),value1);
stats[1613]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545038240768ULL),((void*)545037454336ULL),((void*)545043990784ULL),((void*)545037450496ULL),((void*)545037447424ULL),value1);
stats[1614]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545037454336ULL),((void*)545038240768ULL),value1);
stats[1615]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545037454336ULL),((void*)545036906496ULL));
stats[1616]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001615;}
stats[1617]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001616;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561811456ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001616;stats[0]++;stats[1]+=3;}
stats[1618]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,131072UL))return 2001617;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545063682560ULL),131072UL);
stats[1619]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545039027200ULL),((void*)545022746624ULL),((void*)545036906496ULL),((void*)548073447424ULL));
stats[1620]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545037454336ULL),((void*)545039027200ULL),value1);
stats[1621]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545039027200ULL),((void*)545037454336ULL),((void*)545036924928ULL),((void*)545036916480ULL));
stats[1622]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036924928ULL),((void*)545039027200ULL),value1);
stats[1623]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545063485440ULL),((void*)545036924928ULL),((void*)545036906496ULL));
stats[1624]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001623;}
stats[1625]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001624;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561813504ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001624;stats[0]++;stats[1]+=3;}
stats[1626]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063551488ULL,786432UL))return 2001625;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022812672ULL),((void*)545063551488ULL),786432UL);
stats[1627]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545037454336ULL),((void*)545022812672ULL),((void*)545036906496ULL),((void*)548073439232ULL));
stats[1628]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545036906496ULL),((void*)545037454336ULL),value1);
stats[1629]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545041238272ULL),((void*)545038240768ULL),((void*)545037454336ULL),((void*)545036906496ULL),((void*)545037451264ULL),((void*)545037451008ULL),value1);
stats[1630]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545042024704ULL),((void*)545041238272ULL),value1);
stats[1631]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545041238272ULL),((void*)545042024704ULL),value1);
stats[1632]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036906496ULL),value1);
stats[1633]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545036906752ULL),value0,value1);
stats[1634]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036924928ULL),((void*)545039206656ULL),value1);
stats[1635]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545037438208ULL),((void*)545041238272ULL),((void*)545037421568ULL),((void*)545036906496ULL));
stats[1636]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545037438208ULL),((void*)545037421568ULL));
stats[1637]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001636;}
stats[1638]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001637;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561815552ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001637;stats[0]++;stats[1]+=3;}
stats[1639]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,2097152UL))return 2001638;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022943744ULL),((void*)545063682560ULL),2097152UL);
stats[1640]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232273408ULL)(((void*)545043990784ULL),((void*)545022943744ULL),((void*)545037421568ULL),((void*)548073398272ULL));
stats[1641]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545138049024ULL)(((void*)545036907008ULL),((void*)545043990784ULL),value1);
stats[1642]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138044928ULL)(((void*)545046087936ULL),((void*)545043990784ULL),((void*)545036907008ULL),((void*)545037433856ULL),value1);
stats[1643]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139306496ULL)(((void*)545043990784ULL),((void*)545046087936ULL),((void*)545546043392ULL),value1,value0);
stats[1644]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139290112ULL)(((void*)545046087936ULL),((void*)545043990784ULL),((void*)545962360832ULL),((void*)545036906752ULL),((void*)545036906496ULL));
stats[1645]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139286016ULL)(((void*)545037438208ULL),((void*)545046087936ULL),value1);
stats[1646]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139281920ULL)(((void*)545043990784ULL),((void*)545046087936ULL),value1);
stats[1647]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545063485440ULL),((void*)545037438208ULL),((void*)545037433856ULL));
stats[1648]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545063747840ULL),((void*)545043990784ULL),((void*)545037434112ULL));
stats[1649]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001648;}
stats[1650]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,262400ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001649;}
stats[1651]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001650;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561817600ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001650;stats[0]++;stats[1]+=3;}
stats[1652]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545063747840ULL)[r];unsigned b=((const unsigned*)545063747840ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001651;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561819648ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001651;stats[0]++;stats[1]+=3;}
stats[1653]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064010240ULL,393216UL))return 2001652;
stats[1654]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064403456ULL,393216UL))return 2001653;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545064403456ULL),393216UL);
stats[1655]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545041238272ULL),((void*)545064010240ULL),((void*)545022746624ULL),((void*)545037433856ULL),((void*)545037434112ULL),((void*)548073381888ULL));
stats[1656]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037433856ULL),((void*)545041238272ULL),value1);
stats[1657]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545037438208ULL),((void*)545042024704ULL),((void*)545041238272ULL),((void*)545037433856ULL),((void*)545037427712ULL),value1);
stats[1658]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545038224640ULL),((void*)545037438208ULL),value1);
stats[1659]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545041238272ULL),((void*)545038224640ULL),((void*)545037424640ULL),((void*)545036906496ULL));
stats[1660]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545063485440ULL),((void*)545041238272ULL),((void*)545037433856ULL));
stats[1661]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001660;}
stats[1662]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001661;}
{struct Submit submit={5,6000,0,6,0,0,18446743530561821696ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001661;stats[0]++;stats[1]+=6;}
stats[1663]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001662;}
{struct Submit submit={5,6000,0,6,0,0,18446743530561823744ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001662;stats[0]++;stats[1]+=6;}
stats[1664]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,6291456UL))return 2001663;
stats[1665]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545069974016ULL,6291456UL))return 2001664;
stats[1666]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545076265472ULL),((void*)545063682560ULL),((void*)545069974016ULL),((void*)545037433856ULL),((void*)548111450112ULL),((void*)545036916736ULL),((void*)545037421568ULL));
stats[1667]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001666;}
stats[1668]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545037433856ULL),((void*)545037421568ULL));
stats[1669]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545037434112ULL),((void*)545037421568ULL));
stats[1670]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545037434368ULL),((void*)545037421568ULL));
stats[1671]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545037434624ULL),((void*)545037421568ULL));
stats[1672]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545037423104ULL),((void*)545037421568ULL));
stats[1673]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076265472ULL)[r];unsigned b=((const unsigned*)545076265472ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001672;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561825792ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001672;stats[0]++;stats[1]+=3;}
stats[1674]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076527872ULL)[r];unsigned b=((const unsigned*)545076527872ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001673;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561827840ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001673;stats[0]++;stats[1]+=3;}
stats[1675]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076790272ULL)[r];unsigned b=((const unsigned*)545076790272ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001674;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561829888ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001674;stats[0]++;stats[1]+=3;}
stats[1676]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077052672ULL)[r];unsigned b=((const unsigned*)545077052672ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001675;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561831936ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001675;stats[0]++;stats[1]+=3;}
stats[1677]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077315072ULL)[r];unsigned b=((const unsigned*)545077315072ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001676;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561833984ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001676;stats[0]++;stats[1]+=3;}
stats[1678]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077577472ULL)[r];unsigned b=((const unsigned*)545077577472ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001677;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561836032ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001677;stats[0]++;stats[1]+=3;}
stats[1679]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063485440ULL,393216UL))return 2001678;
stats[1680]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063878656ULL,393216UL))return 2001679;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023139840ULL),((void*)545063878656ULL),393216UL);
stats[1681]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064271872ULL,393216UL))return 2001680;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023533056ULL),((void*)545064271872ULL),393216UL);
stats[1682]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064665088ULL,393216UL))return 2001681;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023926272ULL),((void*)545064665088ULL),393216UL);
stats[1683]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545065058304ULL,393216UL))return 2001682;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545024319488ULL),((void*)545065058304ULL),393216UL);
stats[1684]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545065451520ULL,393216UL))return 2001683;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545024712704ULL),((void*)545065451520ULL),393216UL);
stats[1685]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545038224640ULL),((void*)545063485440ULL),((void*)545023139840ULL),((void*)545037421568ULL),((void*)545037433856ULL),((void*)548073431040ULL));
stats[1686]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545041238272ULL),((void*)545023533056ULL),((void*)545023926272ULL),((void*)545037434112ULL),((void*)545037434368ULL),((void*)548073422848ULL));
stats[1687]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545042024704ULL),((void*)545024319488ULL),((void*)545024712704ULL),((void*)545037434624ULL),((void*)545037423104ULL),((void*)548073414656ULL));
stats[1688]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138397184ULL)(((void*)545043990784ULL),((void*)545038224640ULL),((void*)545041238272ULL),((void*)545042024704ULL),value1);
stats[1689]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037433856ULL),((void*)545043990784ULL),value1);
stats[1690]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545038224640ULL),((void*)545037438208ULL),((void*)545043990784ULL),((void*)545037433856ULL),((void*)545037430784ULL),value1);
stats[1691]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545037438208ULL),((void*)545038224640ULL),value1);
stats[1692]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545037438208ULL),((void*)545036906496ULL));
stats[1693]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001692;}
stats[1694]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001693;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561838080ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001693;stats[0]++;stats[1]+=3;}
stats[1695]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,131072UL))return 2001694;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545063682560ULL),131072UL);
stats[1696]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545039011072ULL),((void*)545022746624ULL),((void*)545036906496ULL),((void*)548073377792ULL));
stats[1697]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545039142144ULL),((void*)545039011072ULL),value1);
stats[1698]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545039011072ULL),((void*)545039142144ULL),((void*)545036924928ULL),((void*)545036916992ULL));
stats[1699]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545039142144ULL),((void*)545039011072ULL),value1);
stats[1700]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545063485440ULL),((void*)545039142144ULL),((void*)545036906496ULL));
stats[1701]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001700;}
stats[1702]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001701;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561840128ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001701;stats[0]++;stats[1]+=3;}
stats[1703]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063551488ULL,786432UL))return 2001702;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022812672ULL),((void*)545063551488ULL),786432UL);
stats[1704]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545037438208ULL),((void*)545022812672ULL),((void*)545036906496ULL),((void*)548073369600ULL));
stats[1705]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545036906496ULL),((void*)545037438208ULL),value1);
stats[1706]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545041238272ULL),((void*)545038224640ULL),((void*)545037438208ULL),((void*)545036906496ULL),((void*)545037435136ULL),((void*)545037434880ULL),value1);
stats[1707]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545042024704ULL),((void*)545041238272ULL),value1);
stats[1708]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545041238272ULL),((void*)545042024704ULL),value1);
stats[1709]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036906496ULL),value1);
stats[1710]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545036906752ULL),value0,value1);
stats[1711]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036924928ULL),((void*)545039337728ULL),value1);
stats[1712]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545037421568ULL),((void*)545041238272ULL),((void*)545037405440ULL),((void*)545036906496ULL));
stats[1713]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545037421568ULL),((void*)545037405440ULL));
stats[1714]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001713;}
stats[1715]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001714;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561842176ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001714;stats[0]++;stats[1]+=3;}
stats[1716]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,1048576UL))return 2001715;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022943744ULL),((void*)545063682560ULL),1048576UL);
stats[1717]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545037421568ULL),((void*)545022943744ULL),((void*)545037405440ULL),((void*)548073336832ULL));
stats[1718]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545138487296ULL)(((void*)545036907008ULL),((void*)545037421568ULL),value1);
stats[1719]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138483200ULL)(((void*)545043990784ULL),((void*)545037421568ULL),((void*)545036907008ULL),((void*)545037417728ULL),value1);
stats[1720]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545037421568ULL),((void*)545043990784ULL),((void*)545930379264ULL),value1,value0);
stats[1721]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545043990784ULL),((void*)545037421568ULL),((void*)545963409408ULL),((void*)545036906752ULL),((void*)545036906496ULL));
stats[1722]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545037421568ULL),((void*)545043990784ULL),value1);
stats[1723]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545063485440ULL),((void*)545037421568ULL),((void*)545037417728ULL));
stats[1724]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001723;}
stats[1725]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001724;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561844224ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001724;stats[0]++;stats[1]+=3;}
stats[1726]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063748096ULL,786432UL))return 2001725;
stats[1727]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545041238272ULL),((void*)545063748096ULL),((void*)545037417728ULL),((void*)548073328640ULL));
stats[1728]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037417728ULL),((void*)545041238272ULL),value1);
stats[1729]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545037421568ULL),((void*)545042024704ULL),((void*)545041238272ULL),((void*)545037417728ULL),((void*)545037411584ULL),value1);
stats[1730]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545038208000ULL),((void*)545037421568ULL),value1);
stats[1731]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545041238272ULL),((void*)545038208000ULL),((void*)545037408512ULL),((void*)545036906496ULL));
stats[1732]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545063485440ULL),((void*)545041238272ULL),((void*)545037417728ULL));
stats[1733]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001732;}
stats[1734]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001733;}
{struct Submit submit={5,6000,0,6,0,0,18446743530561846272ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001733;stats[0]++;stats[1]+=6;}
stats[1735]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001734;}
{struct Submit submit={5,6000,0,6,0,0,18446743530561848320ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001734;stats[0]++;stats[1]+=6;}
stats[1736]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,6291456UL))return 2001735;
stats[1737]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545069974016ULL,6291456UL))return 2001736;
stats[1738]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545076265472ULL),((void*)545063682560ULL),((void*)545069974016ULL),((void*)545037417728ULL),((void*)548111351808ULL),((void*)545036917248ULL),((void*)545037405440ULL));
stats[1739]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001738;}
stats[1740]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545037417728ULL),((void*)545037405440ULL));
stats[1741]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545037417984ULL),((void*)545037405440ULL));
stats[1742]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545037406976ULL),((void*)545037405440ULL));
stats[1743]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545037407232ULL),((void*)545037405440ULL));
stats[1744]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545037407488ULL),((void*)545037405440ULL));
stats[1745]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076265472ULL)[r];unsigned b=((const unsigned*)545076265472ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001744;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561850368ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001744;stats[0]++;stats[1]+=3;}
stats[1746]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076527872ULL)[r];unsigned b=((const unsigned*)545076527872ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001745;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561852416ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001745;stats[0]++;stats[1]+=3;}
stats[1747]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076790272ULL)[r];unsigned b=((const unsigned*)545076790272ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001746;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561854464ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001746;stats[0]++;stats[1]+=3;}
stats[1748]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077052672ULL)[r];unsigned b=((const unsigned*)545077052672ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001747;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561856512ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001747;stats[0]++;stats[1]+=3;}
stats[1749]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077315072ULL)[r];unsigned b=((const unsigned*)545077315072ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001748;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561858560ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001748;stats[0]++;stats[1]+=3;}
stats[1750]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077577472ULL)[r];unsigned b=((const unsigned*)545077577472ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001749;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561860608ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001749;stats[0]++;stats[1]+=3;}
stats[1751]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063485440ULL,393216UL))return 2001750;
stats[1752]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063878656ULL,393216UL))return 2001751;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023139840ULL),((void*)545063878656ULL),393216UL);
stats[1753]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064271872ULL,393216UL))return 2001752;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023533056ULL),((void*)545064271872ULL),393216UL);
stats[1754]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064665088ULL,393216UL))return 2001753;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023926272ULL),((void*)545064665088ULL),393216UL);
stats[1755]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545065058304ULL,393216UL))return 2001754;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545024319488ULL),((void*)545065058304ULL),393216UL);
stats[1756]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545065451520ULL,393216UL))return 2001755;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545024712704ULL),((void*)545065451520ULL),393216UL);
stats[1757]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545038208000ULL),((void*)545063485440ULL),((void*)545023139840ULL),((void*)545037405440ULL),((void*)545037417728ULL),((void*)548073361408ULL));
stats[1758]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545041238272ULL),((void*)545023533056ULL),((void*)545023926272ULL),((void*)545037417984ULL),((void*)545037406976ULL),((void*)548073353216ULL));
stats[1759]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545042024704ULL),((void*)545024319488ULL),((void*)545024712704ULL),((void*)545037407232ULL),((void*)545037407488ULL),((void*)548073345024ULL));
stats[1760]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138397184ULL)(((void*)545043990784ULL),((void*)545038208000ULL),((void*)545041238272ULL),((void*)545042024704ULL),value1);
stats[1761]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037417728ULL),((void*)545043990784ULL),value1);
stats[1762]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545038208000ULL),((void*)545037421568ULL),((void*)545043990784ULL),((void*)545037417728ULL),((void*)545037414656ULL),value1);
stats[1763]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545037421568ULL),((void*)545038208000ULL),value1);
stats[1764]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545037421568ULL),((void*)545036906496ULL));
stats[1765]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001764;}
stats[1766]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001765;}
{struct Submit submit={5,6000,0,3,0,0,18446743530561862656ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001765;stats[0]++;stats[1]+=3;}
stats[1767]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,131072UL))return 2001766;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545063682560ULL),131072UL);
stats[1768]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545038994432ULL),((void*)545022746624ULL),((void*)545036906496ULL),((void*)548073324544ULL));
stats[1769]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545039125504ULL),((void*)545038994432ULL),value1);
stats[1770]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545038994432ULL),((void*)545039125504ULL),((void*)545036924928ULL),((void*)545036917504ULL));
stats[1771]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036924928ULL),((void*)545038994432ULL),value1);
stats[1772]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545063485440ULL),((void*)545036924928ULL),((void*)545036906496ULL));
stats[1773]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001772;}
stats[1774]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001773;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373805568ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001773;stats[0]++;stats[1]+=3;}
stats[1775]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063551488ULL,786432UL))return 2001774;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022812672ULL),((void*)545063551488ULL),786432UL);
stats[1776]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545037421568ULL),((void*)545022812672ULL),((void*)545036906496ULL),((void*)548073316352ULL));
stats[1777]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545036906496ULL),((void*)545037421568ULL),value1);
stats[1778]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545041238272ULL),((void*)545038208000ULL),((void*)545037421568ULL),((void*)545036906496ULL),((void*)545037418496ULL),((void*)545037418240ULL),value1);
stats[1779]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545042024704ULL),((void*)545041238272ULL),value1);
stats[1780]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545041238272ULL),((void*)545042024704ULL),value1);
stats[1781]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036906496ULL),value1);
stats[1782]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545036906752ULL),value0,value1);
stats[1783]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036924928ULL),((void*)545039468800ULL),value1);
stats[1784]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545037405440ULL),((void*)545041238272ULL),((void*)545037389312ULL),((void*)545036906496ULL));
stats[1785]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545037405440ULL),((void*)545037389312ULL));
stats[1786]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001785;}
stats[1787]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001786;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373807616ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001786;stats[0]++;stats[1]+=3;}
stats[1788]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,1048576UL))return 2001787;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022943744ULL),((void*)545063682560ULL),1048576UL);
stats[1789]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545037405440ULL),((void*)545022943744ULL),((void*)545037389312ULL),((void*)548073283584ULL));
stats[1790]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545138487296ULL)(((void*)545036907008ULL),((void*)545037405440ULL),value1);
stats[1791]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138483200ULL)(((void*)545038454016ULL),((void*)545037405440ULL),((void*)545036907008ULL),((void*)545037401600ULL),value1);
stats[1792]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545037405440ULL),((void*)545038454016ULL),((void*)545930379264ULL),value1,value0);
stats[1793]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545038454016ULL),((void*)545037405440ULL),((void*)545963409408ULL),((void*)545036906752ULL),((void*)545036906496ULL));
stats[1794]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545037405440ULL),((void*)545038454016ULL),value1);
stats[1795]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545063485440ULL),((void*)545037405440ULL),((void*)545037401600ULL));
stats[1796]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001795;}
stats[1797]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001796;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373809664ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001796;stats[0]++;stats[1]+=3;}
stats[1798]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063748096ULL,786432UL))return 2001797;
stats[1799]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545041238272ULL),((void*)545063748096ULL),((void*)545037401600ULL),((void*)548073275392ULL));
stats[1800]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037401600ULL),((void*)545041238272ULL),value1);
stats[1801]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545037405440ULL),((void*)545042024704ULL),((void*)545041238272ULL),((void*)545037401600ULL),((void*)545037395456ULL),value1);
stats[1802]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545038191872ULL),((void*)545037405440ULL),value1);
stats[1803]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545041238272ULL),((void*)545038191872ULL),((void*)545037392384ULL),((void*)545036906496ULL));
stats[1804]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545063485440ULL),((void*)545041238272ULL),((void*)545037401600ULL));
stats[1805]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001804;}
stats[1806]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001805;}
{struct Submit submit={5,6000,0,6,0,0,18446743525373811712ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001805;stats[0]++;stats[1]+=6;}
stats[1807]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001806;}
{struct Submit submit={5,6000,0,6,0,0,18446743525373813760ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001806;stats[0]++;stats[1]+=6;}
stats[1808]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,6291456UL))return 2001807;
stats[1809]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545069974016ULL,6291456UL))return 2001808;
stats[1810]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545076265472ULL),((void*)545063682560ULL),((void*)545069974016ULL),((void*)545037401600ULL),((void*)548111253504ULL),((void*)545036917760ULL),((void*)545037389312ULL));
stats[1811]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001810;}
stats[1812]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545037401600ULL),((void*)545037389312ULL));
stats[1813]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545037401856ULL),((void*)545037389312ULL));
stats[1814]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545037390848ULL),((void*)545037389312ULL));
stats[1815]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545037391104ULL),((void*)545037389312ULL));
stats[1816]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545037391360ULL),((void*)545037389312ULL));
stats[1817]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076265472ULL)[r];unsigned b=((const unsigned*)545076265472ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001816;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373815808ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001816;stats[0]++;stats[1]+=3;}
stats[1818]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076527872ULL)[r];unsigned b=((const unsigned*)545076527872ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001817;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373817856ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001817;stats[0]++;stats[1]+=3;}
stats[1819]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076790272ULL)[r];unsigned b=((const unsigned*)545076790272ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001818;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373819904ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001818;stats[0]++;stats[1]+=3;}
stats[1820]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077052672ULL)[r];unsigned b=((const unsigned*)545077052672ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001819;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373821952ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001819;stats[0]++;stats[1]+=3;}
stats[1821]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077315072ULL)[r];unsigned b=((const unsigned*)545077315072ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001820;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373824000ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001820;stats[0]++;stats[1]+=3;}
stats[1822]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077577472ULL)[r];unsigned b=((const unsigned*)545077577472ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001821;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373826048ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001821;stats[0]++;stats[1]+=3;}
stats[1823]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063485440ULL,393216UL))return 2001822;
stats[1824]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063878656ULL,393216UL))return 2001823;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023139840ULL),((void*)545063878656ULL),393216UL);
stats[1825]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064271872ULL,393216UL))return 2001824;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023533056ULL),((void*)545064271872ULL),393216UL);
stats[1826]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064665088ULL,393216UL))return 2001825;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023926272ULL),((void*)545064665088ULL),393216UL);
stats[1827]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545065058304ULL,393216UL))return 2001826;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545024319488ULL),((void*)545065058304ULL),393216UL);
stats[1828]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545065451520ULL,393216UL))return 2001827;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545024712704ULL),((void*)545065451520ULL),393216UL);
stats[1829]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545038191872ULL),((void*)545063485440ULL),((void*)545023139840ULL),((void*)545037389312ULL),((void*)545037401600ULL),((void*)548073308160ULL));
stats[1830]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545041238272ULL),((void*)545023533056ULL),((void*)545023926272ULL),((void*)545037401856ULL),((void*)545037390848ULL),((void*)548073299968ULL));
stats[1831]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545042024704ULL),((void*)545024319488ULL),((void*)545024712704ULL),((void*)545037391104ULL),((void*)545037391360ULL),((void*)548073291776ULL));
stats[1832]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138397184ULL)(((void*)545043990784ULL),((void*)545038191872ULL),((void*)545041238272ULL),((void*)545042024704ULL),value1);
stats[1833]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037401600ULL),((void*)545043990784ULL),value1);
stats[1834]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545038191872ULL),((void*)545037405440ULL),((void*)545043990784ULL),((void*)545037401600ULL),((void*)545037398528ULL),value1);
stats[1835]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545037405440ULL),((void*)545038191872ULL),value1);
stats[1836]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545037405440ULL),((void*)545036906496ULL));
stats[1837]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001836;}
stats[1838]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001837;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373828096ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001837;stats[0]++;stats[1]+=3;}
stats[1839]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,131072UL))return 2001838;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545063682560ULL),131072UL);
stats[1840]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545038978304ULL),((void*)545022746624ULL),((void*)545036906496ULL),((void*)548073271296ULL));
stats[1841]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545039109376ULL),((void*)545038978304ULL),value1);
stats[1842]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545038978304ULL),((void*)545039109376ULL),((void*)545036924928ULL),((void*)545036918016ULL));
stats[1843]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036924928ULL),((void*)545038978304ULL),value1);
stats[1844]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545063485440ULL),((void*)545036924928ULL),((void*)545036906496ULL));
stats[1845]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001844;}
stats[1846]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001845;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373830144ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001845;stats[0]++;stats[1]+=3;}
stats[1847]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063551488ULL,786432UL))return 2001846;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022812672ULL),((void*)545063551488ULL),786432UL);
stats[1848]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545037405440ULL),((void*)545022812672ULL),((void*)545036906496ULL),((void*)548073263104ULL));
stats[1849]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545036906496ULL),((void*)545037405440ULL),value1);
stats[1850]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545041238272ULL),((void*)545038191872ULL),((void*)545037405440ULL),((void*)545036906496ULL),((void*)545037402368ULL),((void*)545037402112ULL),value1);
stats[1851]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545042024704ULL),((void*)545041238272ULL),value1);
stats[1852]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545041238272ULL),((void*)545042024704ULL),value1);
stats[1853]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036906496ULL),value1);
stats[1854]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545036906752ULL),value0,value1);
stats[1855]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036924928ULL),((void*)545039599872ULL),value1);
stats[1856]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545037389312ULL),((void*)545041238272ULL),((void*)545037373184ULL),((void*)545036906496ULL));
stats[1857]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545037389312ULL),((void*)545037373184ULL));
stats[1858]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001857;}
stats[1859]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001858;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373832192ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001858;stats[0]++;stats[1]+=3;}
stats[1860]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,1048576UL))return 2001859;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022943744ULL),((void*)545063682560ULL),1048576UL);
stats[1861]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545037389312ULL),((void*)545022943744ULL),((void*)545037373184ULL),((void*)548073230336ULL));
stats[1862]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545138487296ULL)(((void*)545036907008ULL),((void*)545037389312ULL),value1);
stats[1863]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138483200ULL)(((void*)545038437888ULL),((void*)545037389312ULL),((void*)545036907008ULL),((void*)545037385472ULL),value1);
stats[1864]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545037389312ULL),((void*)545038437888ULL),((void*)545930379264ULL),value1,value0);
stats[1865]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545038437888ULL),((void*)545037389312ULL),((void*)545963409408ULL),((void*)545036906752ULL),((void*)545036906496ULL));
stats[1866]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545037389312ULL),((void*)545038437888ULL),value1);
stats[1867]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545063485440ULL),((void*)545037389312ULL),((void*)545037385472ULL));
stats[1868]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001867;}
stats[1869]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001868;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373834240ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001868;stats[0]++;stats[1]+=3;}
stats[1870]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063748096ULL,786432UL))return 2001869;
stats[1871]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545041238272ULL),((void*)545063748096ULL),((void*)545037385472ULL),((void*)548073222144ULL));
stats[1872]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037385472ULL),((void*)545041238272ULL),value1);
stats[1873]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545037389312ULL),((void*)545042024704ULL),((void*)545041238272ULL),((void*)545037385472ULL),((void*)545037379328ULL),value1);
stats[1874]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545038175744ULL),((void*)545037389312ULL),value1);
stats[1875]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545041238272ULL),((void*)545038175744ULL),((void*)545037376256ULL),((void*)545036906496ULL));
stats[1876]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545063485440ULL),((void*)545041238272ULL),((void*)545037385472ULL));
stats[1877]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001876;}
stats[1878]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001877;}
{struct Submit submit={5,6000,0,6,0,0,18446743525373836288ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001877;stats[0]++;stats[1]+=6;}
stats[1879]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001878;}
{struct Submit submit={5,6000,0,6,0,0,18446743525362500608ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001878;stats[0]++;stats[1]+=6;}
stats[1880]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,6291456UL))return 2001879;
stats[1881]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545069974016ULL,6291456UL))return 2001880;
stats[1882]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545076265472ULL),((void*)545063682560ULL),((void*)545069974016ULL),((void*)545037385472ULL),((void*)548111155200ULL),((void*)545036918272ULL),((void*)545037373184ULL));
stats[1883]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001882;}
stats[1884]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545037385472ULL),((void*)545037373184ULL));
stats[1885]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545037385728ULL),((void*)545037373184ULL));
stats[1886]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545037374720ULL),((void*)545037373184ULL));
stats[1887]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545037374976ULL),((void*)545037373184ULL));
stats[1888]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545037375232ULL),((void*)545037373184ULL));
stats[1889]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076265472ULL)[r];unsigned b=((const unsigned*)545076265472ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001888;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362502656ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001888;stats[0]++;stats[1]+=3;}
stats[1890]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076527872ULL)[r];unsigned b=((const unsigned*)545076527872ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001889;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362504704ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001889;stats[0]++;stats[1]+=3;}
stats[1891]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076790272ULL)[r];unsigned b=((const unsigned*)545076790272ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001890;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362506752ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001890;stats[0]++;stats[1]+=3;}
stats[1892]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077052672ULL)[r];unsigned b=((const unsigned*)545077052672ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001891;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362508800ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001891;stats[0]++;stats[1]+=3;}
stats[1893]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077315072ULL)[r];unsigned b=((const unsigned*)545077315072ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001892;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362510848ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001892;stats[0]++;stats[1]+=3;}
stats[1894]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077577472ULL)[r];unsigned b=((const unsigned*)545077577472ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001893;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362512896ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001893;stats[0]++;stats[1]+=3;}
stats[1895]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063485440ULL,393216UL))return 2001894;
stats[1896]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063878656ULL,393216UL))return 2001895;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023139840ULL),((void*)545063878656ULL),393216UL);
stats[1897]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064271872ULL,393216UL))return 2001896;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023533056ULL),((void*)545064271872ULL),393216UL);
stats[1898]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064665088ULL,393216UL))return 2001897;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023926272ULL),((void*)545064665088ULL),393216UL);
stats[1899]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545065058304ULL,393216UL))return 2001898;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545024319488ULL),((void*)545065058304ULL),393216UL);
stats[1900]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545065451520ULL,393216UL))return 2001899;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545024712704ULL),((void*)545065451520ULL),393216UL);
stats[1901]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545038175744ULL),((void*)545063485440ULL),((void*)545023139840ULL),((void*)545037373184ULL),((void*)545037385472ULL),((void*)548073254912ULL));
stats[1902]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545041238272ULL),((void*)545023533056ULL),((void*)545023926272ULL),((void*)545037385728ULL),((void*)545037374720ULL),((void*)548073246720ULL));
stats[1903]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545042024704ULL),((void*)545024319488ULL),((void*)545024712704ULL),((void*)545037374976ULL),((void*)545037375232ULL),((void*)548073238528ULL));
stats[1904]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138397184ULL)(((void*)545043990784ULL),((void*)545038175744ULL),((void*)545041238272ULL),((void*)545042024704ULL),value1);
stats[1905]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037385472ULL),((void*)545043990784ULL),value1);
stats[1906]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545038175744ULL),((void*)545037389312ULL),((void*)545043990784ULL),((void*)545037385472ULL),((void*)545037382400ULL),value1);
stats[1907]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545037389312ULL),((void*)545038175744ULL),value1);
stats[1908]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545037389312ULL),((void*)545036906496ULL));
stats[1909]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001908;}
stats[1910]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001909;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362514944ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001909;stats[0]++;stats[1]+=3;}
stats[1911]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,131072UL))return 2001910;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545063682560ULL),131072UL);
stats[1912]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545038962176ULL),((void*)545022746624ULL),((void*)545036906496ULL),((void*)548072824832ULL));
stats[1913]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545039093248ULL),((void*)545038962176ULL),value1);
stats[1914]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545038962176ULL),((void*)545039093248ULL),((void*)545036924928ULL),((void*)545036918528ULL));
stats[1915]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036924928ULL),((void*)545038962176ULL),value1);
stats[1916]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545063485440ULL),((void*)545036924928ULL),((void*)545036906496ULL));
stats[1917]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001916;}
stats[1918]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001917;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362516992ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001917;stats[0]++;stats[1]+=3;}
stats[1919]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063551488ULL,786432UL))return 2001918;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022812672ULL),((void*)545063551488ULL),786432UL);
stats[1920]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545037389312ULL),((void*)545022812672ULL),((void*)545036906496ULL),((void*)548072816640ULL));
stats[1921]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545036906496ULL),((void*)545037389312ULL),value1);
stats[1922]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545041238272ULL),((void*)545038175744ULL),((void*)545037389312ULL),((void*)545036906496ULL),((void*)545037386240ULL),((void*)545037385984ULL),value1);
stats[1923]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545042024704ULL),((void*)545041238272ULL),value1);
stats[1924]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545041238272ULL),((void*)545042024704ULL),value1);
stats[1925]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036906496ULL),value1);
stats[1926]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545036906752ULL),value0,value1);
stats[1927]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036924928ULL),((void*)545039730944ULL),value1);
stats[1928]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545037373184ULL),((void*)545041238272ULL),((void*)545037357056ULL),((void*)545036906496ULL));
stats[1929]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545037373184ULL),((void*)545037357056ULL));
stats[1930]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001929;}
stats[1931]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001930;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362519040ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001930;stats[0]++;stats[1]+=3;}
stats[1932]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,1048576UL))return 2001931;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022943744ULL),((void*)545063682560ULL),1048576UL);
stats[1933]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545037373184ULL),((void*)545022943744ULL),((void*)545037357056ULL),((void*)548072783872ULL));
stats[1934]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545138487296ULL)(((void*)545036907008ULL),((void*)545037373184ULL),value1);
stats[1935]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138483200ULL)(((void*)545038421760ULL),((void*)545037373184ULL),((void*)545036907008ULL),((void*)545037369344ULL),value1);
stats[1936]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545037373184ULL),((void*)545038421760ULL),((void*)545930379264ULL),value1,value0);
stats[1937]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545038421760ULL),((void*)545037373184ULL),((void*)545963409408ULL),((void*)545036906752ULL),((void*)545036906496ULL));
stats[1938]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545037373184ULL),((void*)545038421760ULL),value1);
stats[1939]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545063485440ULL),((void*)545037373184ULL),((void*)545037369344ULL));
stats[1940]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001939;}
stats[1941]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001940;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362521088ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001940;stats[0]++;stats[1]+=3;}
stats[1942]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063748096ULL,786432UL))return 2001941;
stats[1943]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545041238272ULL),((void*)545063748096ULL),((void*)545037369344ULL),((void*)548072775680ULL));
stats[1944]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037369344ULL),((void*)545041238272ULL),value1);
stats[1945]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545037373184ULL),((void*)545042024704ULL),((void*)545041238272ULL),((void*)545037369344ULL),((void*)545037363200ULL),value1);
stats[1946]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545041238272ULL),((void*)545037373184ULL),value1);
stats[1947]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545042024704ULL),((void*)545041238272ULL),((void*)545037360128ULL),((void*)545036906496ULL));
stats[1948]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545063485440ULL),((void*)545042024704ULL),((void*)545037369344ULL));
stats[1949]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001948;}
stats[1950]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001949;}
{struct Submit submit={5,6000,0,6,0,0,18446743525362523136ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001949;stats[0]++;stats[1]+=6;}
stats[1951]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001950;}
{struct Submit submit={5,6000,0,6,0,0,18446743525362525184ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001950;stats[0]++;stats[1]+=6;}
stats[1952]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,6291456UL))return 2001951;
stats[1953]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545069974016ULL,6291456UL))return 2001952;
stats[1954]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545076265472ULL),((void*)545063682560ULL),((void*)545069974016ULL),((void*)545037369344ULL),((void*)548111056896ULL),((void*)545036918784ULL),((void*)545037357056ULL));
stats[1955]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001954;}
stats[1956]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545037369344ULL),((void*)545037357056ULL));
stats[1957]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545037369600ULL),((void*)545037357056ULL));
stats[1958]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545037358592ULL),((void*)545037357056ULL));
stats[1959]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545037358848ULL),((void*)545037357056ULL));
stats[1960]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545037359104ULL),((void*)545037357056ULL));
stats[1961]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076265472ULL)[r];unsigned b=((const unsigned*)545076265472ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001960;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362527232ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001960;stats[0]++;stats[1]+=3;}
stats[1962]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076527872ULL)[r];unsigned b=((const unsigned*)545076527872ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001961;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362529280ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001961;stats[0]++;stats[1]+=3;}
stats[1963]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076790272ULL)[r];unsigned b=((const unsigned*)545076790272ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001962;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362531328ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001962;stats[0]++;stats[1]+=3;}
stats[1964]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077052672ULL)[r];unsigned b=((const unsigned*)545077052672ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001963;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362533376ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001963;stats[0]++;stats[1]+=3;}
stats[1965]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077315072ULL)[r];unsigned b=((const unsigned*)545077315072ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001964;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362535424ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001964;stats[0]++;stats[1]+=3;}
stats[1966]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077577472ULL)[r];unsigned b=((const unsigned*)545077577472ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001965;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362537472ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001965;stats[0]++;stats[1]+=3;}
stats[1967]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063485440ULL,393216UL))return 2001966;
stats[1968]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063878656ULL,393216UL))return 2001967;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023139840ULL),((void*)545063878656ULL),393216UL);
stats[1969]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064271872ULL,393216UL))return 2001968;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023533056ULL),((void*)545064271872ULL),393216UL);
stats[1970]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064665088ULL,393216UL))return 2001969;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023926272ULL),((void*)545064665088ULL),393216UL);
stats[1971]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545065058304ULL,393216UL))return 2001970;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545024319488ULL),((void*)545065058304ULL),393216UL);
stats[1972]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545065451520ULL,393216UL))return 2001971;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545024712704ULL),((void*)545065451520ULL),393216UL);
stats[1973]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545041238272ULL),((void*)545063485440ULL),((void*)545023139840ULL),((void*)545037357056ULL),((void*)545037369344ULL),((void*)548072808448ULL));
stats[1974]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545042024704ULL),((void*)545023533056ULL),((void*)545023926272ULL),((void*)545037369600ULL),((void*)545037358592ULL),((void*)548072800256ULL));
stats[1975]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545038159616ULL),((void*)545024319488ULL),((void*)545024712704ULL),((void*)545037358848ULL),((void*)545037359104ULL),((void*)548072792064ULL));
stats[1976]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138397184ULL)(((void*)545038946048ULL),((void*)545041238272ULL),((void*)545042024704ULL),((void*)545038159616ULL),value1);
stats[1977]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037369344ULL),((void*)545038946048ULL),value1);
stats[1978]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545038159616ULL),((void*)545037373184ULL),((void*)545038946048ULL),((void*)545037369344ULL),((void*)545037366272ULL),value1);
stats[1979]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545037373184ULL),((void*)545038159616ULL),value1);
stats[1980]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545037373184ULL),((void*)545036906496ULL));
stats[1981]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001980;}
stats[1982]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001981;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362539520ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001981;stats[0]++;stats[1]+=3;}
stats[1983]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,131072UL))return 2001982;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545063682560ULL),131072UL);
stats[1984]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545037373184ULL),((void*)545022746624ULL),((void*)545036906496ULL),((void*)548072771584ULL));
stats[1985]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545037504256ULL),((void*)545037373184ULL),value1);
stats[1986]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545037373184ULL),((void*)545037504256ULL),((void*)545036924928ULL),((void*)545036919040ULL));
stats[1987]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036924928ULL),((void*)545037373184ULL),value1);
stats[1988]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545063485440ULL),((void*)545036924928ULL),((void*)545037357056ULL));
stats[1989]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001988;}
stats[1990]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001989;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362541568ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001989;stats[0]++;stats[1]+=3;}
stats[1991]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063551488ULL,786432UL))return 2001990;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022812672ULL),((void*)545063551488ULL),786432UL);
stats[1992]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545037373184ULL),((void*)545022812672ULL),((void*)545037357056ULL),((void*)548072763392ULL));
stats[1993]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545036906496ULL),((void*)545037373184ULL),value1);
stats[1994]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545038946048ULL),((void*)545038159616ULL),((void*)545037373184ULL),((void*)545036906496ULL),((void*)545037370112ULL),((void*)545037369856ULL),value1);
stats[1995]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545041238272ULL),((void*)545038946048ULL),value1);
stats[1996]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545042024704ULL),((void*)545041238272ULL),value1);
stats[1997]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036906496ULL),value1);
stats[1998]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545036906752ULL),value0,value1);
stats[1999]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036924928ULL),((void*)545039862016ULL),value1);
stats[2000]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545037357056ULL),((void*)545042024704ULL),((void*)545037340416ULL),((void*)545036906496ULL));
stats[2001]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545037357056ULL),((void*)545037340416ULL));
stats[2002]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002001;}
stats[2003]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002002;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362543616ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002002;stats[0]++;stats[1]+=3;}
stats[2004]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,2097152UL))return 2002003;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022943744ULL),((void*)545063682560ULL),2097152UL);
stats[2005]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232273408ULL)(((void*)545037357056ULL),((void*)545022943744ULL),((void*)545037340416ULL),((void*)548072722432ULL));
stats[2006]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545138049024ULL)(((void*)545036907008ULL),((void*)545037357056ULL),value1);
stats[2007]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138044928ULL)(((void*)545043990784ULL),((void*)545037357056ULL),((void*)545036907008ULL),((void*)545037352704ULL),value1);
stats[2008]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139306496ULL)(((void*)545037357056ULL),((void*)545043990784ULL),((void*)545546043392ULL),value1,value0);
stats[2009]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139290112ULL)(((void*)545043990784ULL),((void*)545037357056ULL),((void*)545962360832ULL),((void*)545036906752ULL),((void*)545036906496ULL));
stats[2010]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139286016ULL)(((void*)545037357056ULL),((void*)545043990784ULL),value1);
stats[2011]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139281920ULL)(((void*)545038405632ULL),((void*)545043990784ULL),value1);
stats[2012]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545063485440ULL),((void*)545037357056ULL),((void*)545037352704ULL));
stats[2013]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545063747840ULL),((void*)545038405632ULL),((void*)545037352960ULL));
stats[2014]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002013;}
stats[2015]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,262400ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002014;}
stats[2016]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002015;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362545664ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002015;stats[0]++;stats[1]+=3;}
stats[2017]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545063747840ULL)[r];unsigned b=((const unsigned*)545063747840ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002016;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362547712ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002016;stats[0]++;stats[1]+=3;}
stats[2018]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064010240ULL,393216UL))return 2002017;
stats[2019]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064403456ULL,393216UL))return 2002018;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545064403456ULL),393216UL);
stats[2020]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545042024704ULL),((void*)545064010240ULL),((void*)545022746624ULL),((void*)545037352704ULL),((void*)545037352960ULL),((void*)548072714240ULL));
stats[2021]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037352704ULL),((void*)545042024704ULL),value1);
stats[2022]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545037357056ULL),((void*)545041238272ULL),((void*)545042024704ULL),((void*)545037352704ULL),((void*)545037346560ULL),value1);
stats[2023]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545041238272ULL),((void*)545037357056ULL),value1);
stats[2024]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545042024704ULL),((void*)545041238272ULL),((void*)545037343488ULL),((void*)545036906496ULL));
stats[2025]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545063485440ULL),((void*)545042024704ULL),((void*)545037352704ULL));
stats[2026]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002025;}
stats[2027]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002026;}
{struct Submit submit={5,6000,0,6,0,0,18446743525362549760ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002026;stats[0]++;stats[1]+=6;}
stats[2028]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002027;}
{struct Submit submit={5,6000,0,6,0,0,18446743525362551808ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002027;stats[0]++;stats[1]+=6;}
stats[2029]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,6291456UL))return 2002028;
stats[2030]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545069974016ULL,6291456UL))return 2002029;
stats[2031]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545076265472ULL),((void*)545063682560ULL),((void*)545069974016ULL),((void*)545037352704ULL),((void*)548110958592ULL),((void*)545036919296ULL),((void*)545037340416ULL));
stats[2032]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002031;}
stats[2033]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545037352704ULL),((void*)545037340416ULL));
stats[2034]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545037352960ULL),((void*)545037340416ULL));
stats[2035]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545037353216ULL),((void*)545037340416ULL));
stats[2036]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545037353472ULL),((void*)545037340416ULL));
stats[2037]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545037341952ULL),((void*)545037340416ULL));
stats[2038]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076265472ULL)[r];unsigned b=((const unsigned*)545076265472ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002037;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362553856ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002037;stats[0]++;stats[1]+=3;}
stats[2039]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076527872ULL)[r];unsigned b=((const unsigned*)545076527872ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002038;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362555904ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002038;stats[0]++;stats[1]+=3;}
stats[2040]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076790272ULL)[r];unsigned b=((const unsigned*)545076790272ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002039;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362557952ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002039;stats[0]++;stats[1]+=3;}
stats[2041]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077052672ULL)[r];unsigned b=((const unsigned*)545077052672ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002040;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362560000ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002040;stats[0]++;stats[1]+=3;}
stats[2042]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077315072ULL)[r];unsigned b=((const unsigned*)545077315072ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002041;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362562048ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002041;stats[0]++;stats[1]+=3;}
stats[2043]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077577472ULL)[r];unsigned b=((const unsigned*)545077577472ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002042;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362564096ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002042;stats[0]++;stats[1]+=3;}
stats[2044]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063485440ULL,393216UL))return 2002043;
stats[2045]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063878656ULL,393216UL))return 2002044;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023139840ULL),((void*)545063878656ULL),393216UL);
stats[2046]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064271872ULL,393216UL))return 2002045;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023533056ULL),((void*)545064271872ULL),393216UL);
stats[2047]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064665088ULL,393216UL))return 2002046;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023926272ULL),((void*)545064665088ULL),393216UL);
stats[2048]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545065058304ULL,393216UL))return 2002047;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545024319488ULL),((void*)545065058304ULL),393216UL);
stats[2049]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545065451520ULL,393216UL))return 2002048;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545024712704ULL),((void*)545065451520ULL),393216UL);
stats[2050]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545041238272ULL),((void*)545063485440ULL),((void*)545023139840ULL),((void*)545037340416ULL),((void*)545037352704ULL),((void*)548072755200ULL));
stats[2051]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545042024704ULL),((void*)545023533056ULL),((void*)545023926272ULL),((void*)545037352960ULL),((void*)545037353216ULL),((void*)548072747008ULL));
stats[2052]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545038143488ULL),((void*)545024319488ULL),((void*)545024712704ULL),((void*)545037353472ULL),((void*)545037341952ULL),((void*)548072738816ULL));
stats[2053]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138397184ULL)(((void*)545038929920ULL),((void*)545041238272ULL),((void*)545042024704ULL),((void*)545038143488ULL),value1);
stats[2054]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037352704ULL),((void*)545038929920ULL),value1);
stats[2055]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545038143488ULL),((void*)545037357056ULL),((void*)545038929920ULL),((void*)545037352704ULL),((void*)545037349632ULL),value1);
stats[2056]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545037357056ULL),((void*)545038143488ULL),value1);
stats[2057]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545037357056ULL),((void*)545036906496ULL));
stats[2058]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002057;}
stats[2059]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002058;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362762752ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002058;stats[0]++;stats[1]+=3;}
stats[2060]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,131072UL))return 2002059;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545063682560ULL),131072UL);
stats[2061]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545037357056ULL),((void*)545022746624ULL),((void*)545036906496ULL),((void*)548072710144ULL));
stats[2062]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545037488128ULL),((void*)545037357056ULL),value1);
stats[2063]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545037357056ULL),((void*)545037488128ULL),((void*)545036924928ULL),((void*)545036919552ULL));
stats[2064]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036924928ULL),((void*)545037357056ULL),value1);
stats[2065]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545063485440ULL),((void*)545036924928ULL),((void*)545037340416ULL));
stats[2066]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002065;}
stats[2067]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002066;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362764800ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002066;stats[0]++;stats[1]+=3;}
stats[2068]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063551488ULL,786432UL))return 2002067;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022812672ULL),((void*)545063551488ULL),786432UL);
stats[2069]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545037357056ULL),((void*)545022812672ULL),((void*)545037340416ULL),((void*)548072701952ULL));
stats[2070]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545036906496ULL),((void*)545037357056ULL),value1);
stats[2071]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545038929920ULL),((void*)545038143488ULL),((void*)545037357056ULL),((void*)545036906496ULL),((void*)545037353984ULL),((void*)545037353728ULL),value1);
stats[2072]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545041238272ULL),((void*)545038929920ULL),value1);
stats[2073]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545042024704ULL),((void*)545041238272ULL),value1);
stats[2074]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036906496ULL),value1);
stats[2075]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545036906752ULL),value0,value1);
stats[2076]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036924928ULL),((void*)545039993088ULL),value1);
stats[2077]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545037340416ULL),((void*)545042024704ULL),((void*)545037324288ULL),((void*)545036906496ULL));
stats[2078]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545037340416ULL),((void*)545037324288ULL));
stats[2079]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002078;}
stats[2080]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002079;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362766848ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002079;stats[0]++;stats[1]+=3;}
stats[2081]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,1048576UL))return 2002080;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022943744ULL),((void*)545063682560ULL),1048576UL);
stats[2082]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545037340416ULL),((void*)545022943744ULL),((void*)545037324288ULL),((void*)548072669184ULL));
stats[2083]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545138487296ULL)(((void*)545036907008ULL),((void*)545037340416ULL),value1);
stats[2084]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138483200ULL)(((void*)545038388992ULL),((void*)545037340416ULL),((void*)545036907008ULL),((void*)545037336576ULL),value1);
stats[2085]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545037340416ULL),((void*)545038388992ULL),((void*)545930379264ULL),value1,value0);
stats[2086]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545038388992ULL),((void*)545037340416ULL),((void*)545963409408ULL),((void*)545036906752ULL),((void*)545036906496ULL));
stats[2087]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545037340416ULL),((void*)545038388992ULL),value1);
stats[2088]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545063485440ULL),((void*)545037340416ULL),((void*)545037336576ULL));
stats[2089]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002088;}
stats[2090]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002089;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362768896ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002089;stats[0]++;stats[1]+=3;}
stats[2091]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063748096ULL,786432UL))return 2002090;
stats[2092]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545042024704ULL),((void*)545063748096ULL),((void*)545037336576ULL),((void*)548072660992ULL));
stats[2093]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037336576ULL),((void*)545042024704ULL),value1);
stats[2094]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545037340416ULL),((void*)545041238272ULL),((void*)545042024704ULL),((void*)545037336576ULL),((void*)545037330432ULL),value1);
stats[2095]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545041238272ULL),((void*)545037340416ULL),value1);
stats[2096]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545042024704ULL),((void*)545041238272ULL),((void*)545037327360ULL),((void*)545036906496ULL));
stats[2097]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545063485440ULL),((void*)545042024704ULL),((void*)545037336576ULL));
stats[2098]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002097;}
stats[2099]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002098;}
{struct Submit submit={5,6000,0,6,0,0,18446743525362770944ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002098;stats[0]++;stats[1]+=6;}
stats[2100]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002099;}
{struct Submit submit={5,6000,0,6,0,0,18446743525362772992ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002099;stats[0]++;stats[1]+=6;}
stats[2101]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,6291456UL))return 2002100;
stats[2102]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545069974016ULL,6291456UL))return 2002101;
stats[2103]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545076265472ULL),((void*)545063682560ULL),((void*)545069974016ULL),((void*)545037336576ULL),((void*)548110860288ULL),((void*)545036919808ULL),((void*)545037324288ULL));
stats[2104]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002103;}
stats[2105]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545037336576ULL),((void*)545037324288ULL));
stats[2106]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545037336832ULL),((void*)545037324288ULL));
stats[2107]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545037325824ULL),((void*)545037324288ULL));
stats[2108]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545037326080ULL),((void*)545037324288ULL));
stats[2109]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545037326336ULL),((void*)545037324288ULL));
stats[2110]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076265472ULL)[r];unsigned b=((const unsigned*)545076265472ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002109;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362775040ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002109;stats[0]++;stats[1]+=3;}
stats[2111]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076527872ULL)[r];unsigned b=((const unsigned*)545076527872ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002110;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362777088ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002110;stats[0]++;stats[1]+=3;}
stats[2112]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076790272ULL)[r];unsigned b=((const unsigned*)545076790272ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002111;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362779136ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002111;stats[0]++;stats[1]+=3;}
stats[2113]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077052672ULL)[r];unsigned b=((const unsigned*)545077052672ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002112;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362781184ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002112;stats[0]++;stats[1]+=3;}
stats[2114]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077315072ULL)[r];unsigned b=((const unsigned*)545077315072ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002113;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362783232ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002113;stats[0]++;stats[1]+=3;}
stats[2115]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077577472ULL)[r];unsigned b=((const unsigned*)545077577472ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002114;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362785280ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002114;stats[0]++;stats[1]+=3;}
stats[2116]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063485440ULL,393216UL))return 2002115;
stats[2117]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063878656ULL,393216UL))return 2002116;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023139840ULL),((void*)545063878656ULL),393216UL);
stats[2118]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064271872ULL,393216UL))return 2002117;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023533056ULL),((void*)545064271872ULL),393216UL);
stats[2119]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064665088ULL,393216UL))return 2002118;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023926272ULL),((void*)545064665088ULL),393216UL);
stats[2120]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545065058304ULL,393216UL))return 2002119;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545024319488ULL),((void*)545065058304ULL),393216UL);
stats[2121]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545065451520ULL,393216UL))return 2002120;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545024712704ULL),((void*)545065451520ULL),393216UL);
stats[2122]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545041238272ULL),((void*)545063485440ULL),((void*)545023139840ULL),((void*)545037324288ULL),((void*)545037336576ULL),((void*)548072693760ULL));
stats[2123]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545042024704ULL),((void*)545023533056ULL),((void*)545023926272ULL),((void*)545037336832ULL),((void*)545037325824ULL),((void*)548072685568ULL));
stats[2124]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545038126848ULL),((void*)545024319488ULL),((void*)545024712704ULL),((void*)545037326080ULL),((void*)545037326336ULL),((void*)548072677376ULL));
stats[2125]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138397184ULL)(((void*)545038913280ULL),((void*)545041238272ULL),((void*)545042024704ULL),((void*)545038126848ULL),value1);
stats[2126]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037336576ULL),((void*)545038913280ULL),value1);
stats[2127]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545038126848ULL),((void*)545037340416ULL),((void*)545038913280ULL),((void*)545037336576ULL),((void*)545037333504ULL),value1);
stats[2128]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545037340416ULL),((void*)545038126848ULL),value1);
stats[2129]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545037340416ULL),((void*)545037324288ULL));
stats[2130]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002129;}
stats[2131]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002130;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362787328ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002130;stats[0]++;stats[1]+=3;}
stats[2132]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,131072UL))return 2002131;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545063682560ULL),131072UL);
stats[2133]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545037340416ULL),((void*)545022746624ULL),((void*)545037324288ULL),((void*)548072656896ULL));
stats[2134]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545037471488ULL),((void*)545037340416ULL),value1);
stats[2135]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545037340416ULL),((void*)545037471488ULL),((void*)545036924928ULL),((void*)545036920064ULL));
stats[2136]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036924928ULL),((void*)545037340416ULL),value1);
stats[2137]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545063485440ULL),((void*)545036924928ULL),((void*)545037324288ULL));
stats[2138]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002137;}
stats[2139]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002138;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362789376ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002138;stats[0]++;stats[1]+=3;}
stats[2140]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063551488ULL,786432UL))return 2002139;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022812672ULL),((void*)545063551488ULL),786432UL);
stats[2141]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545037340416ULL),((void*)545022812672ULL),((void*)545037324288ULL),((void*)548072648704ULL));
stats[2142]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037324288ULL),((void*)545037340416ULL),value1);
stats[2143]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545038913280ULL),((void*)545038126848ULL),((void*)545037340416ULL),((void*)545037324288ULL),((void*)545037337344ULL),((void*)545037337088ULL),value1);
stats[2144]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545041238272ULL),((void*)545038913280ULL),value1);
stats[2145]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545042024704ULL),((void*)545041238272ULL),value1);
stats[2146]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036906496ULL),value1);
stats[2147]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545036906752ULL),value0,value1);
stats[2148]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036924928ULL),((void*)545042811136ULL),value1);
stats[2149]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545037324288ULL),((void*)545042024704ULL),((void*)545037308160ULL),((void*)545036906496ULL));
stats[2150]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545037324288ULL),((void*)545037308160ULL));
stats[2151]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002150;}
stats[2152]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002151;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362791424ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002151;stats[0]++;stats[1]+=3;}
stats[2153]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,1048576UL))return 2002152;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022943744ULL),((void*)545063682560ULL),1048576UL);
stats[2154]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545037324288ULL),((void*)545022943744ULL),((void*)545037308160ULL),((void*)548072615936ULL));
stats[2155]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545138487296ULL)(((void*)545036907008ULL),((void*)545037324288ULL),value1);
stats[2156]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138483200ULL)(((void*)545038372864ULL),((void*)545037324288ULL),((void*)545036907008ULL),((void*)545037320448ULL),value1);
stats[2157]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545037324288ULL),((void*)545038372864ULL),((void*)545930379264ULL),value1,value0);
stats[2158]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545038372864ULL),((void*)545037324288ULL),((void*)545963409408ULL),((void*)545036906752ULL),((void*)545036906496ULL));
stats[2159]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545037324288ULL),((void*)545038372864ULL),value1);
stats[2160]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545063485440ULL),((void*)545037324288ULL),((void*)545037320448ULL));
stats[2161]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002160;}
stats[2162]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002161;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362793472ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002161;stats[0]++;stats[1]+=3;}
stats[2163]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063748096ULL,786432UL))return 2002162;
stats[2164]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545042024704ULL),((void*)545063748096ULL),((void*)545037320448ULL),((void*)548072607744ULL));
stats[2165]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037320448ULL),((void*)545042024704ULL),value1);
stats[2166]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545037324288ULL),((void*)545041238272ULL),((void*)545042024704ULL),((void*)545037320448ULL),((void*)545037314304ULL),value1);
stats[2167]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545041238272ULL),((void*)545037324288ULL),value1);
stats[2168]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545042024704ULL),((void*)545041238272ULL),((void*)545037311232ULL),((void*)545036906496ULL));
stats[2169]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545063485440ULL),((void*)545042024704ULL),((void*)545037320448ULL));
stats[2170]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002169;}
stats[2171]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002170;}
{struct Submit submit={5,6000,0,6,0,0,18446743525362795520ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002170;stats[0]++;stats[1]+=6;}
stats[2172]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002171;}
{struct Submit submit={5,6000,0,6,0,0,18446743525362797568ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002171;stats[0]++;stats[1]+=6;}
stats[2173]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,6291456UL))return 2002172;
stats[2174]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545069974016ULL,6291456UL))return 2002173;
stats[2175]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545076265472ULL),((void*)545063682560ULL),((void*)545069974016ULL),((void*)545037320448ULL),((void*)548110761984ULL),((void*)545036920320ULL),((void*)545037308160ULL));
stats[2176]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002175;}
stats[2177]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545037320448ULL),((void*)545037308160ULL));
stats[2178]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545037320704ULL),((void*)545037308160ULL));
stats[2179]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545037309696ULL),((void*)545037308160ULL));
stats[2180]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545037309952ULL),((void*)545037308160ULL));
stats[2181]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545037310208ULL),((void*)545037308160ULL));
stats[2182]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076265472ULL)[r];unsigned b=((const unsigned*)545076265472ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002181;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362799616ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002181;stats[0]++;stats[1]+=3;}
stats[2183]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076527872ULL)[r];unsigned b=((const unsigned*)545076527872ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002182;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362801664ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002182;stats[0]++;stats[1]+=3;}
stats[2184]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076790272ULL)[r];unsigned b=((const unsigned*)545076790272ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002183;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362803712ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002183;stats[0]++;stats[1]+=3;}
stats[2185]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077052672ULL)[r];unsigned b=((const unsigned*)545077052672ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002184;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362805760ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002184;stats[0]++;stats[1]+=3;}
stats[2186]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077315072ULL)[r];unsigned b=((const unsigned*)545077315072ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002185;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362807808ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002185;stats[0]++;stats[1]+=3;}
stats[2187]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077577472ULL)[r];unsigned b=((const unsigned*)545077577472ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002186;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362809856ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002186;stats[0]++;stats[1]+=3;}
stats[2188]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063485440ULL,393216UL))return 2002187;
stats[2189]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063878656ULL,393216UL))return 2002188;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023139840ULL),((void*)545063878656ULL),393216UL);
stats[2190]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064271872ULL,393216UL))return 2002189;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023533056ULL),((void*)545064271872ULL),393216UL);
stats[2191]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064665088ULL,393216UL))return 2002190;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023926272ULL),((void*)545064665088ULL),393216UL);
stats[2192]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545065058304ULL,393216UL))return 2002191;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545024319488ULL),((void*)545065058304ULL),393216UL);
stats[2193]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545065451520ULL,393216UL))return 2002192;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545024712704ULL),((void*)545065451520ULL),393216UL);
stats[2194]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545041238272ULL),((void*)545063485440ULL),((void*)545023139840ULL),((void*)545037308160ULL),((void*)545037320448ULL),((void*)548072640512ULL));
stats[2195]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545042024704ULL),((void*)545023533056ULL),((void*)545023926272ULL),((void*)545037320704ULL),((void*)545037309696ULL),((void*)548072632320ULL));
stats[2196]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545038110720ULL),((void*)545024319488ULL),((void*)545024712704ULL),((void*)545037309952ULL),((void*)545037310208ULL),((void*)548072624128ULL));
stats[2197]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138397184ULL)(((void*)545038897152ULL),((void*)545041238272ULL),((void*)545042024704ULL),((void*)545038110720ULL),value1);
stats[2198]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037320448ULL),((void*)545038897152ULL),value1);
stats[2199]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545038110720ULL),((void*)545037324288ULL),((void*)545038897152ULL),((void*)545037320448ULL),((void*)545037317376ULL),value1);
stats[2200]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545037324288ULL),((void*)545038110720ULL),value1);
stats[2201]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545037324288ULL),((void*)545037308160ULL));
stats[2202]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002201;}
stats[2203]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002202;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362811904ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002202;stats[0]++;stats[1]+=3;}
stats[2204]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,131072UL))return 2002203;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545063682560ULL),131072UL);
stats[2205]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545037324288ULL),((void*)545022746624ULL),((void*)545037308160ULL),((void*)548072603648ULL));
stats[2206]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545037455360ULL),((void*)545037324288ULL),value1);
stats[2207]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545037324288ULL),((void*)545037455360ULL),((void*)545036924928ULL),((void*)545036920576ULL));
stats[2208]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036924928ULL),((void*)545037324288ULL),value1);
stats[2209]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545063485440ULL),((void*)545036924928ULL),((void*)545037308160ULL));
stats[2210]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002209;}
stats[2211]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002210;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362813952ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002210;stats[0]++;stats[1]+=3;}
stats[2212]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063551488ULL,786432UL))return 2002211;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022812672ULL),((void*)545063551488ULL),786432UL);
stats[2213]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545037324288ULL),((void*)545022812672ULL),((void*)545037308160ULL),((void*)548072595456ULL));
stats[2214]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037308160ULL),((void*)545037324288ULL),value1);
stats[2215]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545038897152ULL),((void*)545038110720ULL),((void*)545037324288ULL),((void*)545037308160ULL),((void*)545037321216ULL),((void*)545037320960ULL),value1);
stats[2216]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545037308160ULL),((void*)545038897152ULL),value1);
stats[2217]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545041238272ULL),((void*)545037308160ULL),value1);
stats[2218]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036906496ULL),value1);
stats[2219]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545036906752ULL),value0,value1);
stats[2220]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036924928ULL),((void*)545042942208ULL),value1);
stats[2221]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545042024704ULL),((void*)545041238272ULL),((void*)545037292032ULL),((void*)545036906496ULL));
stats[2222]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545042024704ULL),((void*)545037292032ULL));
stats[2223]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002222;}
stats[2224]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002223;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362816000ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002223;stats[0]++;stats[1]+=3;}
stats[2225]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,1048576UL))return 2002224;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022943744ULL),((void*)545063682560ULL),1048576UL);
stats[2226]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545041238272ULL),((void*)545022943744ULL),((void*)545037292032ULL),((void*)548072562688ULL));
stats[2227]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545138487296ULL)(((void*)545036907008ULL),((void*)545041238272ULL),value1);
stats[2228]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138483200ULL)(((void*)545038094592ULL),((void*)545041238272ULL),((void*)545036907008ULL),((void*)545037304320ULL),value1);
stats[2229]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545041238272ULL),((void*)545038094592ULL),((void*)545930379264ULL),value1,value0);
stats[2230]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545038094592ULL),((void*)545041238272ULL),((void*)545963409408ULL),((void*)545036906752ULL),((void*)545036906496ULL));
stats[2231]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545041238272ULL),((void*)545038094592ULL),value1);
stats[2232]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545063485440ULL),((void*)545041238272ULL),((void*)545037304320ULL));
stats[2233]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002232;}
stats[2234]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002233;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362818048ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002233;stats[0]++;stats[1]+=3;}
stats[2235]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063748096ULL,786432UL))return 2002234;
stats[2236]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545041238272ULL),((void*)545063748096ULL),((void*)545037304320ULL),((void*)548072554496ULL));
stats[2237]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037304320ULL),((void*)545041238272ULL),value1);
stats[2238]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545042024704ULL),((void*)545037308160ULL),((void*)545041238272ULL),((void*)545037304320ULL),((void*)545037298176ULL),value1);
stats[2239]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545041238272ULL),((void*)545042024704ULL),value1);
stats[2240]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545037308160ULL),((void*)545041238272ULL),((void*)545037295104ULL),((void*)545036906496ULL));
stats[2241]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545063485440ULL),((void*)545037308160ULL),((void*)545037304320ULL));
stats[2242]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002241;}
stats[2243]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002242;}
{struct Submit submit={5,6000,0,6,0,0,18446743525362820096ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002242;stats[0]++;stats[1]+=6;}
stats[2244]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002243;}
{struct Submit submit={5,6000,0,6,0,0,18446743525362822144ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002243;stats[0]++;stats[1]+=6;}
stats[2245]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,6291456UL))return 2002244;
stats[2246]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545069974016ULL,6291456UL))return 2002245;
stats[2247]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545076265472ULL),((void*)545063682560ULL),((void*)545069974016ULL),((void*)545037304320ULL),((void*)548074745856ULL),((void*)545036920832ULL),((void*)545037292032ULL));
stats[2248]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002247;}
stats[2249]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545037304320ULL),((void*)545037292032ULL));
stats[2250]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545037304576ULL),((void*)545037292032ULL));
stats[2251]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545037293568ULL),((void*)545037292032ULL));
stats[2252]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545037293824ULL),((void*)545037292032ULL));
stats[2253]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545037294080ULL),((void*)545037292032ULL));
stats[2254]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076265472ULL)[r];unsigned b=((const unsigned*)545076265472ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002253;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362824192ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002253;stats[0]++;stats[1]+=3;}
stats[2255]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076527872ULL)[r];unsigned b=((const unsigned*)545076527872ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002254;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362826240ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002254;stats[0]++;stats[1]+=3;}
stats[2256]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076790272ULL)[r];unsigned b=((const unsigned*)545076790272ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002255;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675724800ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002255;stats[0]++;stats[1]+=3;}
stats[2257]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077052672ULL)[r];unsigned b=((const unsigned*)545077052672ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002256;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675726848ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002256;stats[0]++;stats[1]+=3;}
stats[2258]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077315072ULL)[r];unsigned b=((const unsigned*)545077315072ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002257;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675728896ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002257;stats[0]++;stats[1]+=3;}
stats[2259]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077577472ULL)[r];unsigned b=((const unsigned*)545077577472ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002258;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675730944ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002258;stats[0]++;stats[1]+=3;}
stats[2260]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063485440ULL,393216UL))return 2002259;
stats[2261]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063878656ULL,393216UL))return 2002260;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023139840ULL),((void*)545063878656ULL),393216UL);
stats[2262]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064271872ULL,393216UL))return 2002261;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023533056ULL),((void*)545064271872ULL),393216UL);
stats[2263]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064665088ULL,393216UL))return 2002262;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023926272ULL),((void*)545064665088ULL),393216UL);
stats[2264]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545065058304ULL,393216UL))return 2002263;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545024319488ULL),((void*)545065058304ULL),393216UL);
stats[2265]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545065451520ULL,393216UL))return 2002264;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545024712704ULL),((void*)545065451520ULL),393216UL);
stats[2266]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545041238272ULL),((void*)545063485440ULL),((void*)545023139840ULL),((void*)545037292032ULL),((void*)545037304320ULL),((void*)548072587264ULL));
stats[2267]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545037308160ULL),((void*)545023533056ULL),((void*)545023926272ULL),((void*)545037304576ULL),((void*)545037293568ULL),((void*)548072579072ULL));
stats[2268]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545038094592ULL),((void*)545024319488ULL),((void*)545024712704ULL),((void*)545037293824ULL),((void*)545037294080ULL),((void*)548072570880ULL));
stats[2269]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138397184ULL)(((void*)545038881024ULL),((void*)545041238272ULL),((void*)545037308160ULL),((void*)545038094592ULL),value1);
stats[2270]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037304320ULL),((void*)545038881024ULL),value1);
stats[2271]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545041238272ULL),((void*)545042024704ULL),((void*)545038881024ULL),((void*)545037304320ULL),((void*)545037301248ULL),value1);
stats[2272]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545042024704ULL),((void*)545041238272ULL),value1);
stats[2273]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545042024704ULL),((void*)545037292032ULL));
stats[2274]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002273;}
stats[2275]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002274;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675732992ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002274;stats[0]++;stats[1]+=3;}
stats[2276]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,131072UL))return 2002275;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545063682560ULL),131072UL);
stats[2277]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545042024704ULL),((void*)545022746624ULL),((void*)545037292032ULL),((void*)548072550400ULL));
stats[2278]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545042155776ULL),((void*)545042024704ULL),value1);
stats[2279]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545042024704ULL),((void*)545042155776ULL),((void*)545036924928ULL),((void*)545036921088ULL));
stats[2280]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036924928ULL),((void*)545042024704ULL),value1);
stats[2281]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545063485440ULL),((void*)545036924928ULL),((void*)545037292032ULL));
stats[2282]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002281;}
stats[2283]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002282;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675735040ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002282;stats[0]++;stats[1]+=3;}
stats[2284]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063551488ULL,786432UL))return 2002283;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022812672ULL),((void*)545063551488ULL),786432UL);
stats[2285]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545042024704ULL),((void*)545022812672ULL),((void*)545037292032ULL),((void*)548072542208ULL));
stats[2286]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037292032ULL),((void*)545042024704ULL),value1);
stats[2287]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545037308160ULL),((void*)545041238272ULL),((void*)545042024704ULL),((void*)545037292032ULL),((void*)545037305088ULL),((void*)545037304832ULL),value1);
stats[2288]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545041238272ULL),((void*)545037308160ULL),value1);
stats[2289]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545042024704ULL),((void*)545041238272ULL),value1);
stats[2290]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036906496ULL),value1);
stats[2291]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545036906752ULL),value0,value1);
stats[2292]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036924928ULL),((void*)545043073280ULL),value1);
stats[2293]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545037292032ULL),((void*)545042024704ULL),((void*)545037275904ULL),((void*)545036906496ULL));
stats[2294]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545037292032ULL),((void*)545037275904ULL));
stats[2295]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002294;}
stats[2296]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002295;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675737088ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002295;stats[0]++;stats[1]+=3;}
stats[2297]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,1048576UL))return 2002296;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022943744ULL),((void*)545063682560ULL),1048576UL);
stats[2298]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545042024704ULL),((void*)545022943744ULL),((void*)545037275904ULL),((void*)548072509440ULL));
stats[2299]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545138487296ULL)(((void*)545036907008ULL),((void*)545042024704ULL),value1);
stats[2300]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138483200ULL)(((void*)545037292032ULL),((void*)545042024704ULL),((void*)545036907008ULL),((void*)545037288192ULL),value1);
stats[2301]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545042024704ULL),((void*)545037292032ULL),((void*)545930379264ULL),value1,value0);
stats[2302]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545037292032ULL),((void*)545042024704ULL),((void*)545963409408ULL),((void*)545036906752ULL),((void*)545036906496ULL));
stats[2303]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545042024704ULL),((void*)545037292032ULL),value1);
stats[2304]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545063485440ULL),((void*)545042024704ULL),((void*)545037288192ULL));
stats[2305]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002304;}
stats[2306]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002305;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675739136ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002305;stats[0]++;stats[1]+=3;}
stats[2307]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063748096ULL,786432UL))return 2002306;
stats[2308]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545042024704ULL),((void*)545063748096ULL),((void*)545037288192ULL),((void*)548072501248ULL));
stats[2309]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037288192ULL),((void*)545042024704ULL),value1);
stats[2310]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545037292032ULL),((void*)545041238272ULL),((void*)545042024704ULL),((void*)545037288192ULL),((void*)545037282048ULL),value1);
stats[2311]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545041238272ULL),((void*)545037292032ULL),value1);
stats[2312]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545042024704ULL),((void*)545041238272ULL),((void*)545037278976ULL),((void*)545036906496ULL));
stats[2313]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545063485440ULL),((void*)545042024704ULL),((void*)545037288192ULL));
stats[2314]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002313;}
stats[2315]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002314;}
{struct Submit submit={5,6000,0,6,0,0,18446743527675741184ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002314;stats[0]++;stats[1]+=6;}
stats[2316]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002315;}
{struct Submit submit={5,6000,0,6,0,0,18446743527675743232ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002315;stats[0]++;stats[1]+=6;}
stats[2317]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,6291456UL))return 2002316;
stats[2318]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545069974016ULL,6291456UL))return 2002317;
stats[2319]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545076265472ULL),((void*)545063682560ULL),((void*)545069974016ULL),((void*)545037288192ULL),((void*)548074647552ULL),((void*)545036921344ULL),((void*)545037275904ULL));
stats[2320]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002319;}
stats[2321]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545037288192ULL),((void*)545037275904ULL));
stats[2322]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545037288448ULL),((void*)545037275904ULL));
stats[2323]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545037277440ULL),((void*)545037275904ULL));
stats[2324]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545037277696ULL),((void*)545037275904ULL));
stats[2325]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545037277952ULL),((void*)545037275904ULL));
stats[2326]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076265472ULL)[r];unsigned b=((const unsigned*)545076265472ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002325;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675745280ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002325;stats[0]++;stats[1]+=3;}
stats[2327]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076527872ULL)[r];unsigned b=((const unsigned*)545076527872ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002326;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675747328ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002326;stats[0]++;stats[1]+=3;}
stats[2328]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076790272ULL)[r];unsigned b=((const unsigned*)545076790272ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002327;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675749376ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002327;stats[0]++;stats[1]+=3;}
stats[2329]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077052672ULL)[r];unsigned b=((const unsigned*)545077052672ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002328;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675751424ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002328;stats[0]++;stats[1]+=3;}
stats[2330]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077315072ULL)[r];unsigned b=((const unsigned*)545077315072ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002329;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675753472ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002329;stats[0]++;stats[1]+=3;}
stats[2331]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077577472ULL)[r];unsigned b=((const unsigned*)545077577472ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002330;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675755520ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002330;stats[0]++;stats[1]+=3;}
stats[2332]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063485440ULL,393216UL))return 2002331;
stats[2333]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063878656ULL,393216UL))return 2002332;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023139840ULL),((void*)545063878656ULL),393216UL);
stats[2334]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064271872ULL,393216UL))return 2002333;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023533056ULL),((void*)545064271872ULL),393216UL);
stats[2335]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064665088ULL,393216UL))return 2002334;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023926272ULL),((void*)545064665088ULL),393216UL);
stats[2336]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545065058304ULL,393216UL))return 2002335;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545024319488ULL),((void*)545065058304ULL),393216UL);
stats[2337]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545065451520ULL,393216UL))return 2002336;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545024712704ULL),((void*)545065451520ULL),393216UL);
stats[2338]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545041238272ULL),((void*)545063485440ULL),((void*)545023139840ULL),((void*)545037275904ULL),((void*)545037288192ULL),((void*)548072534016ULL));
stats[2339]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545042024704ULL),((void*)545023533056ULL),((void*)545023926272ULL),((void*)545037288448ULL),((void*)545037277440ULL),((void*)548072525824ULL));
stats[2340]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545038078464ULL),((void*)545024319488ULL),((void*)545024712704ULL),((void*)545037277696ULL),((void*)545037277952ULL),((void*)548072517632ULL));
stats[2341]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138397184ULL)(((void*)545038864896ULL),((void*)545041238272ULL),((void*)545042024704ULL),((void*)545038078464ULL),value1);
stats[2342]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037288192ULL),((void*)545038864896ULL),value1);
stats[2343]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545038078464ULL),((void*)545037292032ULL),((void*)545038864896ULL),((void*)545037288192ULL),((void*)545037285120ULL),value1);
stats[2344]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545037292032ULL),((void*)545038078464ULL),value1);
stats[2345]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545037292032ULL),((void*)545037275904ULL));
stats[2346]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002345;}
stats[2347]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002346;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675757568ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002346;stats[0]++;stats[1]+=3;}
stats[2348]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,131072UL))return 2002347;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545063682560ULL),131072UL);
stats[2349]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545037292032ULL),((void*)545022746624ULL),((void*)545037275904ULL),((void*)548072497152ULL));
stats[2350]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545037423104ULL),((void*)545037292032ULL),value1);
stats[2351]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545037292032ULL),((void*)545037423104ULL),((void*)545036924928ULL),((void*)545036921600ULL));
stats[2352]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036924928ULL),((void*)545037292032ULL),value1);
stats[2353]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545063485440ULL),((void*)545036924928ULL),((void*)545037275904ULL));
stats[2354]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002353;}
stats[2355]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002354;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675759616ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002354;stats[0]++;stats[1]+=3;}
stats[2356]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063551488ULL,786432UL))return 2002355;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022812672ULL),((void*)545063551488ULL),786432UL);
stats[2357]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545037292032ULL),((void*)545022812672ULL),((void*)545037275904ULL),((void*)548072488960ULL));
stats[2358]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037275904ULL),((void*)545037292032ULL),value1);
stats[2359]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545038864896ULL),((void*)545038078464ULL),((void*)545037292032ULL),((void*)545037275904ULL),((void*)545037288960ULL),((void*)545037288704ULL),value1);
stats[2360]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545037275904ULL),((void*)545038864896ULL),value1);
stats[2361]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545041238272ULL),((void*)545037275904ULL),value1);
stats[2362]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036906496ULL),value1);
stats[2363]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545036906752ULL),value0,value1);
stats[2364]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036924928ULL),((void*)545043204352ULL),value1);
stats[2365]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545042024704ULL),((void*)545041238272ULL),((void*)545037259264ULL),((void*)545036906496ULL));
stats[2366]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545042024704ULL),((void*)545037259264ULL));
stats[2367]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002366;}
stats[2368]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002367;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675761664ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002367;stats[0]++;stats[1]+=3;}
stats[2369]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,2097152UL))return 2002368;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022943744ULL),((void*)545063682560ULL),2097152UL);
stats[2370]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232273408ULL)(((void*)545038062336ULL),((void*)545022943744ULL),((void*)545037259264ULL),((void*)548072435712ULL));
stats[2371]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545138049024ULL)(((void*)545036907008ULL),((void*)545038062336ULL),value1);
stats[2372]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138044928ULL)(((void*)545041238272ULL),((void*)545038062336ULL),((void*)545036907008ULL),((void*)545037271552ULL),value1);
stats[2373]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139306496ULL)(((void*)545038062336ULL),((void*)545041238272ULL),((void*)545546043392ULL),value1,value0);
stats[2374]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139290112ULL)(((void*)545041238272ULL),((void*)545038062336ULL),((void*)545962360832ULL),((void*)545036906752ULL),((void*)545036906496ULL));
stats[2375]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139286016ULL)(((void*)545038062336ULL),((void*)545041238272ULL),value1);
stats[2376]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139281920ULL)(((void*)545039110912ULL),((void*)545041238272ULL),value1);
stats[2377]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545063485440ULL),((void*)545038062336ULL),((void*)545037271552ULL));
stats[2378]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545063747840ULL),((void*)545039110912ULL),((void*)545037271808ULL));
stats[2379]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002378;}
stats[2380]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,262400ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002379;}
stats[2381]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002380;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675763712ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002380;stats[0]++;stats[1]+=3;}
stats[2382]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545063747840ULL)[r];unsigned b=((const unsigned*)545063747840ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002381;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675765760ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002381;stats[0]++;stats[1]+=3;}
stats[2383]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064010240ULL,393216UL))return 2002382;
stats[2384]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064403456ULL,393216UL))return 2002383;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545064403456ULL),393216UL);
stats[2385]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545041238272ULL),((void*)545064010240ULL),((void*)545022746624ULL),((void*)545037271552ULL),((void*)545037271808ULL),((void*)548072427520ULL));
stats[2386]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037271552ULL),((void*)545041238272ULL),value1);
stats[2387]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545042024704ULL),((void*)545037275904ULL),((void*)545041238272ULL),((void*)545037271552ULL),((void*)545037265408ULL),value1);
stats[2388]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545041238272ULL),((void*)545042024704ULL),value1);
stats[2389]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545037275904ULL),((void*)545041238272ULL),((void*)545037262336ULL),((void*)545036906496ULL));
stats[2390]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545063485440ULL),((void*)545037275904ULL),((void*)545037271552ULL));
stats[2391]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002390;}
stats[2392]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002391;}
{struct Submit submit={5,6000,0,6,0,0,18446743527675767808ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002391;stats[0]++;stats[1]+=6;}
stats[2393]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002392;}
{struct Submit submit={5,6000,0,6,0,0,18446743527675769856ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002392;stats[0]++;stats[1]+=6;}
stats[2394]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,6291456UL))return 2002393;
stats[2395]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545069974016ULL,6291456UL))return 2002394;
stats[2396]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545076265472ULL),((void*)545063682560ULL),((void*)545069974016ULL),((void*)545037271552ULL),((void*)548074549248ULL),((void*)545036921856ULL),((void*)545037259264ULL));
stats[2397]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002396;}
stats[2398]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545037271552ULL),((void*)545037259264ULL));
stats[2399]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545037271808ULL),((void*)545037259264ULL));
stats[2400]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545037272064ULL),((void*)545037259264ULL));
stats[2401]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545037272320ULL),((void*)545037259264ULL));
stats[2402]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545037260800ULL),((void*)545037259264ULL));
stats[2403]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076265472ULL)[r];unsigned b=((const unsigned*)545076265472ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002402;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675771904ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002402;stats[0]++;stats[1]+=3;}
stats[2404]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076527872ULL)[r];unsigned b=((const unsigned*)545076527872ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002403;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675773952ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002403;stats[0]++;stats[1]+=3;}
stats[2405]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076790272ULL)[r];unsigned b=((const unsigned*)545076790272ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002404;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675776000ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002404;stats[0]++;stats[1]+=3;}
stats[2406]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077052672ULL)[r];unsigned b=((const unsigned*)545077052672ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002405;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675778048ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002405;stats[0]++;stats[1]+=3;}
stats[2407]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077315072ULL)[r];unsigned b=((const unsigned*)545077315072ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002406;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675780096ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002406;stats[0]++;stats[1]+=3;}
stats[2408]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077577472ULL)[r];unsigned b=((const unsigned*)545077577472ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002407;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675782144ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002407;stats[0]++;stats[1]+=3;}
stats[2409]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063485440ULL,393216UL))return 2002408;
stats[2410]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063878656ULL,393216UL))return 2002409;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023139840ULL),((void*)545063878656ULL),393216UL);
stats[2411]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064271872ULL,393216UL))return 2002410;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023533056ULL),((void*)545064271872ULL),393216UL);
stats[2412]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064665088ULL,393216UL))return 2002411;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023926272ULL),((void*)545064665088ULL),393216UL);
stats[2413]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545065058304ULL,393216UL))return 2002412;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545024319488ULL),((void*)545065058304ULL),393216UL);
stats[2414]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545065451520ULL,393216UL))return 2002413;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545024712704ULL),((void*)545065451520ULL),393216UL);
stats[2415]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545041238272ULL),((void*)545063485440ULL),((void*)545023139840ULL),((void*)545037259264ULL),((void*)545037271552ULL),((void*)548072480768ULL));
stats[2416]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545037275904ULL),((void*)545023533056ULL),((void*)545023926272ULL),((void*)545037271808ULL),((void*)545037272064ULL),((void*)548072472576ULL));
stats[2417]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545038062336ULL),((void*)545024319488ULL),((void*)545024712704ULL),((void*)545037272320ULL),((void*)545037260800ULL),((void*)548072452096ULL));
stats[2418]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138397184ULL)(((void*)545038848768ULL),((void*)545041238272ULL),((void*)545037275904ULL),((void*)545038062336ULL),value1);
stats[2419]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037271552ULL),((void*)545038848768ULL),value1);
stats[2420]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545041238272ULL),((void*)545042024704ULL),((void*)545038848768ULL),((void*)545037271552ULL),((void*)545037268480ULL),value1);
stats[2421]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545042024704ULL),((void*)545041238272ULL),value1);
stats[2422]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545042024704ULL),((void*)545037259264ULL));
stats[2423]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002422;}
stats[2424]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002423;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675784192ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002423;stats[0]++;stats[1]+=3;}
stats[2425]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,131072UL))return 2002424;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545063682560ULL),131072UL);
stats[2426]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545042024704ULL),((void*)545022746624ULL),((void*)545037259264ULL),((void*)548072468480ULL));
stats[2427]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545042155776ULL),((void*)545042024704ULL),value1);
stats[2428]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545042024704ULL),((void*)545042155776ULL),((void*)545036924928ULL),((void*)545036922112ULL));
stats[2429]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036924928ULL),((void*)545042024704ULL),value1);
stats[2430]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545063485440ULL),((void*)545036924928ULL),((void*)545037259264ULL));
stats[2431]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002430;}
stats[2432]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002431;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675786240ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002431;stats[0]++;stats[1]+=3;}
stats[2433]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063551488ULL,786432UL))return 2002432;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022812672ULL),((void*)545063551488ULL),786432UL);
stats[2434]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545042024704ULL),((void*)545022812672ULL),((void*)545037259264ULL),((void*)548072419328ULL));
stats[2435]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037259264ULL),((void*)545042024704ULL),value1);
stats[2436]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545037275904ULL),((void*)545041238272ULL),((void*)545042024704ULL),((void*)545037259264ULL),((void*)545037272832ULL),((void*)545037272576ULL),value1);
stats[2437]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545038062336ULL),((void*)545037275904ULL),value1);
stats[2438]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545037259264ULL),((void*)545038062336ULL),value1);
stats[2439]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036906496ULL),value1);
stats[2440]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545036906752ULL),value0,value1);
stats[2441]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036924928ULL),((void*)545043335424ULL),value1);
stats[2442]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545038848768ULL),((void*)545037259264ULL),((void*)545037243136ULL),((void*)545036906496ULL));
stats[2443]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545038848768ULL),((void*)545037243136ULL));
stats[2444]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002443;}
stats[2445]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002444;}
{struct Submit submit={5,6000,0,3,0,0,18446743527675788288ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002444;stats[0]++;stats[1]+=3;}
stats[2446]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,1048576UL))return 2002445;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022943744ULL),((void*)545063682560ULL),1048576UL);
stats[2447]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545038848768ULL),((void*)545022943744ULL),((void*)545037243136ULL),((void*)548072386560ULL));
stats[2448]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545138487296ULL)(((void*)545036907008ULL),((void*)545038848768ULL),value1);
stats[2449]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138483200ULL)(((void*)545041238272ULL),((void*)545038848768ULL),((void*)545036907008ULL),((void*)545037255424ULL),value1);
stats[2450]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545042286848ULL),((void*)545041238272ULL),((void*)545930379264ULL),value1,value0);
stats[2451]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545041238272ULL),((void*)545042286848ULL),((void*)545963409408ULL),((void*)545036906752ULL),((void*)545036906496ULL));
stats[2452]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545042286848ULL),((void*)545041238272ULL),value1);
stats[2453]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545063485440ULL),((void*)545042286848ULL),((void*)545037255424ULL));
stats[2454]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002453;}
stats[2455]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002454;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362697216ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002454;stats[0]++;stats[1]+=3;}
stats[2456]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063748096ULL,786432UL))return 2002455;
stats[2457]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545037259264ULL),((void*)545063748096ULL),((void*)545037255424ULL),((void*)548072378368ULL));
stats[2458]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037255424ULL),((void*)545037259264ULL),value1);
stats[2459]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545038848768ULL),((void*)545038062336ULL),((void*)545037259264ULL),((void*)545037255424ULL),((void*)545037249280ULL),value1);
stats[2460]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545037259264ULL),((void*)545038848768ULL),value1);
stats[2461]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545038045696ULL),((void*)545037259264ULL),((void*)545037246208ULL),((void*)545036906496ULL));
stats[2462]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545063485440ULL),((void*)545038045696ULL),((void*)545037255424ULL));
stats[2463]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002462;}
stats[2464]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002463;}
{struct Submit submit={5,6000,0,6,0,0,18446743525362699264ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002463;stats[0]++;stats[1]+=6;}
stats[2465]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002464;}
{struct Submit submit={5,6000,0,6,0,0,18446743525362701312ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002464;stats[0]++;stats[1]+=6;}
stats[2466]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,6291456UL))return 2002465;
stats[2467]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545069974016ULL,6291456UL))return 2002466;
stats[2468]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545076265472ULL),((void*)545063682560ULL),((void*)545069974016ULL),((void*)545037255424ULL),((void*)548074450944ULL),((void*)545036922368ULL),((void*)545037243136ULL));
stats[2469]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002468;}
stats[2470]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545037255424ULL),((void*)545037243136ULL));
stats[2471]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545037255680ULL),((void*)545037243136ULL));
stats[2472]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545037244672ULL),((void*)545037243136ULL));
stats[2473]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545037244928ULL),((void*)545037243136ULL));
stats[2474]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545037245184ULL),((void*)545037243136ULL));
stats[2475]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076265472ULL)[r];unsigned b=((const unsigned*)545076265472ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002474;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362703360ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002474;stats[0]++;stats[1]+=3;}
stats[2476]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076527872ULL)[r];unsigned b=((const unsigned*)545076527872ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002475;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362705408ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002475;stats[0]++;stats[1]+=3;}
stats[2477]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076790272ULL)[r];unsigned b=((const unsigned*)545076790272ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002476;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362707456ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002476;stats[0]++;stats[1]+=3;}
stats[2478]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077052672ULL)[r];unsigned b=((const unsigned*)545077052672ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002477;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362709504ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002477;stats[0]++;stats[1]+=3;}
stats[2479]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077315072ULL)[r];unsigned b=((const unsigned*)545077315072ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002478;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362711552ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002478;stats[0]++;stats[1]+=3;}
stats[2480]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077577472ULL)[r];unsigned b=((const unsigned*)545077577472ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002479;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362713600ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002479;stats[0]++;stats[1]+=3;}
stats[2481]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063485440ULL,393216UL))return 2002480;
stats[2482]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063878656ULL,393216UL))return 2002481;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023139840ULL),((void*)545063878656ULL),393216UL);
stats[2483]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064271872ULL,393216UL))return 2002482;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023533056ULL),((void*)545064271872ULL),393216UL);
stats[2484]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064665088ULL,393216UL))return 2002483;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023926272ULL),((void*)545064665088ULL),393216UL);
stats[2485]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545065058304ULL,393216UL))return 2002484;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545024319488ULL),((void*)545065058304ULL),393216UL);
stats[2486]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545065451520ULL,393216UL))return 2002485;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545024712704ULL),((void*)545065451520ULL),393216UL);
stats[2487]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545037259264ULL),((void*)545063485440ULL),((void*)545023139840ULL),((void*)545037243136ULL),((void*)545037255424ULL),((void*)548072411136ULL));
stats[2488]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545038045696ULL),((void*)545023533056ULL),((void*)545023926272ULL),((void*)545037255680ULL),((void*)545037244672ULL),((void*)548072402944ULL));
stats[2489]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545041238272ULL),((void*)545024319488ULL),((void*)545024712704ULL),((void*)545037244928ULL),((void*)545037245184ULL),((void*)548072394752ULL));
stats[2490]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138397184ULL)(((void*)545042024704ULL),((void*)545037259264ULL),((void*)545038045696ULL),((void*)545041238272ULL),value1);
stats[2491]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037255424ULL),((void*)545042024704ULL),value1);
stats[2492]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545041238272ULL),((void*)545038848768ULL),((void*)545042024704ULL),((void*)545037255424ULL),((void*)545037252352ULL),value1);
stats[2493]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545042024704ULL),((void*)545041238272ULL),value1);
stats[2494]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545042024704ULL),((void*)545037243136ULL));
stats[2495]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002494;}
stats[2496]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002495;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362715648ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002495;stats[0]++;stats[1]+=3;}
stats[2497]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,131072UL))return 2002496;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545063682560ULL),131072UL);
stats[2498]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545042024704ULL),((void*)545022746624ULL),((void*)545037243136ULL),((void*)548072374272ULL));
stats[2499]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545042155776ULL),((void*)545042024704ULL),value1);
stats[2500]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545042024704ULL),((void*)545042155776ULL),((void*)545036924928ULL),((void*)545036922624ULL));
stats[2501]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036924928ULL),((void*)545042024704ULL),value1);
stats[2502]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545063485440ULL),((void*)545036924928ULL),((void*)545037243136ULL));
stats[2503]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002502;}
stats[2504]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002503;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362717696ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002503;stats[0]++;stats[1]+=3;}
stats[2505]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063551488ULL,786432UL))return 2002504;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022812672ULL),((void*)545063551488ULL),786432UL);
stats[2506]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545042024704ULL),((void*)545022812672ULL),((void*)545037243136ULL),((void*)548072366080ULL));
stats[2507]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037243136ULL),((void*)545042024704ULL),value1);
stats[2508]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545037259264ULL),((void*)545041238272ULL),((void*)545042024704ULL),((void*)545037243136ULL),((void*)545037256192ULL),((void*)545037255936ULL),value1);
stats[2509]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545038045696ULL),((void*)545037259264ULL),value1);
stats[2510]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545037243136ULL),((void*)545038045696ULL),value1);
stats[2511]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545038029568ULL),value1);
stats[2512]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545038029824ULL),value0,value1);
stats[2513]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036924928ULL),((void*)545043466496ULL),value1);
stats[2514]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545038832128ULL),((void*)545037243136ULL),((void*)545037227008ULL),((void*)545038029568ULL));
stats[2515]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545038832128ULL),((void*)545037227008ULL));
stats[2516]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002515;}
stats[2517]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002516;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362719744ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002516;stats[0]++;stats[1]+=3;}
stats[2518]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,1048576UL))return 2002517;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022943744ULL),((void*)545063682560ULL),1048576UL);
stats[2519]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545038832128ULL),((void*)545022943744ULL),((void*)545037227008ULL),((void*)548072333312ULL));
stats[2520]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545138487296ULL)(((void*)545038030080ULL),((void*)545038832128ULL),value1);
stats[2521]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138483200ULL)(((void*)545041238272ULL),((void*)545038832128ULL),((void*)545038030080ULL),((void*)545037239296ULL),value1);
stats[2522]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545042286848ULL),((void*)545041238272ULL),((void*)545930379264ULL),value1,value0);
stats[2523]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545041238272ULL),((void*)545042286848ULL),((void*)545963409408ULL),((void*)545038029824ULL),((void*)545038029568ULL));
stats[2524]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545042286848ULL),((void*)545041238272ULL),value1);
stats[2525]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545063485440ULL),((void*)545042286848ULL),((void*)545037239296ULL));
stats[2526]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002525;}
stats[2527]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002526;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362721792ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002526;stats[0]++;stats[1]+=3;}
stats[2528]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063748096ULL,786432UL))return 2002527;
stats[2529]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545037243136ULL),((void*)545063748096ULL),((void*)545037239296ULL),((void*)548072325120ULL));
stats[2530]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037239296ULL),((void*)545037243136ULL),value1);
stats[2531]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545038832128ULL),((void*)545038045696ULL),((void*)545037243136ULL),((void*)545037239296ULL),((void*)545037233152ULL),value1);
stats[2532]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545038029824ULL),((void*)545038832128ULL),value1);
stats[2533]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545037243136ULL),((void*)545038029824ULL),((void*)545037230080ULL),((void*)545038029568ULL));
stats[2534]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545063485440ULL),((void*)545037243136ULL),((void*)545037239296ULL));
stats[2535]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002534;}
stats[2536]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002535;}
{struct Submit submit={5,6000,0,6,0,0,18446743525362723840ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002535;stats[0]++;stats[1]+=6;}
stats[2537]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002536;}
{struct Submit submit={5,6000,0,6,0,0,18446743525362725888ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002536;stats[0]++;stats[1]+=6;}
stats[2538]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,6291456UL))return 2002537;
stats[2539]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545069974016ULL,6291456UL))return 2002538;
stats[2540]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545076265472ULL),((void*)545063682560ULL),((void*)545069974016ULL),((void*)545037239296ULL),((void*)548074352640ULL),((void*)545036922880ULL),((void*)545037227008ULL));
stats[2541]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002540;}
stats[2542]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545037239296ULL),((void*)545037227008ULL));
stats[2543]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545037239552ULL),((void*)545037227008ULL));
stats[2544]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545037228544ULL),((void*)545037227008ULL));
stats[2545]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545037228800ULL),((void*)545037227008ULL));
stats[2546]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545037229056ULL),((void*)545037227008ULL));
stats[2547]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076265472ULL)[r];unsigned b=((const unsigned*)545076265472ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002546;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362727936ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002546;stats[0]++;stats[1]+=3;}
stats[2548]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076527872ULL)[r];unsigned b=((const unsigned*)545076527872ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002547;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362729984ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002547;stats[0]++;stats[1]+=3;}
stats[2549]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076790272ULL)[r];unsigned b=((const unsigned*)545076790272ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002548;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362732032ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002548;stats[0]++;stats[1]+=3;}
stats[2550]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077052672ULL)[r];unsigned b=((const unsigned*)545077052672ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002549;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362734080ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002549;stats[0]++;stats[1]+=3;}
stats[2551]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077315072ULL)[r];unsigned b=((const unsigned*)545077315072ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002550;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362736128ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002550;stats[0]++;stats[1]+=3;}
stats[2552]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077577472ULL)[r];unsigned b=((const unsigned*)545077577472ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002551;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362738176ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002551;stats[0]++;stats[1]+=3;}
stats[2553]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063485440ULL,393216UL))return 2002552;
stats[2554]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063878656ULL,393216UL))return 2002553;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023139840ULL),((void*)545063878656ULL),393216UL);
stats[2555]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064271872ULL,393216UL))return 2002554;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023533056ULL),((void*)545064271872ULL),393216UL);
stats[2556]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064665088ULL,393216UL))return 2002555;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023926272ULL),((void*)545064665088ULL),393216UL);
stats[2557]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545065058304ULL,393216UL))return 2002556;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545024319488ULL),((void*)545065058304ULL),393216UL);
stats[2558]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545065451520ULL,393216UL))return 2002557;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545024712704ULL),((void*)545065451520ULL),393216UL);
stats[2559]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545037243136ULL),((void*)545063485440ULL),((void*)545023139840ULL),((void*)545037227008ULL),((void*)545037239296ULL),((void*)548072357888ULL));
stats[2560]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545038029568ULL),((void*)545023533056ULL),((void*)545023926272ULL),((void*)545037239552ULL),((void*)545037228544ULL),((void*)548072349696ULL));
stats[2561]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545041238272ULL),((void*)545024319488ULL),((void*)545024712704ULL),((void*)545037228800ULL),((void*)545037229056ULL),((void*)548072341504ULL));
stats[2562]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138397184ULL)(((void*)545042024704ULL),((void*)545037243136ULL),((void*)545038029568ULL),((void*)545041238272ULL),value1);
stats[2563]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037239296ULL),((void*)545042024704ULL),value1);
stats[2564]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545042811136ULL),((void*)545038832128ULL),((void*)545042024704ULL),((void*)545037239296ULL),((void*)545037236224ULL),value1);
stats[2565]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545041238272ULL),((void*)545042811136ULL),value1);
stats[2566]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545041238272ULL),((void*)545037227008ULL));
stats[2567]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002566;}
stats[2568]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002567;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362740224ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002567;stats[0]++;stats[1]+=3;}
stats[2569]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,131072UL))return 2002568;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545063682560ULL),131072UL);
stats[2570]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545041238272ULL),((void*)545022746624ULL),((void*)545037227008ULL),((void*)548072321024ULL));
stats[2571]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545041369344ULL),((void*)545041238272ULL),value1);
stats[2572]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545041238272ULL),((void*)545041369344ULL),((void*)545036924928ULL),((void*)545036923136ULL));
stats[2573]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036924928ULL),((void*)545041238272ULL),value1);
stats[2574]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545063485440ULL),((void*)545036924928ULL),((void*)545037227008ULL));
stats[2575]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002574;}
stats[2576]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002575;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362742272ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002575;stats[0]++;stats[1]+=3;}
stats[2577]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063551488ULL,786432UL))return 2002576;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022812672ULL),((void*)545063551488ULL),786432UL);
stats[2578]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545041238272ULL),((void*)545022812672ULL),((void*)545037227008ULL),((void*)548072312832ULL));
stats[2579]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037227008ULL),((void*)545041238272ULL),value1);
stats[2580]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545042024704ULL),((void*)545042811136ULL),((void*)545041238272ULL),((void*)545037227008ULL),((void*)545037240064ULL),((void*)545037239808ULL),value1);
stats[2581]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545042811136ULL),((void*)545042024704ULL),value1);
stats[2582]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545041238272ULL),((void*)545042811136ULL),value1);
stats[2583]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036906496ULL),value1);
stats[2584]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545036906752ULL),value0,value1);
stats[2585]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036924928ULL),((void*)545043597568ULL),value1);
stats[2586]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545042024704ULL),((void*)545041238272ULL),((void*)545037210880ULL),((void*)545036906496ULL));
stats[2587]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545042024704ULL),((void*)545037210880ULL));
stats[2588]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002587;}
stats[2589]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002588;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362744320ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002588;stats[0]++;stats[1]+=3;}
stats[2590]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,1048576UL))return 2002589;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022943744ULL),((void*)545063682560ULL),1048576UL);
stats[2591]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545041238272ULL),((void*)545022943744ULL),((void*)545037210880ULL),((void*)548072280064ULL));
stats[2592]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545138487296ULL)(((void*)545036907008ULL),((void*)545041238272ULL),value1);
stats[2593]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138483200ULL)(((void*)545037227008ULL),((void*)545041238272ULL),((void*)545036907008ULL),((void*)545037223168ULL),value1);
stats[2594]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545041238272ULL),((void*)545037227008ULL),((void*)545930379264ULL),value1,value0);
stats[2595]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545037227008ULL),((void*)545041238272ULL),((void*)545963409408ULL),((void*)545036906752ULL),((void*)545036906496ULL));
stats[2596]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545041238272ULL),((void*)545037227008ULL),value1);
stats[2597]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545063485440ULL),((void*)545041238272ULL),((void*)545037223168ULL));
stats[2598]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002597;}
stats[2599]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002598;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362746368ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002598;stats[0]++;stats[1]+=3;}
stats[2600]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063748096ULL,786432UL))return 2002599;
stats[2601]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545041238272ULL),((void*)545063748096ULL),((void*)545037223168ULL),((void*)548072271872ULL));
stats[2602]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037223168ULL),((void*)545041238272ULL),value1);
stats[2603]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545042024704ULL),((void*)545042811136ULL),((void*)545041238272ULL),((void*)545037223168ULL),((void*)545037217024ULL),value1);
stats[2604]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545041238272ULL),((void*)545042024704ULL),value1);
stats[2605]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545042811136ULL),((void*)545041238272ULL),((void*)545037213952ULL),((void*)545036906496ULL));
stats[2606]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545063485440ULL),((void*)545042811136ULL),((void*)545037223168ULL));
stats[2607]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002606;}
stats[2608]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002607;}
{struct Submit submit={5,6000,0,6,0,0,18446743525362748416ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002607;stats[0]++;stats[1]+=6;}
stats[2609]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002608;}
{struct Submit submit={5,6000,0,6,0,0,18446743525362750464ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002608;stats[0]++;stats[1]+=6;}
stats[2610]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,6291456UL))return 2002609;
stats[2611]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545069974016ULL,6291456UL))return 2002610;
stats[2612]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545076265472ULL),((void*)545063682560ULL),((void*)545069974016ULL),((void*)545037223168ULL),((void*)548074254336ULL),((void*)545036923392ULL),((void*)545037210880ULL));
stats[2613]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002612;}
stats[2614]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545037223168ULL),((void*)545037210880ULL));
stats[2615]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545037223424ULL),((void*)545037210880ULL));
stats[2616]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545037212416ULL),((void*)545037210880ULL));
stats[2617]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545037212672ULL),((void*)545037210880ULL));
stats[2618]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545037212928ULL),((void*)545037210880ULL));
stats[2619]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076265472ULL)[r];unsigned b=((const unsigned*)545076265472ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002618;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362752512ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002618;stats[0]++;stats[1]+=3;}
stats[2620]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076527872ULL)[r];unsigned b=((const unsigned*)545076527872ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002619;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362754560ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002619;stats[0]++;stats[1]+=3;}
stats[2621]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076790272ULL)[r];unsigned b=((const unsigned*)545076790272ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002620;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362756608ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002620;stats[0]++;stats[1]+=3;}
stats[2622]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077052672ULL)[r];unsigned b=((const unsigned*)545077052672ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002621;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362758656ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002621;stats[0]++;stats[1]+=3;}
stats[2623]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077315072ULL)[r];unsigned b=((const unsigned*)545077315072ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002622;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362760704ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002622;stats[0]++;stats[1]+=3;}
stats[2624]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077577472ULL)[r];unsigned b=((const unsigned*)545077577472ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002623;}
{struct Submit submit={5,6000,0,3,0,0,18446743527034455040ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002623;stats[0]++;stats[1]+=3;}
stats[2625]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063485440ULL,393216UL))return 2002624;
stats[2626]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063878656ULL,393216UL))return 2002625;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023139840ULL),((void*)545063878656ULL),393216UL);
stats[2627]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064271872ULL,393216UL))return 2002626;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023533056ULL),((void*)545064271872ULL),393216UL);
stats[2628]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064665088ULL,393216UL))return 2002627;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023926272ULL),((void*)545064665088ULL),393216UL);
stats[2629]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545065058304ULL,393216UL))return 2002628;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545024319488ULL),((void*)545065058304ULL),393216UL);
stats[2630]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545065451520ULL,393216UL))return 2002629;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545024712704ULL),((void*)545065451520ULL),393216UL);
stats[2631]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545041238272ULL),((void*)545063485440ULL),((void*)545023139840ULL),((void*)545037210880ULL),((void*)545037223168ULL),((void*)548072304640ULL));
stats[2632]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545042811136ULL),((void*)545023533056ULL),((void*)545023926272ULL),((void*)545037223424ULL),((void*)545037212416ULL),((void*)548072296448ULL));
stats[2633]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545037227008ULL),((void*)545024319488ULL),((void*)545024712704ULL),((void*)545037212672ULL),((void*)545037212928ULL),((void*)548072288256ULL));
stats[2634]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138397184ULL)(((void*)545038013440ULL),((void*)545041238272ULL),((void*)545042811136ULL),((void*)545037227008ULL),value1);
stats[2635]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037223168ULL),((void*)545038013440ULL),value1);
stats[2636]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545041238272ULL),((void*)545042024704ULL),((void*)545038013440ULL),((void*)545037223168ULL),((void*)545037220096ULL),value1);
stats[2637]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545042024704ULL),((void*)545041238272ULL),value1);
stats[2638]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545042024704ULL),((void*)545037210880ULL));
stats[2639]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002638;}
stats[2640]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002639;}
{struct Submit submit={5,6000,0,3,0,0,18446743527034457088ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002639;stats[0]++;stats[1]+=3;}
stats[2641]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,131072UL))return 2002640;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545063682560ULL),131072UL);
stats[2642]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545042024704ULL),((void*)545022746624ULL),((void*)545037210880ULL),((void*)548072267776ULL));
stats[2643]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545042155776ULL),((void*)545042024704ULL),value1);
stats[2644]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545042024704ULL),((void*)545042155776ULL),((void*)545036924928ULL),((void*)545036923648ULL));
stats[2645]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036924928ULL),((void*)545042024704ULL),value1);
stats[2646]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545063485440ULL),((void*)545036924928ULL),((void*)545037210880ULL));
stats[2647]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002646;}
stats[2648]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002647;}
{struct Submit submit={5,6000,0,3,0,0,18446743527034459136ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002647;stats[0]++;stats[1]+=3;}
stats[2649]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063551488ULL,786432UL))return 2002648;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022812672ULL),((void*)545063551488ULL),786432UL);
stats[2650]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545042024704ULL),((void*)545022812672ULL),((void*)545037210880ULL),((void*)548072259584ULL));
stats[2651]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037210880ULL),((void*)545042024704ULL),value1);
stats[2652]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545042811136ULL),((void*)545041238272ULL),((void*)545042024704ULL),((void*)545037210880ULL),((void*)545037223936ULL),((void*)545037223680ULL),value1);
stats[2653]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545041238272ULL),((void*)545042811136ULL),value1);
stats[2654]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545042024704ULL),((void*)545041238272ULL),value1);
stats[2655]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036906496ULL),value1);
stats[2656]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545036906752ULL),value0,value1);
stats[2657]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036924928ULL),((void*)545043728640ULL),value1);
stats[2658]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545042811136ULL),((void*)545042024704ULL),((void*)545037194752ULL),((void*)545036906496ULL));
stats[2659]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545042811136ULL),((void*)545037194752ULL));
stats[2660]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002659;}
stats[2661]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002660;}
{struct Submit submit={5,6000,0,3,0,0,18446743527034461184ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002660;stats[0]++;stats[1]+=3;}
stats[2662]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,1048576UL))return 2002661;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022943744ULL),((void*)545063682560ULL),1048576UL);
stats[2663]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545042024704ULL),((void*)545022943744ULL),((void*)545037194752ULL),((void*)548072226816ULL));
stats[2664]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545138487296ULL)(((void*)545036907008ULL),((void*)545042024704ULL),value1);
stats[2665]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138483200ULL)(((void*)545037210880ULL),((void*)545042024704ULL),((void*)545036907008ULL),((void*)545037207040ULL),value1);
stats[2666]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139654656ULL)(((void*)545042024704ULL),((void*)545037210880ULL),((void*)545930379264ULL),value1,value0);
stats[2667]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139638272ULL)(((void*)545037210880ULL),((void*)545042024704ULL),((void*)545963409408ULL),((void*)545036906752ULL),((void*)545036906496ULL));
stats[2668]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139634176ULL)(((void*)545042024704ULL),((void*)545037210880ULL),value1);
stats[2669]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545063485440ULL),((void*)545042024704ULL),((void*)545037207040ULL));
stats[2670]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002669;}
stats[2671]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002670;}
{struct Submit submit={5,6000,0,3,0,0,18446743527034463232ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002670;stats[0]++;stats[1]+=3;}
stats[2672]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063748096ULL,786432UL))return 2002671;
stats[2673]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545042024704ULL),((void*)545063748096ULL),((void*)545037207040ULL),((void*)548072218624ULL));
stats[2674]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037207040ULL),((void*)545042024704ULL),value1);
stats[2675]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545042811136ULL),((void*)545041238272ULL),((void*)545042024704ULL),((void*)545037207040ULL),((void*)545037200896ULL),value1);
stats[2676]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545041238272ULL),((void*)545042811136ULL),value1);
stats[2677]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545042024704ULL),((void*)545041238272ULL),((void*)545037197824ULL),((void*)545036906496ULL));
stats[2678]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545063485440ULL),((void*)545042024704ULL),((void*)545037207040ULL));
stats[2679]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002678;}
stats[2680]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002679;}
{struct Submit submit={5,6000,0,6,0,0,18446743527034465280ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002679;stats[0]++;stats[1]+=6;}
stats[2681]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002680;}
{struct Submit submit={5,6000,0,6,0,0,18446743527034467328ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002680;stats[0]++;stats[1]+=6;}
stats[2682]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,6291456UL))return 2002681;
stats[2683]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545069974016ULL,6291456UL))return 2002682;
stats[2684]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545076265472ULL),((void*)545063682560ULL),((void*)545069974016ULL),((void*)545037207040ULL),((void*)548074156032ULL),((void*)545036923904ULL),((void*)545037194752ULL));
stats[2685]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002684;}
stats[2686]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545037207040ULL),((void*)545037194752ULL));
stats[2687]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545037207296ULL),((void*)545037194752ULL));
stats[2688]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545037196288ULL),((void*)545037194752ULL));
stats[2689]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545037196544ULL),((void*)545037194752ULL));
stats[2690]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545037196800ULL),((void*)545037194752ULL));
stats[2691]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076265472ULL)[r];unsigned b=((const unsigned*)545076265472ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002690;}
{struct Submit submit={5,6000,0,3,0,0,18446743527034469376ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002690;stats[0]++;stats[1]+=3;}
stats[2692]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076527872ULL)[r];unsigned b=((const unsigned*)545076527872ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002691;}
{struct Submit submit={5,6000,0,3,0,0,18446743527034471424ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002691;stats[0]++;stats[1]+=3;}
stats[2693]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076790272ULL)[r];unsigned b=((const unsigned*)545076790272ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002692;}
{struct Submit submit={5,6000,0,3,0,0,18446743527034473472ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002692;stats[0]++;stats[1]+=3;}
stats[2694]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077052672ULL)[r];unsigned b=((const unsigned*)545077052672ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002693;}
{struct Submit submit={5,6000,0,3,0,0,18446743527034475520ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002693;stats[0]++;stats[1]+=3;}
stats[2695]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077315072ULL)[r];unsigned b=((const unsigned*)545077315072ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002694;}
{struct Submit submit={5,6000,0,3,0,0,18446743527034477568ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002694;stats[0]++;stats[1]+=3;}
stats[2696]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077577472ULL)[r];unsigned b=((const unsigned*)545077577472ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002695;}
{struct Submit submit={5,6000,0,3,0,0,18446743527034479616ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002695;stats[0]++;stats[1]+=3;}
stats[2697]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063485440ULL,393216UL))return 2002696;
stats[2698]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063878656ULL,393216UL))return 2002697;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023139840ULL),((void*)545063878656ULL),393216UL);
stats[2699]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064271872ULL,393216UL))return 2002698;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023533056ULL),((void*)545064271872ULL),393216UL);
stats[2700]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064665088ULL,393216UL))return 2002699;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023926272ULL),((void*)545064665088ULL),393216UL);
stats[2701]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545065058304ULL,393216UL))return 2002700;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545024319488ULL),((void*)545065058304ULL),393216UL);
stats[2702]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545065451520ULL,393216UL))return 2002701;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545024712704ULL),((void*)545065451520ULL),393216UL);
stats[2703]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545041238272ULL),((void*)545063485440ULL),((void*)545023139840ULL),((void*)545037194752ULL),((void*)545037207040ULL),((void*)548072251392ULL));
stats[2704]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545042024704ULL),((void*)545023533056ULL),((void*)545023926272ULL),((void*)545037207296ULL),((void*)545037196288ULL),((void*)548072243200ULL));
stats[2705]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545037210880ULL),((void*)545024319488ULL),((void*)545024712704ULL),((void*)545037196544ULL),((void*)545037196800ULL),((void*)548072235008ULL));
stats[2706]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138397184ULL)(((void*)545037997312ULL),((void*)545041238272ULL),((void*)545042024704ULL),((void*)545037210880ULL),value1);
stats[2707]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037207040ULL),((void*)545037997312ULL),value1);
stats[2708]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545037210880ULL),((void*)545042811136ULL),((void*)545037997312ULL),((void*)545037207040ULL),((void*)545037203968ULL),value1);
stats[2709]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545037997312ULL),((void*)545037210880ULL),value1);
stats[2710]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545037997312ULL),((void*)545037194752ULL));
stats[2711]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002710;}
stats[2712]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002711;}
{struct Submit submit={5,6000,0,3,0,0,18446743527034481664ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002711;stats[0]++;stats[1]+=3;}
stats[2713]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,131072UL))return 2002712;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545063682560ULL),131072UL);
stats[2714]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545037997312ULL),((void*)545022746624ULL),((void*)545037194752ULL),((void*)548072214528ULL));
stats[2715]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545038128384ULL),((void*)545037997312ULL),value1);
stats[2716]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545037997312ULL),((void*)545038128384ULL),((void*)545036924928ULL),((void*)545036924160ULL));
stats[2717]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036924928ULL),((void*)545037997312ULL),value1);
stats[2718]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545063485440ULL),((void*)545036924928ULL),((void*)545037194752ULL));
stats[2719]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002718;}
stats[2720]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002719;}
{struct Submit submit={5,6000,0,3,0,0,18446743527034483712ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002719;stats[0]++;stats[1]+=3;}
stats[2721]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063551488ULL,786432UL))return 2002720;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022812672ULL),((void*)545063551488ULL),786432UL);
stats[2722]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545037997312ULL),((void*)545022812672ULL),((void*)545037194752ULL),((void*)548072206336ULL));
stats[2723]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037194752ULL),((void*)545037997312ULL),value1);
stats[2724]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545038783744ULL),((void*)545037210880ULL),((void*)545037997312ULL),((void*)545037194752ULL),((void*)545037207808ULL),((void*)545037207552ULL),value1);
stats[2725]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139548160ULL)(((void*)545037194752ULL),((void*)545038783744ULL),value1);
stats[2726]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545037981184ULL),((void*)545037194752ULL),value1);
stats[2727]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545183371264ULL)(((void*)545036906496ULL),value1);
stats[2728]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long,long long))545139695616ULL)(((void*)545036906752ULL),value0,value1);
stats[2729]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036924928ULL),((void*)545043859712ULL),value1);
stats[2730]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545038767616ULL),((void*)545037981184ULL),((void*)545037178112ULL),((void*)545036906496ULL));
stats[2731]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545038767616ULL),((void*)545036907008ULL));
stats[2732]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002731;}
stats[2733]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002732;}
{struct Submit submit={5,6000,0,3,0,0,18446743527034485760ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002732;stats[0]++;stats[1]+=3;}
stats[2734]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,2097152UL))return 2002733;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022943744ULL),((void*)545063682560ULL),2097152UL);
stats[2735]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232273408ULL)(((void*)545037981184ULL),((void*)545022943744ULL),((void*)545036907008ULL),((void*)548072165376ULL));
stats[2736]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545138049024ULL)(((void*)545036907008ULL),((void*)545037981184ULL),value1);
stats[2737]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138044928ULL)(((void*)545041238272ULL),((void*)545037981184ULL),((void*)545036907008ULL),((void*)545037190400ULL),value1);
stats[2738]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,long long,long long))545139306496ULL)(((void*)545037981184ULL),((void*)545041238272ULL),((void*)545546043392ULL),value1,value0);
stats[2739]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545139290112ULL)(((void*)545041238272ULL),((void*)545037981184ULL),((void*)545962360832ULL),((void*)545036906752ULL),((void*)545036906496ULL));
stats[2740]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139286016ULL)(((void*)545037981184ULL),((void*)545041238272ULL),value1);
stats[2741]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139281920ULL)(((void*)545039029760ULL),((void*)545041238272ULL),value1);
stats[2742]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545063485440ULL),((void*)545037981184ULL),((void*)545037190400ULL));
stats[2743]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545063747840ULL),((void*)545039029760ULL),((void*)545037190656ULL));
stats[2744]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002743;}
stats[2745]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,262400ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002744;}
stats[2746]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002745;}
{struct Submit submit={5,6000,0,3,0,0,18446743527034487808ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002745;stats[0]++;stats[1]+=3;}
stats[2747]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545063747840ULL)[r];unsigned b=((const unsigned*)545063747840ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002746;}
{struct Submit submit={5,6000,0,3,0,0,18446743527034489856ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002746;stats[0]++;stats[1]+=3;}
stats[2748]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064010240ULL,393216UL))return 2002747;
stats[2749]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064403456ULL,393216UL))return 2002748;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545064403456ULL),393216UL);
stats[2750]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545037981184ULL),((void*)545064010240ULL),((void*)545022746624ULL),((void*)545037190400ULL),((void*)545037190656ULL),((void*)548072157184ULL));
stats[2751]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037190400ULL),((void*)545037981184ULL),value1);
stats[2752]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545038767616ULL),((void*)545037194752ULL),((void*)545037981184ULL),((void*)545037190400ULL),((void*)545037184256ULL),value1);
stats[2753]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545037194752ULL),((void*)545038767616ULL),value1);
stats[2754]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545139687424ULL)(((void*)545037981184ULL),((void*)545037194752ULL),((void*)545037181184ULL),((void*)545036906496ULL));
stats[2755]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545063485440ULL),((void*)545037981184ULL),((void*)545037190400ULL));
stats[2756]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002755;}
stats[2757]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002756;}
{struct Submit submit={5,6000,0,6,0,0,18446743527034491904ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002756;stats[0]++;stats[1]+=6;}
stats[2758]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002757;}
{struct Submit submit={5,6000,0,6,0,0,18446743527034493952ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002757;stats[0]++;stats[1]+=6;}
stats[2759]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,6291456UL))return 2002758;
stats[2760]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545069974016ULL,6291456UL))return 2002759;
stats[2761]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545076265472ULL),((void*)545063682560ULL),((void*)545069974016ULL),((void*)545037190400ULL),((void*)548074057728ULL),((void*)545036924416ULL),((void*)545036906496ULL));
stats[2762]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002761;}
stats[2763]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545037190400ULL),((void*)545036906496ULL));
stats[2764]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545037190656ULL),((void*)545036906496ULL));
stats[2765]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545037190912ULL),((void*)545036906496ULL));
stats[2766]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545037191168ULL),((void*)545036906496ULL));
stats[2767]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545036908032ULL),((void*)545036906496ULL));
stats[2768]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076265472ULL)[r];unsigned b=((const unsigned*)545076265472ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002767;}
{struct Submit submit={5,6000,0,3,0,0,18446743527034496000ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002767;stats[0]++;stats[1]+=3;}
stats[2769]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076527872ULL)[r];unsigned b=((const unsigned*)545076527872ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002768;}
{struct Submit submit={5,6000,0,3,0,0,18446743527034498048ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002768;stats[0]++;stats[1]+=3;}
stats[2770]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545076790272ULL)[r];unsigned b=((const unsigned*)545076790272ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002769;}
{struct Submit submit={5,6000,0,3,0,0,18446743527034500096ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002769;stats[0]++;stats[1]+=3;}
stats[2771]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077052672ULL)[r];unsigned b=((const unsigned*)545077052672ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002770;}
{struct Submit submit={5,6000,0,3,0,0,18446743527034502144ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002770;stats[0]++;stats[1]+=3;}
stats[2772]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077315072ULL)[r];unsigned b=((const unsigned*)545077315072ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002771;}
{struct Submit submit={5,6000,0,3,0,0,18446743527034504192ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002771;stats[0]++;stats[1]+=3;}
stats[2773]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545077577472ULL)[r];unsigned b=((const unsigned*)545077577472ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002772;}
{struct Submit submit={5,6000,0,3,0,0,18446743527034506240ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002772;stats[0]++;stats[1]+=3;}
stats[2774]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063485440ULL,393216UL))return 2002773;
stats[2775]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063878656ULL,393216UL))return 2002774;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023139840ULL),((void*)545063878656ULL),393216UL);
stats[2776]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064271872ULL,393216UL))return 2002775;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023533056ULL),((void*)545064271872ULL),393216UL);
stats[2777]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064665088ULL,393216UL))return 2002776;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023926272ULL),((void*)545064665088ULL),393216UL);
stats[2778]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545065058304ULL,393216UL))return 2002777;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545024319488ULL),((void*)545065058304ULL),393216UL);
stats[2779]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545065451520ULL,393216UL))return 2002778;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545024712704ULL),((void*)545065451520ULL),393216UL);
stats[2780]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545037194752ULL),((void*)545063485440ULL),((void*)545023139840ULL),((void*)545036906496ULL),((void*)545037190400ULL),((void*)548072198144ULL));
stats[2781]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545037981184ULL),((void*)545023533056ULL),((void*)545023926272ULL),((void*)545037190656ULL),((void*)545037190912ULL),((void*)548072189952ULL));
stats[2782]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545041238272ULL),((void*)545024319488ULL),((void*)545024712704ULL),((void*)545037191168ULL),((void*)545036908032ULL),((void*)548072181760ULL));
stats[2783]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545138397184ULL)(((void*)545042024704ULL),((void*)545037194752ULL),((void*)545037981184ULL),((void*)545041238272ULL),value1);
stats[2784]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545037190400ULL),((void*)545042024704ULL),value1);
stats[2785]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545139617792ULL)(((void*)545041238272ULL),((void*)545038767616ULL),((void*)545042024704ULL),((void*)545037190400ULL),((void*)545037187328ULL),value1);
stats[2786]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139699712ULL)(((void*)545037194752ULL),((void*)545041238272ULL),value1);
stats[2787]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545063485440ULL),((void*)545037194752ULL),((void*)545036906496ULL));
stats[2788]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002787;}
stats[2789]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002788;}
{struct Submit submit={5,6000,0,3,0,0,18446743527034508288ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002788;stats[0]++;stats[1]+=3;}
stats[2790]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063682560ULL,131072UL))return 2002789;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022746624ULL),((void*)545063682560ULL),131072UL);
stats[2791]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545037056000ULL),((void*)545022746624ULL),((void*)545036906496ULL),((void*)548072153088ULL));
stats[2792]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545037194752ULL),((void*)545037056000ULL),value1);
stats[2793]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545037056000ULL),((void*)545037194752ULL),((void*)545036924928ULL),((void*)545036924672ULL));
stats[2794]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139691520ULL)(((void*)545036906496ULL),((void*)545037056000ULL),value1);
stats[2795]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545063485440ULL),((void*)545036906496ULL),((void*)545037037568ULL));
stats[2796]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002795;}
stats[2797]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002796;}
{struct Submit submit={5,6000,0,3,0,0,18446743527034510336ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002796;stats[0]++;stats[1]+=3;}
stats[2798]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063551488ULL,786432UL))return 2002797;
stats[2799]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545037194752ULL),((void*)545063551488ULL),((void*)545037037568ULL),((void*)548072144896ULL));
stats[2800]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545139621888ULL)(((void*)545036906496ULL),((void*)545037194752ULL),value1);
stats[2801]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545139552256ULL)(((void*)545037981184ULL),((void*)545041238272ULL),((void*)545037194752ULL),((void*)545036906496ULL),((void*)545037191680ULL),((void*)545037191424ULL),value1);
stats[2802]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,long long))545136312320ULL)(((void*)545036906496ULL),((void*)545037981184ULL),value1);
stats[2803]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,long long))545136308224ULL)(((void*)545036906752ULL),((void*)545037981184ULL),((void*)545036906496ULL),((void*)538041762176ULL),value1);
stats[2804]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545063485440ULL),((void*)545036906752ULL),((void*)545036906496ULL));
stats[2805]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545063487232ULL),((void*)545036906752ULL),((void*)545036912896ULL));
stats[2806]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545063489024ULL),((void*)545036906752ULL),((void*)545036913152ULL));
stats[2807]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545063490816ULL),((void*)545036906752ULL),((void*)545036913408ULL));
stats[2808]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545063492608ULL),((void*)545036906752ULL),((void*)545036913664ULL));
stats[2809]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545063494400ULL),((void*)545036906752ULL),((void*)545036913920ULL));
stats[2810]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545063496192ULL),((void*)545036906752ULL),((void*)545036914176ULL));
stats[2811]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545063497984ULL),((void*)545036906752ULL),((void*)545036914432ULL));
stats[2812]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545063499776ULL),((void*)545036906752ULL),((void*)545036914688ULL));
stats[2813]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545063501568ULL),((void*)545036906752ULL),((void*)545036914944ULL));
stats[2814]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545063503360ULL),((void*)545036906752ULL),((void*)545036915200ULL));
stats[2815]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002814;}
stats[2816]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,1792ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002815;}
stats[2817]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,3584ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002816;}
stats[2818]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,5376ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002817;}
stats[2819]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,7168ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002818;}
stats[2820]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,8960ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002819;}
stats[2821]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,10752ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002820;}
stats[2822]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,12544ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002821;}
stats[2823]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,14336ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002822;}
stats[2824]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,16128ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002823;}
stats[2825]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525373795328ULL,17920ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002824;}
stats[2826]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545063485440ULL)[r];unsigned b=((const unsigned*)545063485440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002825;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344653312ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002825;stats[0]++;stats[1]+=3;}
stats[2827]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545063487232ULL)[r];unsigned b=((const unsigned*)545063487232ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002826;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344655360ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002826;stats[0]++;stats[1]+=3;}
stats[2828]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545063489024ULL)[r];unsigned b=((const unsigned*)545063489024ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002827;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344657408ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002827;stats[0]++;stats[1]+=3;}
stats[2829]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545063490816ULL)[r];unsigned b=((const unsigned*)545063490816ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002828;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344659456ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002828;stats[0]++;stats[1]+=3;}
stats[2830]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545063492608ULL)[r];unsigned b=((const unsigned*)545063492608ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002829;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344661504ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002829;stats[0]++;stats[1]+=3;}
stats[2831]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545063494400ULL)[r];unsigned b=((const unsigned*)545063494400ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002830;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344663552ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002830;stats[0]++;stats[1]+=3;}
stats[2832]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545063496192ULL)[r];unsigned b=((const unsigned*)545063496192ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002831;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344665600ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002831;stats[0]++;stats[1]+=3;}
stats[2833]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545063497984ULL)[r];unsigned b=((const unsigned*)545063497984ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002832;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344667648ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002832;stats[0]++;stats[1]+=3;}
stats[2834]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545063499776ULL)[r];unsigned b=((const unsigned*)545063499776ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002833;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762246144ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002833;stats[0]++;stats[1]+=3;}
stats[2835]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545063501568ULL)[r];unsigned b=((const unsigned*)545063501568ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002834;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762248192ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002834;stats[0]++;stats[1]+=3;}
stats[2836]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545063503360ULL)[r];unsigned b=((const unsigned*)545063503360ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002835;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762250240ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002835;stats[0]++;stats[1]+=3;}
stats[2837]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063505152ULL,65536UL))return 2002836;
stats[2838]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063570688ULL,98304UL))return 2002837;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022831872ULL),((void*)545063570688ULL),98304UL);
stats[2839]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063668992ULL,98304UL))return 2002838;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545022930176ULL),((void*)545063668992ULL),98304UL);
stats[2840]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063767296ULL,98304UL))return 2002839;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023028480ULL),((void*)545063767296ULL),98304UL);
stats[2841]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063865600ULL,98304UL))return 2002840;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023126784ULL),((void*)545063865600ULL),98304UL);
stats[2842]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545063963904ULL,98304UL))return 2002841;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023225088ULL),((void*)545063963904ULL),98304UL);
stats[2843]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064062208ULL,98304UL))return 2002842;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023323392ULL),((void*)545064062208ULL),98304UL);
stats[2844]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064160512ULL,98304UL))return 2002843;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023421696ULL),((void*)545064160512ULL),98304UL);
stats[2845]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064258816ULL,98304UL))return 2002844;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023520000ULL),((void*)545064258816ULL),98304UL);
stats[2846]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064357120ULL,98304UL))return 2002845;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023618304ULL),((void*)545064357120ULL),98304UL);
stats[2847]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545064455424ULL,98304UL))return 2002846;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545023716608ULL),((void*)545064455424ULL),98304UL);
stats[2848]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))546423812096ULL)(((void*)545036915456ULL),((void*)545063505152ULL),((void*)545036906496ULL),((void*)548071706624ULL));
stats[2849]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545036980992ULL),((void*)545022831872ULL),((void*)545036912896ULL),((void*)548065476608ULL));
stats[2850]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545037079296ULL),((void*)545022930176ULL),((void*)545036913152ULL),((void*)548065574912ULL));
stats[2851]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545037177600ULL),((void*)545023028480ULL),((void*)545036913408ULL),((void*)548065673216ULL));
stats[2852]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545037275904ULL),((void*)545023126784ULL),((void*)545036913664ULL),((void*)548068933632ULL));
stats[2853]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545037374208ULL),((void*)545023225088ULL),((void*)545036913920ULL),((void*)548069031936ULL));
stats[2854]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545037472512ULL),((void*)545023323392ULL),((void*)545036914176ULL),((void*)548069130240ULL));
stats[2855]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545037570816ULL),((void*)545023421696ULL),((void*)545036914432ULL),((void*)548069228544ULL));
stats[2856]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545037669120ULL),((void*)545023520000ULL),((void*)545036914688ULL),((void*)548071772160ULL));
stats[2857]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545037767424ULL),((void*)545023618304ULL),((void*)545036914944ULL),((void*)548071870464ULL));
stats[2858]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545037865728ULL),((void*)545023716608ULL),((void*)545036915200ULL),((void*)548071968768ULL));
stats[2859]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*,void*,void*,void*,void*,void*))546423808000ULL)(((void*)545037964032ULL),((void*)545037865728ULL),((void*)545037767424ULL),((void*)545037669120ULL),((void*)545037570816ULL),((void*)545037472512ULL),((void*)545037374208ULL),((void*)545037275904ULL),((void*)545037177600ULL),((void*)545037079296ULL),((void*)545036980992ULL),((void*)545036915456ULL));
stats[2860]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545535815680ULL)(((void*)545036906496ULL),((void*)545037964032ULL));
stats[2861]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545054167040ULL)(((void*)545037955072ULL),((void*)545036906496ULL),((char*)input1+0),((void*)545040189696ULL));
stats[2862]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545054162944ULL)(((void*)545037956096ULL),((void*)545037955072ULL));
stats[2863]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545054158848ULL)(((void*)545037955072ULL),((void*)545036906496ULL),((char*)input1+0),((void*)545040189696ULL),((void*)545037956096ULL));
stats[2864]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545054150656ULL)(((void*)548061634560ULL),((void*)545037955072ULL));
stats[2865]=now()-begin;}
return 0;}