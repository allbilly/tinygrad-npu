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
}static inline U64 now(void){long ts[2];((int(*)(int,void*))548221634704ULL)(1,ts);return (U64)ts[0]*1000000000ULL+ts[1];}int replay(void *input0,unsigned long long *stats) { stats[0]=stats[1]=0;
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216421888ULL));
stats[2]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216422144ULL));
stats[3]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216422400ULL),((void*)541508294432ULL));
stats[4]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216425472ULL),((void*)541535458080ULL));
stats[5]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216428544ULL),((void*)541545909056ULL));
stats[6]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216431616ULL),((void*)541545915200ULL));
stats[7]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545216434688ULL),((void*)541514985248ULL));
stats[8]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545216435200ULL),((void*)541508293408ULL));
stats[9]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545216435712ULL),((void*)541545909024ULL));
stats[10]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216435968ULL),((void*)541545921344ULL));
stats[11]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216439040ULL),((void*)541469824768ULL));
stats[12]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216442112ULL),((void*)541496988416ULL));
stats[13]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216445184ULL),((void*)541507439392ULL));
stats[14]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216448256ULL),((void*)541507445536ULL));
stats[15]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545216451328ULL),((void*)541476515584ULL));
stats[16]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545216451840ULL),((void*)541469823744ULL));
stats[17]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545216452352ULL),((void*)541507439360ULL));
stats[18]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216452608ULL),((void*)541507451680ULL));
stats[19]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216455680ULL),((void*)541431355104ULL));
stats[20]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216458752ULL),((void*)541458518752ULL));
stats[21]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216461824ULL),((void*)541468969728ULL));
stats[22]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216464896ULL),((void*)541468975872ULL));
stats[23]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545216467968ULL),((void*)541438045920ULL));
stats[24]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545216468480ULL),((void*)541431354080ULL));
stats[25]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545216468992ULL),((void*)541468969696ULL));
stats[26]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216469248ULL),((void*)541468982016ULL));
stats[27]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216472320ULL),((void*)541392885440ULL));
stats[28]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216475392ULL),((void*)541420049088ULL));
stats[29]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216478464ULL),((void*)541430500064ULL));
stats[30]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216481536ULL),((void*)541430506208ULL));
stats[31]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545216484608ULL),((void*)541399576256ULL));
stats[32]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545216485120ULL),((void*)541392884416ULL));
stats[33]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545216485632ULL),((void*)541430500032ULL));
stats[34]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216485888ULL),((void*)541430512352ULL));
stats[35]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216488960ULL),((void*)541347312288ULL));
stats[36]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216492032ULL),((void*)541381579424ULL));
stats[37]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216495104ULL),((void*)541392030400ULL));
stats[38]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216498176ULL),((void*)541392036544ULL));
stats[39]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545216501248ULL),((void*)541360687776ULL));
stats[40]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545216502272ULL),((void*)541347310240ULL));
stats[41]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545216503296ULL),((void*)541392030368ULL));
stats[42]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216503552ULL),((void*)541392042688ULL));
stats[43]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216506624ULL),((void*)541308423808ULL));
stats[44]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216509696ULL),((void*)541335587456ULL));
stats[45]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216512768ULL),((void*)541346038432ULL));
stats[46]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216515840ULL),((void*)541346044576ULL));
stats[47]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545216518912ULL),((void*)541315114624ULL));
stats[48]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545216519424ULL),((void*)541308422784ULL));
stats[49]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545216519936ULL),((void*)541346038400ULL));
stats[50]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216520192ULL),((void*)541346050720ULL));
stats[51]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216523264ULL),((void*)541269954144ULL));
stats[52]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216526336ULL),((void*)541297117792ULL));
stats[53]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216529408ULL),((void*)541307568768ULL));
stats[54]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216532480ULL),((void*)541307574912ULL));
stats[55]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545216535552ULL),((void*)541276644960ULL));
stats[56]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545216536064ULL),((void*)541269953120ULL));
stats[57]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545216536576ULL),((void*)541307568736ULL));
stats[58]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216536832ULL),((void*)541307581056ULL));
stats[59]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216539904ULL),((void*)541231484480ULL));
stats[60]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216542976ULL),((void*)541258648128ULL));
stats[61]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216546048ULL),((void*)541269099104ULL));
stats[62]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216549120ULL),((void*)541269105248ULL));
stats[63]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545216552192ULL),((void*)541238175296ULL));
stats[64]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545216552704ULL),((void*)541231483456ULL));
stats[65]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545216553216ULL),((void*)541269099072ULL));
stats[66]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216553472ULL),((void*)541269111392ULL));
stats[67]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216556544ULL),((void*)541193014816ULL));
stats[68]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216559616ULL),((void*)541220178464ULL));
stats[69]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216562688ULL),((void*)541230629440ULL));
stats[70]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216565760ULL),((void*)541230635584ULL));
stats[71]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545216568832ULL),((void*)541199705632ULL));
stats[72]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545216569344ULL),((void*)541193013792ULL));
stats[73]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545216569856ULL),((void*)541230629408ULL));
stats[74]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216570112ULL),((void*)541230641728ULL));
stats[75]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216573184ULL),((void*)541147441664ULL));
stats[76]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216576256ULL),((void*)541181708800ULL));
stats[77]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216579328ULL),((void*)541192159776ULL));
stats[78]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216582400ULL),((void*)541192165920ULL));
stats[79]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545216585472ULL),((void*)541160817152ULL));
stats[80]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545216586496ULL),((void*)541147439616ULL));
stats[81]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545216587520ULL),((void*)541192159744ULL));
stats[82]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216587776ULL),((void*)541192172064ULL));
stats[83]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216590848ULL),((void*)541108553184ULL));
stats[84]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216593920ULL),((void*)541135716832ULL));
stats[85]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216596992ULL),((void*)541146167808ULL));
stats[86]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216600064ULL),((void*)541146173952ULL));
stats[87]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545216603136ULL),((void*)541115244000ULL));
stats[88]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545216603648ULL),((void*)541108552160ULL));
stats[89]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545216604160ULL),((void*)541146167776ULL));
stats[90]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216604416ULL),((void*)541146180096ULL));
stats[91]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216607488ULL),((void*)541070083520ULL));
stats[92]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216610560ULL),((void*)541097247168ULL));
stats[93]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216613632ULL),((void*)541107698144ULL));
stats[94]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216616704ULL),((void*)541107704288ULL));
stats[95]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545216619776ULL),((void*)541076774336ULL));
stats[96]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545216620288ULL),((void*)541070082496ULL));
stats[97]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545216620800ULL),((void*)541107698112ULL));
stats[98]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216621056ULL),((void*)541107710432ULL));
stats[99]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216624128ULL),((void*)541031613856ULL));
stats[100]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216627200ULL),((void*)541058777504ULL));
stats[101]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216630272ULL),((void*)541069228480ULL));
stats[102]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216633344ULL),((void*)541069234624ULL));
stats[103]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545216636416ULL),((void*)541038304672ULL));
stats[104]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545216636928ULL),((void*)541031612832ULL));
stats[105]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545216637440ULL),((void*)541069228448ULL));
stats[106]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216637696ULL),((void*)541069240768ULL));
stats[107]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216640768ULL),((void*)540993144192ULL));
stats[108]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216643840ULL),((void*)541020307840ULL));
stats[109]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216646912ULL),((void*)541030758816ULL));
stats[110]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216649984ULL),((void*)541030764960ULL));
stats[111]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545216653056ULL),((void*)540999835008ULL));
stats[112]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545216653568ULL),((void*)540993143168ULL));
stats[113]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545216654080ULL),((void*)541030758784ULL));
stats[114]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216654336ULL),((void*)541030771104ULL));
stats[115]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216657408ULL),((void*)541547182912ULL));
stats[116]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216660480ULL),((void*)541581450048ULL));
stats[117]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216663552ULL),((void*)541591901024ULL));
stats[118]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216666624ULL),((void*)541591907168ULL));
stats[119]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545216669696ULL),((void*)541560558400ULL));
stats[120]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545216670720ULL),((void*)541547180864ULL));
stats[121]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545216671744ULL),((void*)541591900992ULL));
stats[122]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216672000ULL),((void*)541591913312ULL));
stats[123]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216675072ULL),((void*)542918204864ULL));
stats[124]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216678144ULL),((void*)542972526016ULL));
stats[125]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216681216ULL),((void*)542993004000ULL));
stats[126]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216684288ULL),((void*)542993010144ULL));
stats[127]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545216687360ULL),((void*)542931580352ULL));
stats[128]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545216688384ULL),((void*)542993003968ULL));
stats[129]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216688640ULL),((void*)542993016288ULL));
stats[130]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216691712ULL),((void*)542849235360ULL));
stats[131]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216694784ULL),((void*)542896453024ULL));
stats[132]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216697856ULL),((void*)542916931008ULL));
stats[133]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216700928ULL),((void*)542916937152ULL));
stats[134]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545216704000ULL),((void*)542855926176ULL));
stats[135]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545216704512ULL),((void*)542916930976ULL));
stats[136]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216704768ULL),((void*)542916943296ULL));
stats[137]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216707840ULL),((void*)542780684672ULL));
stats[138]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216710912ULL),((void*)542827902336ULL));
stats[139]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216713984ULL),((void*)542848380320ULL));
stats[140]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216717056ULL),((void*)542848386464ULL));
stats[141]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545216720128ULL),((void*)542787375488ULL));
stats[142]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545216720640ULL),((void*)542848380288ULL));
stats[143]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216720896ULL),((void*)542848392608ULL));
stats[144]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216723968ULL),((void*)542712133984ULL));
stats[145]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216727040ULL),((void*)542759351648ULL));
stats[146]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216730112ULL),((void*)542779829632ULL));
stats[147]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216733184ULL),((void*)542779835776ULL));
stats[148]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545216736256ULL),((void*)542718824800ULL));
stats[149]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545216736768ULL),((void*)542779829600ULL));
stats[150]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216737024ULL),((void*)542779841920ULL));
stats[151]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216740096ULL),((void*)542643583296ULL));
stats[152]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216743168ULL),((void*)542690800960ULL));
stats[153]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216746240ULL),((void*)542711278944ULL));
stats[154]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216749312ULL),((void*)542711285088ULL));
stats[155]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545216752384ULL),((void*)542650274112ULL));
stats[156]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545216752896ULL),((void*)542711278912ULL));
stats[157]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216753152ULL),((void*)542711291232ULL));
stats[158]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216756224ULL),((void*)542567929120ULL));
stats[159]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216759296ULL),((void*)542622250272ULL));
stats[160]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216762368ULL),((void*)542642728256ULL));
stats[161]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216765440ULL),((void*)542642734400ULL));
stats[162]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545216768512ULL),((void*)542581304608ULL));
stats[163]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545216769536ULL),((void*)542642728224ULL));
stats[164]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216769792ULL),((void*)542642740544ULL));
stats[165]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216772864ULL),((void*)542498959616ULL));
stats[166]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216775936ULL),((void*)542546177280ULL));
stats[167]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216779008ULL),((void*)542566655264ULL));
stats[168]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216782080ULL),((void*)542566661408ULL));
stats[169]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545216785152ULL),((void*)542505650432ULL));
stats[170]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545216785664ULL),((void*)542566655232ULL));
stats[171]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216785920ULL),((void*)542566667552ULL));
stats[172]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216788992ULL),((void*)542430408928ULL));
stats[173]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216792064ULL),((void*)542477626592ULL));
stats[174]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216795136ULL),((void*)542498104576ULL));
stats[175]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216798208ULL),((void*)542498110720ULL));
stats[176]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545216801280ULL),((void*)542437099744ULL));
stats[177]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545216801792ULL),((void*)542498104544ULL));
stats[178]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216802048ULL),((void*)542498116864ULL));
stats[179]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216805120ULL),((void*)542361858240ULL));
stats[180]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216808192ULL),((void*)542409075904ULL));
stats[181]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216811264ULL),((void*)542429553888ULL));
stats[182]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216814336ULL),((void*)542429560032ULL));
stats[183]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545216817408ULL),((void*)542368549056ULL));
stats[184]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545216817920ULL),((void*)542429553856ULL));
stats[185]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216818176ULL),((void*)542429566176ULL));
stats[186]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216821248ULL),((void*)542293307552ULL));
stats[187]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216824320ULL),((void*)542340525216ULL));
stats[188]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216827392ULL),((void*)542361003200ULL));
stats[189]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216830464ULL),((void*)542361009344ULL));
stats[190]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545216833536ULL),((void*)542299998368ULL));
stats[191]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545216834048ULL),((void*)542361003168ULL));
stats[192]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216834304ULL),((void*)542361015488ULL));
stats[193]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216837376ULL),((void*)542217653376ULL));
stats[194]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216840448ULL),((void*)542271974528ULL));
stats[195]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216843520ULL),((void*)542292452512ULL));
stats[196]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216846592ULL),((void*)542292458656ULL));
stats[197]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545216849664ULL),((void*)542231028864ULL));
stats[198]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545216850688ULL),((void*)542292452480ULL));
stats[199]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216850944ULL),((void*)542292464800ULL));
stats[200]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216854016ULL),((void*)542148683872ULL));
stats[201]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216857088ULL),((void*)542195901536ULL));
stats[202]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216860160ULL),((void*)542216379520ULL));
stats[203]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216863232ULL),((void*)542216385664ULL));
stats[204]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545216866304ULL),((void*)542155374688ULL));
stats[205]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545216866816ULL),((void*)542216379488ULL));
stats[206]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216867072ULL),((void*)542216391808ULL));
stats[207]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216870144ULL),((void*)542080133184ULL));
stats[208]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216873216ULL),((void*)542127350848ULL));
stats[209]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216876288ULL),((void*)542147828832ULL));
stats[210]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216879360ULL),((void*)542147834976ULL));
stats[211]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545216882432ULL),((void*)542086824000ULL));
stats[212]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545216882944ULL),((void*)542147828800ULL));
stats[213]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216883200ULL),((void*)542147841120ULL));
stats[214]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216886272ULL),((void*)542011582496ULL));
stats[215]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216889344ULL),((void*)542058800160ULL));
stats[216]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216892416ULL),((void*)542079278144ULL));
stats[217]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216895488ULL),((void*)542079284288ULL));
stats[218]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545216898560ULL),((void*)542018273312ULL));
stats[219]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545216899072ULL),((void*)542079278112ULL));
stats[220]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216899328ULL),((void*)542079290432ULL));
stats[221]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216902400ULL),((void*)541943031808ULL));
stats[222]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216905472ULL),((void*)541990249472ULL));
stats[223]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216908544ULL),((void*)542010727456ULL));
stats[224]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216911616ULL),((void*)542010733600ULL));
stats[225]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545216914688ULL),((void*)541949722624ULL));
stats[226]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545216915200ULL),((void*)542010727424ULL));
stats[227]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216915456ULL),((void*)542010739744ULL));
stats[228]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216918528ULL),((void*)541867377632ULL));
stats[229]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216921600ULL),((void*)541921698784ULL));
stats[230]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216924672ULL),((void*)541942176768ULL));
stats[231]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216927744ULL),((void*)541942182912ULL));
stats[232]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545216930816ULL),((void*)541880753120ULL));
stats[233]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545216931840ULL),((void*)541942176736ULL));
stats[234]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216932096ULL),((void*)541942189056ULL));
stats[235]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216935168ULL),((void*)541798408128ULL));
stats[236]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216938240ULL),((void*)541845625792ULL));
stats[237]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216941312ULL),((void*)541866103776ULL));
stats[238]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216944384ULL),((void*)541866109920ULL));
stats[239]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545216947456ULL),((void*)541805098944ULL));
stats[240]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545216947968ULL),((void*)541866103744ULL));
stats[241]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216948224ULL),((void*)541866116064ULL));
stats[242]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216951296ULL),((void*)541729857440ULL));
stats[243]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216954368ULL),((void*)541777075104ULL));
stats[244]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216957440ULL),((void*)541797553088ULL));
stats[245]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216960512ULL),((void*)541797559232ULL));
stats[246]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545216963584ULL),((void*)541736548256ULL));
stats[247]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545216964096ULL),((void*)541797553056ULL));
stats[248]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216964352ULL),((void*)541797565376ULL));
stats[249]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216967424ULL),((void*)541661306752ULL));
stats[250]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216970496ULL),((void*)541708524416ULL));
stats[251]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216973568ULL),((void*)541729002400ULL));
stats[252]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216976640ULL),((void*)541729008544ULL));
stats[253]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545216979712ULL),((void*)541667997568ULL));
stats[254]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545216980224ULL),((void*)541729002368ULL));
stats[255]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216980480ULL),((void*)541729014688ULL));
stats[256]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216983552ULL),((void*)541592756064ULL));
stats[257]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216986624ULL),((void*)541639973728ULL));
stats[258]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216989696ULL),((void*)541660451712ULL));
stats[259]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216992768ULL),((void*)541660457856ULL));
stats[260]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545216995840ULL),((void*)541599446880ULL));
stats[261]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545216996352ULL),((void*)541660451680ULL));
stats[262]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545216996608ULL),((void*)541660464000ULL));
stats[263]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545274376192ULL)(((void*)545216999680ULL),((void*)530611818880ULL),((char*)input0+0),((void*)545216421888ULL));
stats[264]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545272078336ULL)(((void*)545217392896ULL),((void*)523148709248ULL),((char*)input0+0),((void*)545216422144ULL));
stats[265]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545272074240ULL)(((void*)545219686656ULL),((void*)545216999680ULL));
stats[266]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545272074240ULL)(((void*)545220473088ULL),((void*)545216999680ULL));
stats[267]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545219686656ULL),((void*)545216421888ULL));
stats[268]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000267;}
stats[269]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000268;}
{struct Submit submit={5,6000,0,3,0,0,18446743525656643584ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000268;stats[0]++;stats[1]+=3;}
stats[270]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,4587520UL))return 2000269;
stats[271]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545234161664ULL)(((void*)545221259520ULL),((void*)545257705984ULL),((void*)545216421888ULL),((void*)548065439744ULL));
stats[272]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545234157568ULL)(((void*)545216999680ULL),((void*)545221259520ULL));
stats[273]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545234153472ULL)(((void*)545225847040ULL),((void*)545221259520ULL),((void*)545216999680ULL),((void*)538069293440ULL),((void*)545217392896ULL));
stats[274]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545234149376ULL)(((void*)545216999680ULL),((void*)545225847040ULL));
stats[275]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545234145280ULL)(((void*)545217130752ULL),((void*)545225847040ULL));
stats[276]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545234141184ULL)(((void*)545217261824ULL),((void*)545225847040ULL));
stats[277]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545234137088ULL)(((void*)545217392896ULL),((void*)545225847040ULL));
stats[278]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545234132992ULL)(((void*)545217523968ULL),((void*)545225847040ULL));
stats[279]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545234128896ULL)(((void*)545217655040ULL),((void*)545225847040ULL));
stats[280]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545234124800ULL)(((void*)545217786112ULL),((void*)545225847040ULL));
stats[281]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545234120704ULL)(((void*)545217917184ULL),((void*)545225847040ULL));
stats[282]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545234116608ULL)(((void*)545218048256ULL),((void*)545225847040ULL));
stats[283]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545234112512ULL)(((void*)545218179328ULL),((void*)545225847040ULL));
stats[284]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545234108416ULL)(((void*)545218310400ULL),((void*)545225847040ULL));
stats[285]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545234104320ULL)(((void*)545218441472ULL),((void*)545225847040ULL));
stats[286]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545234100224ULL)(((void*)545218572544ULL),((void*)545225847040ULL));
stats[287]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545234096128ULL)(((void*)545218703616ULL),((void*)545225847040ULL));
stats[288]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545234092032ULL)(((void*)545218834688ULL),((void*)545225847040ULL));
stats[289]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545234087936ULL)(((void*)545218965760ULL),((void*)545225847040ULL));
stats[290]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545234083840ULL)(((void*)545219096832ULL),((void*)545225847040ULL));
stats[291]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545234079744ULL)(((void*)545219227904ULL),((void*)545225847040ULL));
stats[292]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545234075648ULL)(((void*)545219358976ULL),((void*)545225847040ULL));
stats[293]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545234071552ULL)(((void*)545219490048ULL),((void*)545225847040ULL));
stats[294]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545234067456ULL)(((void*)545219621120ULL),((void*)545225847040ULL));
stats[295]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545234063360ULL)(((void*)545219752192ULL),((void*)545225847040ULL));
stats[296]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545234059264ULL)(((void*)545219883264ULL),((void*)545225847040ULL));
stats[297]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545234055168ULL)(((void*)545220014336ULL),((void*)545225847040ULL));
stats[298]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545234051072ULL)(((void*)545220145408ULL),((void*)545225847040ULL));
stats[299]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545234046976ULL)(((void*)545220276480ULL),((void*)545225847040ULL));
stats[300]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545234042880ULL)(((void*)545221259520ULL),((void*)545225847040ULL));
stats[301]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545234038784ULL)(((void*)545221390592ULL),((void*)545225847040ULL));
stats[302]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545234034688ULL)(((void*)545221521664ULL),((void*)545225847040ULL));
stats[303]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545234030592ULL)(((void*)545221652736ULL),((void*)545225847040ULL));
stats[304]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545234026496ULL)(((void*)545221783808ULL),((void*)545225847040ULL));
stats[305]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545234022400ULL)(((void*)545221914880ULL),((void*)545225847040ULL));
stats[306]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545234018304ULL)(((void*)545222045952ULL),((void*)545225847040ULL));
stats[307]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545234014208ULL)(((void*)545222177024ULL),((void*)545225847040ULL));
stats[308]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545234010112ULL)(((void*)545222308096ULL),((void*)545225847040ULL));
stats[309]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545222439168ULL),((void*)545220473088ULL),((void*)545216640768ULL));
stats[310]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216421888ULL));
stats[311]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216422144ULL));
stats[312]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545222439168ULL),((void*)545216640768ULL));
stats[313]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000312;}
stats[314]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000313;}
{struct Submit submit={5,6000,0,3,0,0,18446743524328894464ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000313;stats[0]++;stats[1]+=3;}
stats[315]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,1310720UL))return 2000314;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238950400ULL),((void*)545257705984ULL),1310720UL);
stats[316]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233993728ULL)(((void*)545222439168ULL),((void*)545238950400ULL),((void*)545216640768ULL),((void*)548223934464ULL));
stats[317]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216319488ULL)(((void*)545220407552ULL),((void*)545222439168ULL));
stats[318]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233985536ULL)(((void*)545216640768ULL),((void*)545222439168ULL));
stats[319]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233981440ULL)(((void*)545216641280ULL),((void*)545222439168ULL));
stats[320]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545233977344ULL)(((void*)545223749888ULL),((void*)545222439168ULL),((void*)545220407552ULL),((void*)545216653056ULL),((void*)545930379264ULL));
stats[321]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233973248ULL)(((void*)547496861696ULL),((void*)545222439168ULL),((void*)545216640768ULL),((void*)545216653568ULL),((void*)545930379264ULL),((void*)545216641280ULL));
stats[322]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233960960ULL)(((void*)545222439168ULL),((void*)545223749888ULL),((void*)547496861696ULL));
stats[323]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233956864ULL)(((void*)545223487744ULL),((void*)545222439168ULL));
stats[324]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545257508864ULL),((void*)545223487744ULL),((void*)545216653056ULL));
stats[325]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000324;}
stats[326]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000325;}
{struct Submit submit={5,6000,0,3,0,0,18446743524328896512ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000325;stats[0]++;stats[1]+=3;}
stats[327]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257771520ULL,786432UL))return 2000326;
stats[328]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545222439168ULL),((void*)545257771520ULL),((void*)545216653056ULL),((void*)548208164864ULL));
stats[329]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216653056ULL),((void*)545222439168ULL));
stats[330]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545216311296ULL)(((void*)545223225600ULL),((void*)545220473088ULL),((void*)545222439168ULL),((void*)545216653056ULL),((void*)545216646912ULL));
stats[331]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545222439168ULL),((void*)545223225600ULL));
stats[332]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545220407552ULL),((void*)545222439168ULL),((void*)545216643840ULL));
stats[333]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216653056ULL));
stats[334]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000333;}
stats[335]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000334;}
{struct Submit submit={5,6000,0,6,0,0,18446743526663094272ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000334;stats[0]++;stats[1]+=6;}
stats[336]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,6291456UL))return 2000335;
stats[337]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545263997440ULL),((void*)545257705984ULL),((void*)545216653056ULL),((void*)548223664128ULL),((void*)545216421888ULL),((void*)545216640768ULL));
stats[338]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000337;}
stats[339]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545216421888ULL),((void*)545216640768ULL));
stats[340]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545216653056ULL),((void*)545216640768ULL));
stats[341]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545263997440ULL)[r];unsigned b=((const unsigned*)545263997440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000340;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663096320ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000340;stats[0]++;stats[1]+=3;}
stats[342]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545264259840ULL)[r];unsigned b=((const unsigned*)545264259840ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000341;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663098368ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000341;stats[0]++;stats[1]+=3;}
stats[343]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545264522240ULL)[r];unsigned b=((const unsigned*)545264522240ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000342;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663100416ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000342;stats[0]++;stats[1]+=3;}
stats[344]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257508864ULL,393216UL))return 2000343;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545257508864ULL),393216UL);
stats[345]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257902080ULL,393216UL))return 2000344;
stats[346]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258295296ULL,786432UL))return 2000345;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239539712ULL),((void*)545258295296ULL),786432UL);
stats[347]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545222439168ULL),((void*)545238753280ULL),((void*)545257902080ULL),((void*)545216640768ULL),((void*)545216421888ULL),((void*)548208558080ULL));
stats[348]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220407552ULL),((void*)545239539712ULL),((void*)545216653056ULL),((void*)548208336896ULL));
stats[349]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545216307200ULL)(((void*)545216653056ULL),((void*)545222439168ULL),((void*)545220407552ULL));
stats[350]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216303104ULL)(((void*)545224012032ULL),((void*)545223225600ULL),((void*)545222439168ULL),((void*)545220407552ULL),((void*)545216653056ULL),((void*)545216649984ULL));
stats[351]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545220407552ULL),((void*)545224012032ULL));
stats[352]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216640768ULL));
stats[353]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000352;}
stats[354]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000353;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663102464ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000353;stats[0]++;stats[1]+=3;}
stats[355]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,131072UL))return 2000354;
stats[356]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545220407552ULL),((void*)545257705984ULL),((void*)545216640768ULL),((void*)548208156672ULL));
stats[357]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545220538624ULL),((void*)545220407552ULL),((void*)545216999680ULL),((void*)545216422144ULL));
stats[358]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545257508864ULL),((void*)545220538624ULL),((void*)545216421888ULL));
stats[359]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000358;}
stats[360]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000359;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663104512ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000359;stats[0]++;stats[1]+=3;}
stats[361]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257574912ULL,786432UL))return 2000360;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238819328ULL),((void*)545257574912ULL),786432UL);
stats[362]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220407552ULL),((void*)545238819328ULL),((void*)545216421888ULL),((void*)548113764352ULL));
stats[363]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216421888ULL),((void*)545220407552ULL));
stats[364]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216299008ULL)(((void*)545222439168ULL),((void*)545224012032ULL),((void*)545220407552ULL),((void*)545216421888ULL),((void*)545216654336ULL),((void*)545216654080ULL));
stats[365]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545220407552ULL),((void*)545222439168ULL),((void*)545216624128ULL));
stats[366]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216421888ULL));
stats[367]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216422144ULL));
stats[368]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216624128ULL));
stats[369]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000368;}
stats[370]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000369;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663106560ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000369;stats[0]++;stats[1]+=3;}
stats[371]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,1310720UL))return 2000370;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238950400ULL),((void*)545257705984ULL),1310720UL);
stats[372]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233993728ULL)(((void*)545223225600ULL),((void*)545238950400ULL),((void*)545216624128ULL),((void*)548223791104ULL));
stats[373]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216319488ULL)(((void*)545216640768ULL),((void*)545223225600ULL));
stats[374]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233985536ULL)(((void*)545216624128ULL),((void*)545223225600ULL));
stats[375]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233981440ULL)(((void*)545216624640ULL),((void*)545223225600ULL));
stats[376]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545233977344ULL)(((void*)545224536320ULL),((void*)545223225600ULL),((void*)545216640768ULL),((void*)545216636416ULL),((void*)545930379264ULL));
stats[377]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233973248ULL)(((void*)547400916992ULL),((void*)545223225600ULL),((void*)545216624128ULL),((void*)545216636928ULL),((void*)545930379264ULL),((void*)545216624640ULL));
stats[378]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233960960ULL)(((void*)545223225600ULL),((void*)545224536320ULL),((void*)547400916992ULL));
stats[379]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233956864ULL)(((void*)545224274176ULL),((void*)545223225600ULL));
stats[380]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545257508864ULL),((void*)545224274176ULL),((void*)545216636416ULL));
stats[381]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000380;}
stats[382]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000381;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663108608ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000381;stats[0]++;stats[1]+=3;}
stats[383]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257771520ULL,786432UL))return 2000382;
stats[384]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220407552ULL),((void*)545257771520ULL),((void*)545216636416ULL),((void*)548112867328ULL));
stats[385]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216636416ULL),((void*)545220407552ULL));
stats[386]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545216311296ULL)(((void*)545223225600ULL),((void*)545222439168ULL),((void*)545220407552ULL),((void*)545216636416ULL),((void*)545216630272ULL));
stats[387]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545222439168ULL),((void*)545223225600ULL));
stats[388]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545220407552ULL),((void*)545222439168ULL),((void*)545216627200ULL));
stats[389]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216636416ULL));
stats[390]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000389;}
stats[391]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000390;}
{struct Submit submit={5,6000,0,6,0,0,18446743526663110656ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000390;stats[0]++;stats[1]+=6;}
stats[392]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,6291456UL))return 2000391;
stats[393]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545263997440ULL),((void*)545257705984ULL),((void*)545216636416ULL),((void*)548223533056ULL),((void*)545216421888ULL),((void*)545216624128ULL));
stats[394]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000393;}
stats[395]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545216421888ULL),((void*)545216624128ULL));
stats[396]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545216636416ULL),((void*)545216624128ULL));
stats[397]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545263997440ULL)[r];unsigned b=((const unsigned*)545263997440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000396;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663112704ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000396;stats[0]++;stats[1]+=3;}
stats[398]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545264259840ULL)[r];unsigned b=((const unsigned*)545264259840ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000397;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663114752ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000397;stats[0]++;stats[1]+=3;}
stats[399]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545264522240ULL)[r];unsigned b=((const unsigned*)545264522240ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000398;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663116800ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000398;stats[0]++;stats[1]+=3;}
stats[400]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257508864ULL,393216UL))return 2000399;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545257508864ULL),393216UL);
stats[401]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257902080ULL,393216UL))return 2000400;
stats[402]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258295296ULL,786432UL))return 2000401;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239539712ULL),((void*)545258295296ULL),786432UL);
stats[403]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545222439168ULL),((void*)545238753280ULL),((void*)545257902080ULL),((void*)545216624128ULL),((void*)545216421888ULL),((void*)548112883712ULL));
stats[404]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220407552ULL),((void*)545239539712ULL),((void*)545216636416ULL),((void*)548112875520ULL));
stats[405]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545216307200ULL)(((void*)545216636416ULL),((void*)545222439168ULL),((void*)545220407552ULL));
stats[406]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216303104ULL)(((void*)545224012032ULL),((void*)545223225600ULL),((void*)545222439168ULL),((void*)545220407552ULL),((void*)545216636416ULL),((void*)545216633344ULL));
stats[407]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545220407552ULL),((void*)545224012032ULL));
stats[408]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216624128ULL));
stats[409]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000408;}
stats[410]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000409;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663118848ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000409;stats[0]++;stats[1]+=3;}
stats[411]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,131072UL))return 2000410;
stats[412]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545216999680ULL),((void*)545257705984ULL),((void*)545216624128ULL),((void*)548112863232ULL));
stats[413]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545220407552ULL),((void*)545216999680ULL),((void*)545217130752ULL),((void*)545216422144ULL));
stats[414]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216421888ULL));
stats[415]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000414;}
stats[416]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000415;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663120896ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000415;stats[0]++;stats[1]+=3;}
stats[417]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257574912ULL,786432UL))return 2000416;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238819328ULL),((void*)545257574912ULL),786432UL);
stats[418]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220407552ULL),((void*)545238819328ULL),((void*)545216421888ULL),((void*)548112855040ULL));
stats[419]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216421888ULL),((void*)545220407552ULL));
stats[420]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216299008ULL)(((void*)545222439168ULL),((void*)545224012032ULL),((void*)545220407552ULL),((void*)545216421888ULL),((void*)545216637696ULL),((void*)545216637440ULL));
stats[421]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545220407552ULL),((void*)545222439168ULL),((void*)545216607488ULL));
stats[422]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216421888ULL));
stats[423]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216422144ULL));
stats[424]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216607488ULL));
stats[425]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000424;}
stats[426]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000425;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663122944ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000425;stats[0]++;stats[1]+=3;}
stats[427]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,1310720UL))return 2000426;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238950400ULL),((void*)545257705984ULL),1310720UL);
stats[428]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233993728ULL)(((void*)545223225600ULL),((void*)545238950400ULL),((void*)545216607488ULL),((void*)548223438848ULL));
stats[429]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216319488ULL)(((void*)545216624128ULL),((void*)545223225600ULL));
stats[430]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233985536ULL)(((void*)545216607488ULL),((void*)545223225600ULL));
stats[431]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233981440ULL)(((void*)545216608000ULL),((void*)545223225600ULL));
stats[432]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545233977344ULL)(((void*)545224536320ULL),((void*)545223225600ULL),((void*)545216624128ULL),((void*)545216619776ULL),((void*)545930379264ULL));
stats[433]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233973248ULL)(((void*)546498789376ULL),((void*)545223225600ULL),((void*)545216607488ULL),((void*)545216620288ULL),((void*)545930379264ULL),((void*)545216608000ULL));
stats[434]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233960960ULL)(((void*)545223225600ULL),((void*)545224536320ULL),((void*)546498789376ULL));
stats[435]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233956864ULL)(((void*)545224274176ULL),((void*)545223225600ULL));
stats[436]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545257508864ULL),((void*)545224274176ULL),((void*)545216619776ULL));
stats[437]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000436;}
stats[438]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000437;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663124992ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000437;stats[0]++;stats[1]+=3;}
stats[439]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257771520ULL,786432UL))return 2000438;
stats[440]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220407552ULL),((void*)545257771520ULL),((void*)545216619776ULL),((void*)548112830464ULL));
stats[441]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216619776ULL),((void*)545220407552ULL));
stats[442]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545216311296ULL)(((void*)545223225600ULL),((void*)545222439168ULL),((void*)545220407552ULL),((void*)545216619776ULL),((void*)545216613632ULL));
stats[443]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545222439168ULL),((void*)545223225600ULL));
stats[444]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545220407552ULL),((void*)545222439168ULL),((void*)545216610560ULL));
stats[445]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216619776ULL));
stats[446]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000445;}
stats[447]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000446;}
{struct Submit submit={5,6000,0,6,0,0,18446743524559585280ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000446;stats[0]++;stats[1]+=6;}
stats[448]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,6291456UL))return 2000447;
stats[449]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545263997440ULL),((void*)545257705984ULL),((void*)545216619776ULL),((void*)548214247424ULL),((void*)545216421888ULL),((void*)545216607488ULL));
stats[450]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000449;}
stats[451]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545216421888ULL),((void*)545216607488ULL));
stats[452]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545216619776ULL),((void*)545216607488ULL));
stats[453]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545263997440ULL)[r];unsigned b=((const unsigned*)545263997440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000452;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559587328ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000452;stats[0]++;stats[1]+=3;}
stats[454]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545264259840ULL)[r];unsigned b=((const unsigned*)545264259840ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000453;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559589376ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000453;stats[0]++;stats[1]+=3;}
stats[455]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545264522240ULL)[r];unsigned b=((const unsigned*)545264522240ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000454;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559591424ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000454;stats[0]++;stats[1]+=3;}
stats[456]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257508864ULL,393216UL))return 2000455;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545257508864ULL),393216UL);
stats[457]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257902080ULL,393216UL))return 2000456;
stats[458]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258295296ULL,786432UL))return 2000457;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239539712ULL),((void*)545258295296ULL),786432UL);
stats[459]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545222439168ULL),((void*)545238753280ULL),((void*)545257902080ULL),((void*)545216607488ULL),((void*)545216421888ULL),((void*)548112846848ULL));
stats[460]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220407552ULL),((void*)545239539712ULL),((void*)545216619776ULL),((void*)548112838656ULL));
stats[461]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545216307200ULL)(((void*)545216619776ULL),((void*)545222439168ULL),((void*)545220407552ULL));
stats[462]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216303104ULL)(((void*)545224012032ULL),((void*)545223225600ULL),((void*)545222439168ULL),((void*)545220407552ULL),((void*)545216619776ULL),((void*)545216616704ULL));
stats[463]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545220407552ULL),((void*)545224012032ULL));
stats[464]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216607488ULL));
stats[465]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000464;}
stats[466]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000465;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559593472ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000465;stats[0]++;stats[1]+=3;}
stats[467]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,131072UL))return 2000466;
stats[468]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545216999680ULL),((void*)545257705984ULL),((void*)545216607488ULL),((void*)548112826368ULL));
stats[469]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545217130752ULL),((void*)545216999680ULL),((void*)545217261824ULL),((void*)545216422144ULL));
stats[470]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545257508864ULL),((void*)545217130752ULL),((void*)545216421888ULL));
stats[471]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000470;}
stats[472]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000471;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559595520ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000471;stats[0]++;stats[1]+=3;}
stats[473]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257574912ULL,786432UL))return 2000472;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238819328ULL),((void*)545257574912ULL),786432UL);
stats[474]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220407552ULL),((void*)545238819328ULL),((void*)545216421888ULL),((void*)548112818176ULL));
stats[475]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216421888ULL),((void*)545220407552ULL));
stats[476]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216299008ULL)(((void*)545222439168ULL),((void*)545224012032ULL),((void*)545220407552ULL),((void*)545216421888ULL),((void*)545216621056ULL),((void*)545216620800ULL));
stats[477]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545220407552ULL),((void*)545222439168ULL),((void*)545216590848ULL));
stats[478]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216421888ULL));
stats[479]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216422144ULL));
stats[480]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216590848ULL));
stats[481]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000480;}
stats[482]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000481;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559597568ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000481;stats[0]++;stats[1]+=3;}
stats[483]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,1310720UL))return 2000482;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238950400ULL),((void*)545257705984ULL),1310720UL);
stats[484]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233993728ULL)(((void*)545223225600ULL),((void*)545238950400ULL),((void*)545216590848ULL),((void*)548223426560ULL));
stats[485]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216319488ULL)(((void*)545216607488ULL),((void*)545223225600ULL));
stats[486]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233985536ULL)(((void*)545216590848ULL),((void*)545223225600ULL));
stats[487]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233981440ULL)(((void*)545216591360ULL),((void*)545223225600ULL));
stats[488]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545233977344ULL)(((void*)545224536320ULL),((void*)545223225600ULL),((void*)545216607488ULL),((void*)545216603136ULL),((void*)545930379264ULL));
stats[489]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233973248ULL)(((void*)546486992896ULL),((void*)545223225600ULL),((void*)545216590848ULL),((void*)545216603648ULL),((void*)545930379264ULL),((void*)545216591360ULL));
stats[490]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233960960ULL)(((void*)545223225600ULL),((void*)545224536320ULL),((void*)546486992896ULL));
stats[491]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233956864ULL)(((void*)545224274176ULL),((void*)545223225600ULL));
stats[492]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545257508864ULL),((void*)545224274176ULL),((void*)545216603136ULL));
stats[493]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000492;}
stats[494]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000493;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559599616ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000493;stats[0]++;stats[1]+=3;}
stats[495]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257771520ULL,786432UL))return 2000494;
stats[496]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220407552ULL),((void*)545257771520ULL),((void*)545216603136ULL),((void*)548111745024ULL));
stats[497]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216603136ULL),((void*)545220407552ULL));
stats[498]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545216311296ULL)(((void*)545223225600ULL),((void*)545222439168ULL),((void*)545220407552ULL),((void*)545216603136ULL),((void*)545216596992ULL));
stats[499]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545222439168ULL),((void*)545223225600ULL));
stats[500]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545220407552ULL),((void*)545222439168ULL),((void*)545216593920ULL));
stats[501]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216603136ULL));
stats[502]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000501;}
stats[503]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000502;}
{struct Submit submit={5,6000,0,6,0,0,18446743524559601664ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000502;stats[0]++;stats[1]+=6;}
stats[504]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,6291456UL))return 2000503;
stats[505]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545263997440ULL),((void*)545257705984ULL),((void*)545216603136ULL),((void*)548214198272ULL),((void*)545216421888ULL),((void*)545216590848ULL));
stats[506]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000505;}
stats[507]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545216421888ULL),((void*)545216590848ULL));
stats[508]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545216603136ULL),((void*)545216590848ULL));
stats[509]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545263997440ULL)[r];unsigned b=((const unsigned*)545263997440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000508;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559603712ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000508;stats[0]++;stats[1]+=3;}
stats[510]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545264259840ULL)[r];unsigned b=((const unsigned*)545264259840ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000509;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559605760ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000509;stats[0]++;stats[1]+=3;}
stats[511]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545264522240ULL)[r];unsigned b=((const unsigned*)545264522240ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000510;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559607808ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000510;stats[0]++;stats[1]+=3;}
stats[512]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257508864ULL,393216UL))return 2000511;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545257508864ULL),393216UL);
stats[513]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257902080ULL,393216UL))return 2000512;
stats[514]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258295296ULL,786432UL))return 2000513;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239539712ULL),((void*)545258295296ULL),786432UL);
stats[515]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545222439168ULL),((void*)545238753280ULL),((void*)545257902080ULL),((void*)545216590848ULL),((void*)545216421888ULL),((void*)548112809984ULL));
stats[516]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220407552ULL),((void*)545239539712ULL),((void*)545216603136ULL),((void*)548111753216ULL));
stats[517]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545216307200ULL)(((void*)545216603136ULL),((void*)545222439168ULL),((void*)545220407552ULL));
stats[518]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216303104ULL)(((void*)545224012032ULL),((void*)545223225600ULL),((void*)545222439168ULL),((void*)545220407552ULL),((void*)545216603136ULL),((void*)545216600064ULL));
stats[519]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545220407552ULL),((void*)545224012032ULL));
stats[520]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216590848ULL));
stats[521]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000520;}
stats[522]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000521;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559609856ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000521;stats[0]++;stats[1]+=3;}
stats[523]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,131072UL))return 2000522;
stats[524]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545216999680ULL),((void*)545257705984ULL),((void*)545216590848ULL),((void*)548111740928ULL));
stats[525]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545217130752ULL),((void*)545216999680ULL),((void*)545217392896ULL),((void*)545216422144ULL));
stats[526]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545257508864ULL),((void*)545217130752ULL),((void*)545216421888ULL));
stats[527]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000526;}
stats[528]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000527;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559611904ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000527;stats[0]++;stats[1]+=3;}
stats[529]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257574912ULL,786432UL))return 2000528;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238819328ULL),((void*)545257574912ULL),786432UL);
stats[530]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220407552ULL),((void*)545238819328ULL),((void*)545216421888ULL),((void*)548111732736ULL));
stats[531]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216421888ULL),((void*)545220407552ULL));
stats[532]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216299008ULL)(((void*)545222439168ULL),((void*)545224012032ULL),((void*)545220407552ULL),((void*)545216421888ULL),((void*)545216604416ULL),((void*)545216604160ULL));
stats[533]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545220407552ULL),((void*)545222439168ULL),((void*)545216573184ULL));
stats[534]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216421888ULL));
stats[535]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216422144ULL));
stats[536]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216573184ULL));
stats[537]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000536;}
stats[538]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000537;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559613952ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000537;stats[0]++;stats[1]+=3;}
stats[539]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,2621440UL))return 2000538;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238950400ULL),((void*)545257705984ULL),2621440UL);
stats[540]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233596416ULL)(((void*)545223225600ULL),((void*)545238950400ULL),((void*)545216573184ULL),((void*)548223406080ULL));
stats[541]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216294912ULL)(((void*)545216590848ULL),((void*)545223225600ULL));
stats[542]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233588224ULL)(((void*)545216573184ULL),((void*)545223225600ULL));
stats[543]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233584128ULL)(((void*)545216573696ULL),((void*)545223225600ULL));
stats[544]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545233580032ULL)(((void*)545225847040ULL),((void*)545223225600ULL),((void*)545216590848ULL),((void*)545216585472ULL),((void*)545546043392ULL));
stats[545]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233575936ULL)(((void*)545997291520ULL),((void*)545223225600ULL),((void*)545216573184ULL),((void*)545216586496ULL),((void*)545546043392ULL),((void*)545216573696ULL));
stats[546]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233563648ULL)(((void*)545223225600ULL),((void*)545225847040ULL),((void*)545997291520ULL));
stats[547]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233559552ULL)(((void*)545225322752ULL),((void*)545223225600ULL));
stats[548]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233555456ULL)(((void*)545226371328ULL),((void*)545223225600ULL));
stats[549]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545257508864ULL),((void*)545225322752ULL),((void*)545216585472ULL));
stats[550]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545257771264ULL),((void*)545226371328ULL),((void*)545216585728ULL));
stats[551]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000550;}
stats[552]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,262400ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000551;}
stats[553]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000552;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559616000ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000552;stats[0]++;stats[1]+=3;}
stats[554]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545257771264ULL)[r];unsigned b=((const unsigned*)545257771264ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000553;}
{struct Submit submit={5,6000,0,3,0,0,18446743525226643456ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000553;stats[0]++;stats[1]+=3;}
stats[555]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258033664ULL,393216UL))return 2000554;
stats[556]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258426880ULL,393216UL))return 2000555;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545258426880ULL),393216UL);
stats[557]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545220407552ULL),((void*)545258033664ULL),((void*)545238753280ULL),((void*)545216585472ULL),((void*)545216585728ULL),((void*)548074041344ULL));
stats[558]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216585472ULL),((void*)545220407552ULL));
stats[559]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545216311296ULL)(((void*)545223225600ULL),((void*)545222439168ULL),((void*)545220407552ULL),((void*)545216585472ULL),((void*)545216579328ULL));
stats[560]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545222439168ULL),((void*)545223225600ULL));
stats[561]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545220407552ULL),((void*)545222439168ULL),((void*)545216576256ULL));
stats[562]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216585472ULL));
stats[563]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000562;}
stats[564]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000563;}
{struct Submit submit={5,6000,0,6,0,0,18446743525226645504ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000563;stats[0]++;stats[1]+=6;}
stats[565]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,6291456UL))return 2000564;
stats[566]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545263997440ULL),((void*)545257705984ULL),((void*)545216585472ULL),((void*)548212785152ULL),((void*)545216421888ULL),((void*)545216585984ULL));
stats[567]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000566;}
stats[568]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545216421888ULL),((void*)545216585984ULL));
stats[569]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545216587008ULL),((void*)545216585984ULL));
stats[570]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545263997440ULL)[r];unsigned b=((const unsigned*)545263997440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000569;}
{struct Submit submit={5,6000,0,3,0,0,18446743525226647552ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000569;stats[0]++;stats[1]+=3;}
stats[571]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545264259840ULL)[r];unsigned b=((const unsigned*)545264259840ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000570;}
{struct Submit submit={5,6000,0,3,0,0,18446743525226649600ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000570;stats[0]++;stats[1]+=3;}
stats[572]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545264522240ULL)[r];unsigned b=((const unsigned*)545264522240ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000571;}
{struct Submit submit={5,6000,0,3,0,0,18446743525226651648ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000571;stats[0]++;stats[1]+=3;}
stats[573]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257508864ULL,393216UL))return 2000572;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545257508864ULL),393216UL);
stats[574]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257902080ULL,393216UL))return 2000573;
stats[575]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258295296ULL,786432UL))return 2000574;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239539712ULL),((void*)545258295296ULL),786432UL);
stats[576]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545222439168ULL),((void*)545238753280ULL),((void*)545257902080ULL),((void*)545216585984ULL),((void*)545216421888ULL),((void*)548111724544ULL));
stats[577]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220407552ULL),((void*)545239539712ULL),((void*)545216587008ULL),((void*)548074049536ULL));
stats[578]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545216307200ULL)(((void*)545216585472ULL),((void*)545222439168ULL),((void*)545220407552ULL));
stats[579]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216303104ULL)(((void*)545224012032ULL),((void*)545223225600ULL),((void*)545222439168ULL),((void*)545220407552ULL),((void*)545216585472ULL),((void*)545216582400ULL));
stats[580]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545220407552ULL),((void*)545224012032ULL));
stats[581]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216573184ULL));
stats[582]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000581;}
stats[583]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000582;}
{struct Submit submit={5,6000,0,3,0,0,18446743525226653696ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000582;stats[0]++;stats[1]+=3;}
stats[584]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,131072UL))return 2000583;
stats[585]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545216999680ULL),((void*)545257705984ULL),((void*)545216573184ULL),((void*)548072067072ULL));
stats[586]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545217130752ULL),((void*)545216999680ULL),((void*)545217523968ULL),((void*)545216422144ULL));
stats[587]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545257508864ULL),((void*)545217130752ULL),((void*)545216421888ULL));
stats[588]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000587;}
stats[589]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000588;}
{struct Submit submit={5,6000,0,3,0,0,18446743525226655744ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000588;stats[0]++;stats[1]+=3;}
stats[590]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257574912ULL,786432UL))return 2000589;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238819328ULL),((void*)545257574912ULL),786432UL);
stats[591]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220407552ULL),((void*)545238819328ULL),((void*)545216421888ULL),((void*)548072460288ULL));
stats[592]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216421888ULL),((void*)545220407552ULL));
stats[593]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216299008ULL)(((void*)545222439168ULL),((void*)545224012032ULL),((void*)545220407552ULL),((void*)545216421888ULL),((void*)545216587776ULL),((void*)545216587520ULL));
stats[594]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545220407552ULL),((void*)545222439168ULL),((void*)545216556544ULL));
stats[595]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216421888ULL));
stats[596]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216422144ULL));
stats[597]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216556544ULL));
stats[598]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000597;}
stats[599]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000598;}
{struct Submit submit={5,6000,0,3,0,0,18446743525226657792ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000598;stats[0]++;stats[1]+=3;}
stats[600]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,1310720UL))return 2000599;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238950400ULL),((void*)545257705984ULL),1310720UL);
stats[601]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233993728ULL)(((void*)545223225600ULL),((void*)545238950400ULL),((void*)545216556544ULL),((void*)548223393792ULL));
stats[602]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216319488ULL)(((void*)545216573184ULL),((void*)545223225600ULL));
stats[603]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233985536ULL)(((void*)545216556544ULL),((void*)545223225600ULL));
stats[604]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233981440ULL)(((void*)545216557056ULL),((void*)545223225600ULL));
stats[605]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545233977344ULL)(((void*)545224536320ULL),((void*)545223225600ULL),((void*)545216573184ULL),((void*)545216568832ULL),((void*)545930379264ULL));
stats[606]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233973248ULL)(((void*)545996767232ULL),((void*)545223225600ULL),((void*)545216556544ULL),((void*)545216569344ULL),((void*)545930379264ULL),((void*)545216557056ULL));
stats[607]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233960960ULL)(((void*)545223225600ULL),((void*)545224536320ULL),((void*)545996767232ULL));
stats[608]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233956864ULL)(((void*)545224274176ULL),((void*)545223225600ULL));
stats[609]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545257508864ULL),((void*)545224274176ULL),((void*)545216568832ULL));
stats[610]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000609;}
stats[611]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000610;}
{struct Submit submit={5,6000,0,3,0,0,18446743525226659840ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000610;stats[0]++;stats[1]+=3;}
stats[612]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257771520ULL,786432UL))return 2000611;
stats[613]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220407552ULL),((void*)545257771520ULL),((void*)545216568832ULL),((void*)548074016768ULL));
stats[614]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216568832ULL),((void*)545220407552ULL));
stats[615]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545216311296ULL)(((void*)545223225600ULL),((void*)545222439168ULL),((void*)545220407552ULL),((void*)545216568832ULL),((void*)545216562688ULL));
stats[616]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545222439168ULL),((void*)545223225600ULL));
stats[617]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545220407552ULL),((void*)545222439168ULL),((void*)545216559616ULL));
stats[618]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216568832ULL));
stats[619]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000618;}
stats[620]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000619;}
{struct Submit submit={5,6000,0,6,0,0,18446743525226661888ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000619;stats[0]++;stats[1]+=6;}
stats[621]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,6291456UL))return 2000620;
stats[622]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545263997440ULL),((void*)545257705984ULL),((void*)545216568832ULL),((void*)548113629184ULL),((void*)545216421888ULL),((void*)545216556544ULL));
stats[623]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000622;}
stats[624]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545216421888ULL),((void*)545216556544ULL));
stats[625]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545216568832ULL),((void*)545216556544ULL));
stats[626]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545263997440ULL)[r];unsigned b=((const unsigned*)545263997440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000625;}
{struct Submit submit={5,6000,0,3,0,0,18446743525226663936ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000625;stats[0]++;stats[1]+=3;}
stats[627]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545264259840ULL)[r];unsigned b=((const unsigned*)545264259840ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000626;}
{struct Submit submit={5,6000,0,3,0,0,18446743525226665984ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000626;stats[0]++;stats[1]+=3;}
stats[628]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545264522240ULL)[r];unsigned b=((const unsigned*)545264522240ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000627;}
{struct Submit submit={5,6000,0,3,0,0,18446743525226668032ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000627;stats[0]++;stats[1]+=3;}
stats[629]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257508864ULL,393216UL))return 2000628;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545257508864ULL),393216UL);
stats[630]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257902080ULL,393216UL))return 2000629;
stats[631]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258295296ULL,786432UL))return 2000630;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239539712ULL),((void*)545258295296ULL),786432UL);
stats[632]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545222439168ULL),((void*)545238753280ULL),((void*)545257902080ULL),((void*)545216556544ULL),((void*)545216421888ULL),((void*)548074033152ULL));
stats[633]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220407552ULL),((void*)545239539712ULL),((void*)545216568832ULL),((void*)548074024960ULL));
stats[634]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545216307200ULL)(((void*)545216568832ULL),((void*)545222439168ULL),((void*)545220407552ULL));
stats[635]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216303104ULL)(((void*)545224012032ULL),((void*)545223225600ULL),((void*)545222439168ULL),((void*)545220407552ULL),((void*)545216568832ULL),((void*)545216565760ULL));
stats[636]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545220407552ULL),((void*)545224012032ULL));
stats[637]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216556544ULL));
stats[638]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000637;}
stats[639]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000638;}
{struct Submit submit={5,6000,0,3,0,0,18446743525226670080ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000638;stats[0]++;stats[1]+=3;}
stats[640]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,131072UL))return 2000639;
stats[641]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545216999680ULL),((void*)545257705984ULL),((void*)545216556544ULL),((void*)548073615360ULL));
stats[642]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545217130752ULL),((void*)545216999680ULL),((void*)545217655040ULL),((void*)545216422144ULL));
stats[643]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545257508864ULL),((void*)545217130752ULL),((void*)545216421888ULL));
stats[644]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000643;}
stats[645]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000644;}
{struct Submit submit={5,6000,0,3,0,0,18446743525226672128ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000644;stats[0]++;stats[1]+=3;}
stats[646]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257574912ULL,786432UL))return 2000645;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238819328ULL),((void*)545257574912ULL),786432UL);
stats[647]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545216999680ULL),((void*)545238819328ULL),((void*)545216421888ULL),((void*)548074008576ULL));
stats[648]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216421888ULL),((void*)545216999680ULL));
stats[649]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216299008ULL)(((void*)545220407552ULL),((void*)545224012032ULL),((void*)545216999680ULL),((void*)545216421888ULL),((void*)545216570112ULL),((void*)545216569856ULL));
stats[650]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545216999680ULL),((void*)545220407552ULL),((void*)545216539904ULL));
stats[651]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216421888ULL));
stats[652]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216422144ULL));
stats[653]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545216999680ULL),((void*)545216539904ULL));
stats[654]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000653;}
stats[655]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000654;}
{struct Submit submit={5,6000,0,3,0,0,18446743525226674176ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000654;stats[0]++;stats[1]+=3;}
stats[656]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,1310720UL))return 2000655;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238950400ULL),((void*)545257705984ULL),1310720UL);
stats[657]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233993728ULL)(((void*)545222439168ULL),((void*)545238950400ULL),((void*)545216539904ULL),((void*)548223307776ULL));
stats[658]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216319488ULL)(((void*)545221193984ULL),((void*)545222439168ULL));
stats[659]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233985536ULL)(((void*)545216539904ULL),((void*)545222439168ULL));
stats[660]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233981440ULL)(((void*)545216540416ULL),((void*)545222439168ULL));
stats[661]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545233977344ULL)(((void*)545223749888ULL),((void*)545222439168ULL),((void*)545221193984ULL),((void*)545216552192ULL),((void*)545930379264ULL));
stats[662]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233973248ULL)(((void*)545995194368ULL),((void*)545222439168ULL),((void*)545216539904ULL),((void*)545216552704ULL),((void*)545930379264ULL),((void*)545216540416ULL));
stats[663]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233960960ULL)(((void*)545222439168ULL),((void*)545223749888ULL),((void*)545995194368ULL));
stats[664]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233956864ULL)(((void*)545223487744ULL),((void*)545222439168ULL));
stats[665]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545257508864ULL),((void*)545223487744ULL),((void*)545216552192ULL));
stats[666]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000665;}
stats[667]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000666;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343587328ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000666;stats[0]++;stats[1]+=3;}
stats[668]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257771520ULL,786432UL))return 2000667;
stats[669]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545216999680ULL),((void*)545257771520ULL),((void*)545216552192ULL),((void*)548073984000ULL));
stats[670]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216552192ULL),((void*)545216999680ULL));
stats[671]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545216311296ULL)(((void*)545222439168ULL),((void*)545220407552ULL),((void*)545216999680ULL),((void*)545216552192ULL),((void*)545216546048ULL));
stats[672]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545216999680ULL),((void*)545222439168ULL));
stats[673]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545220407552ULL),((void*)545216999680ULL),((void*)545216542976ULL));
stats[674]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216552192ULL));
stats[675]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000674;}
stats[676]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000675;}
{struct Submit submit={5,6000,0,6,0,0,18446743527343589376ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000675;stats[0]++;stats[1]+=6;}
stats[677]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,6291456UL))return 2000676;
stats[678]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545263997440ULL),((void*)545257705984ULL),((void*)545216552192ULL),((void*)548113580032ULL),((void*)545216421888ULL),((void*)545216539904ULL));
stats[679]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000678;}
stats[680]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545216421888ULL),((void*)545216539904ULL));
stats[681]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545216552192ULL),((void*)545216539904ULL));
stats[682]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545263997440ULL)[r];unsigned b=((const unsigned*)545263997440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000681;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343591424ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000681;stats[0]++;stats[1]+=3;}
stats[683]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545264259840ULL)[r];unsigned b=((const unsigned*)545264259840ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000682;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343593472ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000682;stats[0]++;stats[1]+=3;}
stats[684]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545264522240ULL)[r];unsigned b=((const unsigned*)545264522240ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000683;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343595520ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000683;stats[0]++;stats[1]+=3;}
stats[685]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257508864ULL,393216UL))return 2000684;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545257508864ULL),393216UL);
stats[686]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257902080ULL,393216UL))return 2000685;
stats[687]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258295296ULL,786432UL))return 2000686;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239539712ULL),((void*)545258295296ULL),786432UL);
stats[688]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545216999680ULL),((void*)545238753280ULL),((void*)545257902080ULL),((void*)545216539904ULL),((void*)545216421888ULL),((void*)548074000384ULL));
stats[689]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220407552ULL),((void*)545239539712ULL),((void*)545216552192ULL),((void*)548073992192ULL));
stats[690]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545216307200ULL)(((void*)545216552192ULL),((void*)545216999680ULL),((void*)545220407552ULL));
stats[691]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216303104ULL)(((void*)545223225600ULL),((void*)545222439168ULL),((void*)545216999680ULL),((void*)545220407552ULL),((void*)545216552192ULL),((void*)545216549120ULL));
stats[692]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545222439168ULL),((void*)545223225600ULL));
stats[693]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545222439168ULL),((void*)545216539904ULL));
stats[694]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000693;}
stats[695]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000694;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343597568ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000694;stats[0]++;stats[1]+=3;}
stats[696]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,131072UL))return 2000695;
stats[697]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545216999680ULL),((void*)545257705984ULL),((void*)545216539904ULL),((void*)548073979904ULL));
stats[698]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545217130752ULL),((void*)545216999680ULL),((void*)545217786112ULL),((void*)545216422144ULL));
stats[699]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545257508864ULL),((void*)545217130752ULL),((void*)545216421888ULL));
stats[700]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000699;}
stats[701]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000700;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343599616ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000700;stats[0]++;stats[1]+=3;}
stats[702]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257574912ULL,786432UL))return 2000701;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238819328ULL),((void*)545257574912ULL),786432UL);
stats[703]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545222439168ULL),((void*)545238819328ULL),((void*)545216421888ULL),((void*)548073971712ULL));
stats[704]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216421888ULL),((void*)545222439168ULL));
stats[705]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216299008ULL)(((void*)545220407552ULL),((void*)545223225600ULL),((void*)545222439168ULL),((void*)545216421888ULL),((void*)545216553472ULL),((void*)545216553216ULL));
stats[706]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545216999680ULL),((void*)545220407552ULL),((void*)545216523264ULL));
stats[707]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216421888ULL));
stats[708]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216422144ULL));
stats[709]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545216999680ULL),((void*)545216523264ULL));
stats[710]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000709;}
stats[711]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000710;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343601664ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000710;stats[0]++;stats[1]+=3;}
stats[712]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,1310720UL))return 2000711;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238950400ULL),((void*)545257705984ULL),1310720UL);
stats[713]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233993728ULL)(((void*)545222439168ULL),((void*)545238950400ULL),((void*)545216523264ULL),((void*)548223295488ULL));
stats[714]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216319488ULL)(((void*)545221193984ULL),((void*)545222439168ULL));
stats[715]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233985536ULL)(((void*)545216523264ULL),((void*)545222439168ULL));
stats[716]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233981440ULL)(((void*)545216523776ULL),((void*)545222439168ULL));
stats[717]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545233977344ULL)(((void*)545223749888ULL),((void*)545222439168ULL),((void*)545221193984ULL),((void*)545216535552ULL),((void*)545930379264ULL));
stats[718]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233973248ULL)(((void*)545994670080ULL),((void*)545222439168ULL),((void*)545216523264ULL),((void*)545216536064ULL),((void*)545930379264ULL),((void*)545216523776ULL));
stats[719]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233960960ULL)(((void*)545222439168ULL),((void*)545223749888ULL),((void*)545994670080ULL));
stats[720]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233956864ULL)(((void*)545223487744ULL),((void*)545222439168ULL));
stats[721]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545257508864ULL),((void*)545223487744ULL),((void*)545216535552ULL));
stats[722]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000721;}
stats[723]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000722;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343603712ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000722;stats[0]++;stats[1]+=3;}
stats[724]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257771520ULL,786432UL))return 2000723;
stats[725]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545216999680ULL),((void*)545257771520ULL),((void*)545216535552ULL),((void*)548073947136ULL));
stats[726]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216535552ULL),((void*)545216999680ULL));
stats[727]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545216311296ULL)(((void*)545222439168ULL),((void*)545220407552ULL),((void*)545216999680ULL),((void*)545216535552ULL),((void*)545216529408ULL));
stats[728]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545220407552ULL),((void*)545222439168ULL));
stats[729]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545216999680ULL),((void*)545220407552ULL),((void*)545216526336ULL));
stats[730]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545257508864ULL),((void*)545216999680ULL),((void*)545216535552ULL));
stats[731]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000730;}
stats[732]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000731;}
{struct Submit submit={5,6000,0,6,0,0,18446743527343605760ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000731;stats[0]++;stats[1]+=6;}
stats[733]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,6291456UL))return 2000732;
stats[734]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545263997440ULL),((void*)545257705984ULL),((void*)545216535552ULL),((void*)548113530880ULL),((void*)545216421888ULL),((void*)545216523264ULL));
stats[735]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000734;}
stats[736]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545216421888ULL),((void*)545216523264ULL));
stats[737]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545216535552ULL),((void*)545216523264ULL));
stats[738]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545263997440ULL)[r];unsigned b=((const unsigned*)545263997440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000737;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343607808ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000737;stats[0]++;stats[1]+=3;}
stats[739]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545264259840ULL)[r];unsigned b=((const unsigned*)545264259840ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000738;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343609856ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000738;stats[0]++;stats[1]+=3;}
stats[740]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545264522240ULL)[r];unsigned b=((const unsigned*)545264522240ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000739;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343611904ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000739;stats[0]++;stats[1]+=3;}
stats[741]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257508864ULL,393216UL))return 2000740;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545257508864ULL),393216UL);
stats[742]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257902080ULL,393216UL))return 2000741;
stats[743]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258295296ULL,786432UL))return 2000742;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239539712ULL),((void*)545258295296ULL),786432UL);
stats[744]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545220407552ULL),((void*)545238753280ULL),((void*)545257902080ULL),((void*)545216523264ULL),((void*)545216421888ULL),((void*)548073963520ULL));
stats[745]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545216999680ULL),((void*)545239539712ULL),((void*)545216535552ULL),((void*)548073955328ULL));
stats[746]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545216307200ULL)(((void*)545216535552ULL),((void*)545220407552ULL),((void*)545216999680ULL));
stats[747]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216303104ULL)(((void*)545223225600ULL),((void*)545222439168ULL),((void*)545220407552ULL),((void*)545216999680ULL),((void*)545216535552ULL),((void*)545216532480ULL));
stats[748]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545222439168ULL),((void*)545223225600ULL));
stats[749]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545222439168ULL),((void*)545216523264ULL));
stats[750]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000749;}
stats[751]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000750;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343613952ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000750;stats[0]++;stats[1]+=3;}
stats[752]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,131072UL))return 2000751;
stats[753]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545222439168ULL),((void*)545257705984ULL),((void*)545216523264ULL),((void*)548073943040ULL));
stats[754]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545222570240ULL),((void*)545222439168ULL),((void*)545217917184ULL),((void*)545216422144ULL));
stats[755]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545257508864ULL),((void*)545222570240ULL),((void*)545216421888ULL));
stats[756]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000755;}
stats[757]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000756;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343616000ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000756;stats[0]++;stats[1]+=3;}
stats[758]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257574912ULL,786432UL))return 2000757;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238819328ULL),((void*)545257574912ULL),786432UL);
stats[759]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545222439168ULL),((void*)545238819328ULL),((void*)545216421888ULL),((void*)548073934848ULL));
stats[760]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216421888ULL),((void*)545222439168ULL));
stats[761]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216299008ULL)(((void*)545220407552ULL),((void*)545223225600ULL),((void*)545222439168ULL),((void*)545216421888ULL),((void*)545216536832ULL),((void*)545216536576ULL));
stats[762]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545216999680ULL),((void*)545220407552ULL),((void*)545216506624ULL));
stats[763]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216421888ULL));
stats[764]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216422144ULL));
stats[765]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545216999680ULL),((void*)545216506624ULL));
stats[766]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000765;}
stats[767]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000766;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343618048ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000766;stats[0]++;stats[1]+=3;}
stats[768]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,1310720UL))return 2000767;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238950400ULL),((void*)545257705984ULL),1310720UL);
stats[769]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233993728ULL)(((void*)545222439168ULL),((void*)545238950400ULL),((void*)545216506624ULL),((void*)548223283200ULL));
stats[770]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216319488ULL)(((void*)545221193984ULL),((void*)545222439168ULL));
stats[771]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233985536ULL)(((void*)545216506624ULL),((void*)545222439168ULL));
stats[772]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233981440ULL)(((void*)545216507136ULL),((void*)545222439168ULL));
stats[773]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545233977344ULL)(((void*)545216999680ULL),((void*)545222439168ULL),((void*)545221193984ULL),((void*)545216518912ULL),((void*)545930379264ULL));
stats[774]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233973248ULL)(((void*)545994145792ULL),((void*)545222439168ULL),((void*)545216506624ULL),((void*)545216519424ULL),((void*)545930379264ULL),((void*)545216507136ULL));
stats[775]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233960960ULL)(((void*)545222439168ULL),((void*)545216999680ULL),((void*)545994145792ULL));
stats[776]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233956864ULL)(((void*)545216999680ULL),((void*)545222439168ULL));
stats[777]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545257508864ULL),((void*)545216999680ULL),((void*)545216518912ULL));
stats[778]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000777;}
stats[779]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000778;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204904448ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000778;stats[0]++;stats[1]+=3;}
stats[780]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257771520ULL,786432UL))return 2000779;
stats[781]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545216999680ULL),((void*)545257771520ULL),((void*)545216518912ULL),((void*)548073910272ULL));
stats[782]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216518912ULL),((void*)545216999680ULL));
stats[783]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545216311296ULL)(((void*)545222439168ULL),((void*)545220407552ULL),((void*)545216999680ULL),((void*)545216518912ULL),((void*)545216512768ULL));
stats[784]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545220407552ULL),((void*)545222439168ULL));
stats[785]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545216999680ULL),((void*)545220407552ULL),((void*)545216509696ULL));
stats[786]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545257508864ULL),((void*)545216999680ULL),((void*)545216518912ULL));
stats[787]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000786;}
stats[788]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000787;}
{struct Submit submit={5,6000,0,6,0,0,18446743524204906496ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000787;stats[0]++;stats[1]+=6;}
stats[789]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,6291456UL))return 2000788;
stats[790]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545263997440ULL),((void*)545257705984ULL),((void*)545216518912ULL),((void*)548113481728ULL),((void*)545216421888ULL),((void*)545216506624ULL));
stats[791]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000790;}
stats[792]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545216421888ULL),((void*)545216506624ULL));
stats[793]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545216518912ULL),((void*)545216506624ULL));
stats[794]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545263997440ULL)[r];unsigned b=((const unsigned*)545263997440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000793;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204908544ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000793;stats[0]++;stats[1]+=3;}
stats[795]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545264259840ULL)[r];unsigned b=((const unsigned*)545264259840ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000794;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204910592ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000794;stats[0]++;stats[1]+=3;}
stats[796]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545264522240ULL)[r];unsigned b=((const unsigned*)545264522240ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000795;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204912640ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000795;stats[0]++;stats[1]+=3;}
stats[797]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257508864ULL,393216UL))return 2000796;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545257508864ULL),393216UL);
stats[798]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257902080ULL,393216UL))return 2000797;
stats[799]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258295296ULL,786432UL))return 2000798;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239539712ULL),((void*)545258295296ULL),786432UL);
stats[800]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545220407552ULL),((void*)545238753280ULL),((void*)545257902080ULL),((void*)545216506624ULL),((void*)545216421888ULL),((void*)548073926656ULL));
stats[801]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545216999680ULL),((void*)545239539712ULL),((void*)545216518912ULL),((void*)548073918464ULL));
stats[802]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545216307200ULL)(((void*)545216518912ULL),((void*)545220407552ULL),((void*)545216999680ULL));
stats[803]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216303104ULL)(((void*)545223225600ULL),((void*)545222439168ULL),((void*)545220407552ULL),((void*)545216999680ULL),((void*)545216518912ULL),((void*)545216515840ULL));
stats[804]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545222439168ULL),((void*)545223225600ULL));
stats[805]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545222439168ULL),((void*)545216506624ULL));
stats[806]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000805;}
stats[807]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000806;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204914688ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000806;stats[0]++;stats[1]+=3;}
stats[808]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,131072UL))return 2000807;
stats[809]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545216523264ULL),((void*)545257705984ULL),((void*)545216506624ULL),((void*)548073906176ULL));
stats[810]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545222439168ULL),((void*)545216523264ULL),((void*)545218048256ULL),((void*)545216422144ULL));
stats[811]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545257508864ULL),((void*)545222439168ULL),((void*)545216421888ULL));
stats[812]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000811;}
stats[813]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000812;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204916736ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000812;stats[0]++;stats[1]+=3;}
stats[814]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257574912ULL,786432UL))return 2000813;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238819328ULL),((void*)545257574912ULL),786432UL);
stats[815]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545222439168ULL),((void*)545238819328ULL),((void*)545216421888ULL),((void*)548073897984ULL));
stats[816]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216421888ULL),((void*)545222439168ULL));
stats[817]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216299008ULL)(((void*)545220407552ULL),((void*)545223225600ULL),((void*)545222439168ULL),((void*)545216421888ULL),((void*)545216520192ULL),((void*)545216519936ULL));
stats[818]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545216999680ULL),((void*)545220407552ULL),((void*)545216488960ULL));
stats[819]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216421888ULL));
stats[820]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216422144ULL));
stats[821]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545216999680ULL),((void*)545216488960ULL));
stats[822]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000821;}
stats[823]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000822;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204918784ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000822;stats[0]++;stats[1]+=3;}
stats[824]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,2621440UL))return 2000823;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238950400ULL),((void*)545257705984ULL),2621440UL);
stats[825]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233596416ULL)(((void*)545222439168ULL),((void*)545238950400ULL),((void*)545216488960ULL),((void*)548214177792ULL));
stats[826]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216294912ULL)(((void*)545221193984ULL),((void*)545222439168ULL));
stats[827]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233588224ULL)(((void*)545216488960ULL),((void*)545222439168ULL));
stats[828]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233584128ULL)(((void*)545216489472ULL),((void*)545222439168ULL));
stats[829]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545233580032ULL)(((void*)545225060608ULL),((void*)545222439168ULL),((void*)545221193984ULL),((void*)545216501248ULL),((void*)545546043392ULL));
stats[830]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233575936ULL)(((void*)545966555136ULL),((void*)545222439168ULL),((void*)545216488960ULL),((void*)545216502272ULL),((void*)545546043392ULL),((void*)545216489472ULL));
stats[831]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233563648ULL)(((void*)545222439168ULL),((void*)545225060608ULL),((void*)545966555136ULL));
stats[832]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233559552ULL)(((void*)545216999680ULL),((void*)545222439168ULL));
stats[833]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233555456ULL)(((void*)545224536320ULL),((void*)545222439168ULL));
stats[834]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545257508864ULL),((void*)545216999680ULL),((void*)545216501248ULL));
stats[835]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545257771264ULL),((void*)545224536320ULL),((void*)545216501504ULL));
stats[836]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000835;}
stats[837]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,262400ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000836;}
stats[838]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000837;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204920832ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000837;stats[0]++;stats[1]+=3;}
stats[839]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545257771264ULL)[r];unsigned b=((const unsigned*)545257771264ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000838;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204922880ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000838;stats[0]++;stats[1]+=3;}
stats[840]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258033664ULL,393216UL))return 2000839;
stats[841]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258426880ULL,393216UL))return 2000840;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545258426880ULL),393216UL);
stats[842]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545216999680ULL),((void*)545258033664ULL),((void*)545238753280ULL),((void*)545216501248ULL),((void*)545216501504ULL),((void*)548073873408ULL));
stats[843]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216501248ULL),((void*)545216999680ULL));
stats[844]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545216311296ULL)(((void*)545222439168ULL),((void*)545220407552ULL),((void*)545216999680ULL),((void*)545216501248ULL),((void*)545216495104ULL));
stats[845]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545220407552ULL),((void*)545222439168ULL));
stats[846]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545216999680ULL),((void*)545220407552ULL),((void*)545216492032ULL));
stats[847]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545257508864ULL),((void*)545216999680ULL),((void*)545216501248ULL));
stats[848]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000847;}
stats[849]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000848;}
{struct Submit submit={5,6000,0,6,0,0,18446743524204924928ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000848;stats[0]++;stats[1]+=6;}
stats[850]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,6291456UL))return 2000849;
stats[851]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545263997440ULL),((void*)545257705984ULL),((void*)545216501248ULL),((void*)548113432576ULL),((void*)545216421888ULL),((void*)545216501760ULL));
stats[852]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000851;}
stats[853]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545216421888ULL),((void*)545216501760ULL));
stats[854]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545216502784ULL),((void*)545216501760ULL));
stats[855]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545263997440ULL)[r];unsigned b=((const unsigned*)545263997440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000854;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204926976ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000854;stats[0]++;stats[1]+=3;}
stats[856]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545264259840ULL)[r];unsigned b=((const unsigned*)545264259840ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000855;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204929024ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000855;stats[0]++;stats[1]+=3;}
stats[857]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545264522240ULL)[r];unsigned b=((const unsigned*)545264522240ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000856;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204931072ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000856;stats[0]++;stats[1]+=3;}
stats[858]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257508864ULL,393216UL))return 2000857;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545257508864ULL),393216UL);
stats[859]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257902080ULL,393216UL))return 2000858;
stats[860]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258295296ULL,786432UL))return 2000859;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239539712ULL),((void*)545258295296ULL),786432UL);
stats[861]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545220407552ULL),((void*)545238753280ULL),((void*)545257902080ULL),((void*)545216501760ULL),((void*)545216421888ULL),((void*)548073889792ULL));
stats[862]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545216999680ULL),((void*)545239539712ULL),((void*)545216502784ULL),((void*)548073881600ULL));
stats[863]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545216307200ULL)(((void*)545216501248ULL),((void*)545220407552ULL),((void*)545216999680ULL));
stats[864]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216303104ULL)(((void*)545223225600ULL),((void*)545222439168ULL),((void*)545220407552ULL),((void*)545216999680ULL),((void*)545216501248ULL),((void*)545216498176ULL));
stats[865]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545222439168ULL),((void*)545223225600ULL));
stats[866]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545222439168ULL),((void*)545216488960ULL));
stats[867]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000866;}
stats[868]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000867;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204933120ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000867;stats[0]++;stats[1]+=3;}
stats[869]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,131072UL))return 2000868;
stats[870]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545216506624ULL),((void*)545257705984ULL),((void*)545216488960ULL),((void*)548073869312ULL));
stats[871]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545222439168ULL),((void*)545216506624ULL),((void*)545218179328ULL),((void*)545216422144ULL));
stats[872]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545257508864ULL),((void*)545222439168ULL),((void*)545216421888ULL));
stats[873]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000872;}
stats[874]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000873;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204935168ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000873;stats[0]++;stats[1]+=3;}
stats[875]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257574912ULL,786432UL))return 2000874;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238819328ULL),((void*)545257574912ULL),786432UL);
stats[876]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545222439168ULL),((void*)545238819328ULL),((void*)545216421888ULL),((void*)548073861120ULL));
stats[877]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216421888ULL),((void*)545222439168ULL));
stats[878]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216299008ULL)(((void*)545220407552ULL),((void*)545223225600ULL),((void*)545222439168ULL),((void*)545216421888ULL),((void*)545216503552ULL),((void*)545216503296ULL));
stats[879]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545216999680ULL),((void*)545220407552ULL),((void*)545216472320ULL));
stats[880]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216421888ULL));
stats[881]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216422144ULL));
stats[882]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545216999680ULL),((void*)545216472320ULL));
stats[883]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000882;}
stats[884]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000883;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342800896ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000883;stats[0]++;stats[1]+=3;}
stats[885]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,1310720UL))return 2000884;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238950400ULL),((void*)545257705984ULL),1310720UL);
stats[886]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233993728ULL)(((void*)545216999680ULL),((void*)545238950400ULL),((void*)545216472320ULL),((void*)548214165504ULL));
stats[887]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216319488ULL)(((void*)545221193984ULL),((void*)545216999680ULL));
stats[888]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233985536ULL)(((void*)545216472320ULL),((void*)545216999680ULL));
stats[889]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233981440ULL)(((void*)545216472832ULL),((void*)545216999680ULL));
stats[890]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545233977344ULL)(((void*)545222439168ULL),((void*)545216999680ULL),((void*)545221193984ULL),((void*)545216484608ULL),((void*)545930379264ULL));
stats[891]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233973248ULL)(((void*)545966030848ULL),((void*)545216999680ULL),((void*)545216472320ULL),((void*)545216485120ULL),((void*)545930379264ULL),((void*)545216472832ULL));
stats[892]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233960960ULL)(((void*)545216999680ULL),((void*)545222439168ULL),((void*)545966030848ULL));
stats[893]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233956864ULL)(((void*)545222439168ULL),((void*)545216999680ULL));
stats[894]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545257508864ULL),((void*)545222439168ULL),((void*)545216484608ULL));
stats[895]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000894;}
stats[896]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000895;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342802944ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000895;stats[0]++;stats[1]+=3;}
stats[897]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257771520ULL,786432UL))return 2000896;
stats[898]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545216999680ULL),((void*)545257771520ULL),((void*)545216484608ULL),((void*)548073836544ULL));
stats[899]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216484608ULL),((void*)545216999680ULL));
stats[900]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545216311296ULL)(((void*)545222439168ULL),((void*)545220407552ULL),((void*)545216999680ULL),((void*)545216484608ULL),((void*)545216478464ULL));
stats[901]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545220407552ULL),((void*)545222439168ULL));
stats[902]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545216999680ULL),((void*)545220407552ULL),((void*)545216475392ULL));
stats[903]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545257508864ULL),((void*)545216999680ULL),((void*)545216484608ULL));
stats[904]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000903;}
stats[905]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000904;}
{struct Submit submit={5,6000,0,6,0,0,18446743527342804992ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000904;stats[0]++;stats[1]+=6;}
stats[906]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,6291456UL))return 2000905;
stats[907]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545263997440ULL),((void*)545257705984ULL),((void*)545216484608ULL),((void*)548113383424ULL),((void*)545216421888ULL),((void*)545216472320ULL));
stats[908]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000907;}
stats[909]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545216421888ULL),((void*)545216472320ULL));
stats[910]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545216484608ULL),((void*)545216472320ULL));
stats[911]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545263997440ULL)[r];unsigned b=((const unsigned*)545263997440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000910;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342807040ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000910;stats[0]++;stats[1]+=3;}
stats[912]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545264259840ULL)[r];unsigned b=((const unsigned*)545264259840ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000911;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342809088ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000911;stats[0]++;stats[1]+=3;}
stats[913]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545264522240ULL)[r];unsigned b=((const unsigned*)545264522240ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000912;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342811136ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000912;stats[0]++;stats[1]+=3;}
stats[914]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257508864ULL,393216UL))return 2000913;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545257508864ULL),393216UL);
stats[915]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257902080ULL,393216UL))return 2000914;
stats[916]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258295296ULL,786432UL))return 2000915;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239539712ULL),((void*)545258295296ULL),786432UL);
stats[917]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545220407552ULL),((void*)545238753280ULL),((void*)545257902080ULL),((void*)545216472320ULL),((void*)545216421888ULL),((void*)548073852928ULL));
stats[918]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545216999680ULL),((void*)545239539712ULL),((void*)545216484608ULL),((void*)548073844736ULL));
stats[919]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545216307200ULL)(((void*)545216484608ULL),((void*)545220407552ULL),((void*)545216999680ULL));
stats[920]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216303104ULL)(((void*)545223225600ULL),((void*)545222439168ULL),((void*)545220407552ULL),((void*)545216999680ULL),((void*)545216484608ULL),((void*)545216481536ULL));
stats[921]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545222439168ULL),((void*)545223225600ULL));
stats[922]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545222439168ULL),((void*)545216472320ULL));
stats[923]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000922;}
stats[924]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000923;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342813184ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000923;stats[0]++;stats[1]+=3;}
stats[925]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,131072UL))return 2000924;
stats[926]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545216488960ULL),((void*)545257705984ULL),((void*)545216472320ULL),((void*)548073832448ULL));
stats[927]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545222439168ULL),((void*)545216488960ULL),((void*)545218310400ULL),((void*)545216422144ULL));
stats[928]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545257508864ULL),((void*)545222439168ULL),((void*)545216421888ULL));
stats[929]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000928;}
stats[930]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000929;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342815232ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000929;stats[0]++;stats[1]+=3;}
stats[931]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257574912ULL,786432UL))return 2000930;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238819328ULL),((void*)545257574912ULL),786432UL);
stats[932]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545222439168ULL),((void*)545238819328ULL),((void*)545216421888ULL),((void*)548073824256ULL));
stats[933]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216421888ULL),((void*)545222439168ULL));
stats[934]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216299008ULL)(((void*)545220407552ULL),((void*)545223225600ULL),((void*)545222439168ULL),((void*)545216421888ULL),((void*)545216485888ULL),((void*)545216485632ULL));
stats[935]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545216999680ULL),((void*)545220407552ULL),((void*)545216455680ULL));
stats[936]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216421888ULL));
stats[937]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216422144ULL));
stats[938]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545216999680ULL),((void*)545216455680ULL));
stats[939]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000938;}
stats[940]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000939;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342817280ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000939;stats[0]++;stats[1]+=3;}
stats[941]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,1310720UL))return 2000940;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238950400ULL),((void*)545257705984ULL),1310720UL);
stats[942]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233993728ULL)(((void*)545216999680ULL),((void*)545238950400ULL),((void*)545216455680ULL),((void*)548213100544ULL));
stats[943]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216319488ULL)(((void*)545221193984ULL),((void*)545216999680ULL));
stats[944]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233985536ULL)(((void*)545216455680ULL),((void*)545216999680ULL));
stats[945]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233981440ULL)(((void*)545216456192ULL),((void*)545216999680ULL));
stats[946]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545233977344ULL)(((void*)545222439168ULL),((void*)545216999680ULL),((void*)545221193984ULL),((void*)545216467968ULL),((void*)545930379264ULL));
stats[947]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233973248ULL)(((void*)545965506560ULL),((void*)545216999680ULL),((void*)545216455680ULL),((void*)545216468480ULL),((void*)545930379264ULL),((void*)545216456192ULL));
stats[948]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233960960ULL)(((void*)545216999680ULL),((void*)545222439168ULL),((void*)545965506560ULL));
stats[949]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233956864ULL)(((void*)545222439168ULL),((void*)545216999680ULL));
stats[950]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545257508864ULL),((void*)545222439168ULL),((void*)545216467968ULL));
stats[951]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000950;}
stats[952]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000951;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342819328ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000951;stats[0]++;stats[1]+=3;}
stats[953]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257771520ULL,786432UL))return 2000952;
stats[954]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545216999680ULL),((void*)545257771520ULL),((void*)545216467968ULL),((void*)548073799680ULL));
stats[955]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216467968ULL),((void*)545216999680ULL));
stats[956]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545216311296ULL)(((void*)545222439168ULL),((void*)545220407552ULL),((void*)545216999680ULL),((void*)545216467968ULL),((void*)545216461824ULL));
stats[957]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545220407552ULL),((void*)545222439168ULL));
stats[958]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545216999680ULL),((void*)545220407552ULL),((void*)545216458752ULL));
stats[959]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545257508864ULL),((void*)545216999680ULL),((void*)545216467968ULL));
stats[960]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000959;}
stats[961]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000960;}
{struct Submit submit={5,6000,0,6,0,0,18446743527342821376ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000960;stats[0]++;stats[1]+=6;}
stats[962]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,6291456UL))return 2000961;
stats[963]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545263997440ULL),((void*)545257705984ULL),((void*)545216467968ULL),((void*)548113334272ULL),((void*)545216421888ULL),((void*)545216455680ULL));
stats[964]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000963;}
stats[965]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545216421888ULL),((void*)545216455680ULL));
stats[966]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545216467968ULL),((void*)545216455680ULL));
stats[967]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545263997440ULL)[r];unsigned b=((const unsigned*)545263997440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000966;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342823424ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000966;stats[0]++;stats[1]+=3;}
stats[968]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545264259840ULL)[r];unsigned b=((const unsigned*)545264259840ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000967;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342825472ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000967;stats[0]++;stats[1]+=3;}
stats[969]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545264522240ULL)[r];unsigned b=((const unsigned*)545264522240ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000968;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342827520ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000968;stats[0]++;stats[1]+=3;}
stats[970]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257508864ULL,393216UL))return 2000969;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545257508864ULL),393216UL);
stats[971]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257902080ULL,393216UL))return 2000970;
stats[972]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258295296ULL,786432UL))return 2000971;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239539712ULL),((void*)545258295296ULL),786432UL);
stats[973]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545220407552ULL),((void*)545238753280ULL),((void*)545257902080ULL),((void*)545216455680ULL),((void*)545216421888ULL),((void*)548073816064ULL));
stats[974]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545216999680ULL),((void*)545239539712ULL),((void*)545216467968ULL),((void*)548073807872ULL));
stats[975]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545216307200ULL)(((void*)545216467968ULL),((void*)545220407552ULL),((void*)545216999680ULL));
stats[976]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216303104ULL)(((void*)545223225600ULL),((void*)545222439168ULL),((void*)545220407552ULL),((void*)545216999680ULL),((void*)545216467968ULL),((void*)545216464896ULL));
stats[977]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545222439168ULL),((void*)545223225600ULL));
stats[978]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545222439168ULL),((void*)545216455680ULL));
stats[979]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000978;}
stats[980]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000979;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342829568ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000979;stats[0]++;stats[1]+=3;}
stats[981]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,131072UL))return 2000980;
stats[982]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545216472320ULL),((void*)545257705984ULL),((void*)545216455680ULL),((void*)548073795584ULL));
stats[983]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545222439168ULL),((void*)545216472320ULL),((void*)545218441472ULL),((void*)545216422144ULL));
stats[984]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545257508864ULL),((void*)545222439168ULL),((void*)545216421888ULL));
stats[985]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000984;}
stats[986]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000985;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342831616ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000985;stats[0]++;stats[1]+=3;}
stats[987]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257574912ULL,786432UL))return 2000986;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238819328ULL),((void*)545257574912ULL),786432UL);
stats[988]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545222439168ULL),((void*)545238819328ULL),((void*)545216421888ULL),((void*)548073787392ULL));
stats[989]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216421888ULL),((void*)545222439168ULL));
stats[990]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216299008ULL)(((void*)545220407552ULL),((void*)545223225600ULL),((void*)545222439168ULL),((void*)545216421888ULL),((void*)545216469248ULL),((void*)545216468992ULL));
stats[991]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545216999680ULL),((void*)545220407552ULL),((void*)545216439040ULL));
stats[992]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216421888ULL));
stats[993]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216422144ULL));
stats[994]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545216999680ULL),((void*)545216439040ULL));
stats[995]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000994;}
stats[996]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000995;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204019712ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000995;stats[0]++;stats[1]+=3;}
stats[997]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,1310720UL))return 2000996;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238950400ULL),((void*)545257705984ULL),1310720UL);
stats[998]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233993728ULL)(((void*)545216999680ULL),((void*)545238950400ULL),((void*)545216439040ULL),((void*)548212772864ULL));
stats[999]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216319488ULL)(((void*)545221193984ULL),((void*)545216999680ULL));
stats[1000]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233985536ULL)(((void*)545216439040ULL),((void*)545216999680ULL));
stats[1001]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233981440ULL)(((void*)545216439552ULL),((void*)545216999680ULL));
stats[1002]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545233977344ULL)(((void*)545222439168ULL),((void*)545216999680ULL),((void*)545221193984ULL),((void*)545216451328ULL),((void*)545930379264ULL));
stats[1003]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233973248ULL)(((void*)545964982272ULL),((void*)545216999680ULL),((void*)545216439040ULL),((void*)545216451840ULL),((void*)545930379264ULL),((void*)545216439552ULL));
stats[1004]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233960960ULL)(((void*)545216999680ULL),((void*)545222439168ULL),((void*)545964982272ULL));
stats[1005]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233956864ULL)(((void*)545222439168ULL),((void*)545216999680ULL));
stats[1006]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545257508864ULL),((void*)545222439168ULL),((void*)545216451328ULL));
stats[1007]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001006;}
stats[1008]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001007;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204021760ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001007;stats[0]++;stats[1]+=3;}
stats[1009]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257771520ULL,786432UL))return 2001008;
stats[1010]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545216999680ULL),((void*)545257771520ULL),((void*)545216451328ULL),((void*)548073762816ULL));
stats[1011]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216451328ULL),((void*)545216999680ULL));
stats[1012]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545216311296ULL)(((void*)545217786112ULL),((void*)545220407552ULL),((void*)545216999680ULL),((void*)545216451328ULL),((void*)545216445184ULL));
stats[1013]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545216999680ULL),((void*)545217786112ULL));
stats[1014]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545220407552ULL),((void*)545216999680ULL),((void*)545216442112ULL));
stats[1015]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216451328ULL));
stats[1016]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001015;}
stats[1017]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001016;}
{struct Submit submit={5,6000,0,6,0,0,18446743524204023808ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001016;stats[0]++;stats[1]+=6;}
stats[1018]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,6291456UL))return 2001017;
stats[1019]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545263997440ULL),((void*)545257705984ULL),((void*)545216451328ULL),((void*)548113285120ULL),((void*)545216421888ULL),((void*)545216439040ULL));
stats[1020]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001019;}
stats[1021]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545216421888ULL),((void*)545216439040ULL));
stats[1022]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545216451328ULL),((void*)545216439040ULL));
stats[1023]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545263997440ULL)[r];unsigned b=((const unsigned*)545263997440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001022;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204025856ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001022;stats[0]++;stats[1]+=3;}
stats[1024]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545264259840ULL)[r];unsigned b=((const unsigned*)545264259840ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001023;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204027904ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001023;stats[0]++;stats[1]+=3;}
stats[1025]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545264522240ULL)[r];unsigned b=((const unsigned*)545264522240ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001024;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204029952ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001024;stats[0]++;stats[1]+=3;}
stats[1026]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257508864ULL,393216UL))return 2001025;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545257508864ULL),393216UL);
stats[1027]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257902080ULL,393216UL))return 2001026;
stats[1028]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258295296ULL,786432UL))return 2001027;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239539712ULL),((void*)545258295296ULL),786432UL);
stats[1029]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545216999680ULL),((void*)545238753280ULL),((void*)545257902080ULL),((void*)545216439040ULL),((void*)545216421888ULL),((void*)548073779200ULL));
stats[1030]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220407552ULL),((void*)545239539712ULL),((void*)545216451328ULL),((void*)548073771008ULL));
stats[1031]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545216307200ULL)(((void*)545216451328ULL),((void*)545216999680ULL),((void*)545220407552ULL));
stats[1032]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216303104ULL)(((void*)545222439168ULL),((void*)545217786112ULL),((void*)545216999680ULL),((void*)545220407552ULL),((void*)545216451328ULL),((void*)545216448256ULL));
stats[1033]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545220407552ULL),((void*)545222439168ULL));
stats[1034]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216439040ULL));
stats[1035]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001034;}
stats[1036]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001035;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204032000ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001035;stats[0]++;stats[1]+=3;}
stats[1037]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,131072UL))return 2001036;
stats[1038]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545216455680ULL),((void*)545257705984ULL),((void*)545216439040ULL),((void*)548073758720ULL));
stats[1039]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545220407552ULL),((void*)545216455680ULL),((void*)545218572544ULL),((void*)545216422144ULL));
stats[1040]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216421888ULL));
stats[1041]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001040;}
stats[1042]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001041;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204034048ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001041;stats[0]++;stats[1]+=3;}
stats[1043]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257574912ULL,786432UL))return 2001042;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238819328ULL),((void*)545257574912ULL),786432UL);
stats[1044]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220407552ULL),((void*)545238819328ULL),((void*)545216421888ULL),((void*)548073750528ULL));
stats[1045]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216421888ULL),((void*)545220407552ULL));
stats[1046]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216299008ULL)(((void*)545216999680ULL),((void*)545222439168ULL),((void*)545220407552ULL),((void*)545216421888ULL),((void*)545216452608ULL),((void*)545216452352ULL));
stats[1047]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545220407552ULL),((void*)545216999680ULL),((void*)545216422400ULL));
stats[1048]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216421888ULL));
stats[1049]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216422144ULL));
stats[1050]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216422400ULL));
stats[1051]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001050;}
stats[1052]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001051;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204036096ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001051;stats[0]++;stats[1]+=3;}
stats[1053]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,1310720UL))return 2001052;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238950400ULL),((void*)545257705984ULL),1310720UL);
stats[1054]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233993728ULL)(((void*)545222439168ULL),((void*)545238950400ULL),((void*)545216422400ULL),((void*)548212760576ULL));
stats[1055]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216319488ULL)(((void*)545216439040ULL),((void*)545222439168ULL));
stats[1056]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233985536ULL)(((void*)545216422400ULL),((void*)545222439168ULL));
stats[1057]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233981440ULL)(((void*)545216422912ULL),((void*)545222439168ULL));
stats[1058]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545233977344ULL)(((void*)545223749888ULL),((void*)545222439168ULL),((void*)545216439040ULL),((void*)545216434688ULL),((void*)545930379264ULL));
stats[1059]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233973248ULL)(((void*)545963409408ULL),((void*)545222439168ULL),((void*)545216422400ULL),((void*)545216435200ULL),((void*)545930379264ULL),((void*)545216422912ULL));
stats[1060]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233960960ULL)(((void*)545222439168ULL),((void*)545223749888ULL),((void*)545963409408ULL));
stats[1061]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233956864ULL)(((void*)545223487744ULL),((void*)545222439168ULL));
stats[1062]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545257508864ULL),((void*)545223487744ULL),((void*)545216434688ULL));
stats[1063]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001062;}
stats[1064]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001063;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204038144ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001063;stats[0]++;stats[1]+=3;}
stats[1065]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257771520ULL,786432UL))return 2001064;
stats[1066]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220407552ULL),((void*)545257771520ULL),((void*)545216434688ULL),((void*)548073725952ULL));
stats[1067]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216434688ULL),((void*)545220407552ULL));
stats[1068]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545216311296ULL)(((void*)545217786112ULL),((void*)545216999680ULL),((void*)545220407552ULL),((void*)545216434688ULL),((void*)545216428544ULL));
stats[1069]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545216999680ULL),((void*)545217786112ULL));
stats[1070]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545220407552ULL),((void*)545216999680ULL),((void*)545216425472ULL));
stats[1071]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216434688ULL));
stats[1072]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001071;}
stats[1073]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001072;}
{struct Submit submit={5,6000,0,6,0,0,18446743524204040192ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001072;stats[0]++;stats[1]+=6;}
stats[1074]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,6291456UL))return 2001073;
stats[1075]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545263997440ULL),((void*)545257705984ULL),((void*)545216434688ULL),((void*)548113235968ULL),((void*)545216421888ULL),((void*)545216422400ULL));
stats[1076]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001075;}
stats[1077]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545216421888ULL),((void*)545216422400ULL));
stats[1078]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545216434688ULL),((void*)545216422400ULL));
stats[1079]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545263997440ULL)[r];unsigned b=((const unsigned*)545263997440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001078;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204042240ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001078;stats[0]++;stats[1]+=3;}
stats[1080]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545264259840ULL)[r];unsigned b=((const unsigned*)545264259840ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001079;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204044288ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001079;stats[0]++;stats[1]+=3;}
stats[1081]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545264522240ULL)[r];unsigned b=((const unsigned*)545264522240ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001080;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204046336ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001080;stats[0]++;stats[1]+=3;}
stats[1082]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257508864ULL,393216UL))return 2001081;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545257508864ULL),393216UL);
stats[1083]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257902080ULL,393216UL))return 2001082;
stats[1084]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258295296ULL,786432UL))return 2001083;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239539712ULL),((void*)545258295296ULL),786432UL);
stats[1085]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545216999680ULL),((void*)545238753280ULL),((void*)545257902080ULL),((void*)545216422400ULL),((void*)545216421888ULL),((void*)548073742336ULL));
stats[1086]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220407552ULL),((void*)545239539712ULL),((void*)545216434688ULL),((void*)548073734144ULL));
stats[1087]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545216307200ULL)(((void*)545216434688ULL),((void*)545216999680ULL),((void*)545220407552ULL));
stats[1088]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216303104ULL)(((void*)545222439168ULL),((void*)545217786112ULL),((void*)545216999680ULL),((void*)545220407552ULL),((void*)545216434688ULL),((void*)545216431616ULL));
stats[1089]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545220407552ULL),((void*)545222439168ULL));
stats[1090]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216422400ULL));
stats[1091]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001090;}
stats[1092]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001091;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204048384ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001091;stats[0]++;stats[1]+=3;}
stats[1093]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,131072UL))return 2001092;
stats[1094]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545216439040ULL),((void*)545257705984ULL),((void*)545216422400ULL),((void*)548073721856ULL));
stats[1095]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545220407552ULL),((void*)545216439040ULL),((void*)545218703616ULL),((void*)545216422144ULL));
stats[1096]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216421888ULL));
stats[1097]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001096;}
stats[1098]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001097;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204050432ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001097;stats[0]++;stats[1]+=3;}
stats[1099]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257574912ULL,786432UL))return 2001098;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238819328ULL),((void*)545257574912ULL),786432UL);
stats[1100]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220407552ULL),((void*)545238819328ULL),((void*)545216421888ULL),((void*)548073713664ULL));
stats[1101]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216421888ULL),((void*)545220407552ULL));
stats[1102]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216299008ULL)(((void*)545216999680ULL),((void*)545222439168ULL),((void*)545220407552ULL),((void*)545216421888ULL),((void*)545216435968ULL),((void*)545216435712ULL));
stats[1103]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545220407552ULL),((void*)545216999680ULL),((void*)545216657408ULL));
stats[1104]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545221193984ULL));
stats[1105]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545221194240ULL));
stats[1106]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545221194496ULL));
stats[1107]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001106;}
stats[1108]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001107;}
{struct Submit submit={5,6000,0,3,0,0,18446743525374394368ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001107;stats[0]++;stats[1]+=3;}
stats[1109]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,2621440UL))return 2001108;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238950400ULL),((void*)545257705984ULL),2621440UL);
stats[1110]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233596416ULL)(((void*)545222439168ULL),((void*)545238950400ULL),((void*)545221194496ULL),((void*)548208357376ULL));
stats[1111]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216294912ULL)(((void*)545221194496ULL),((void*)545222439168ULL));
stats[1112]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233588224ULL)(((void*)545221198592ULL),((void*)545222439168ULL));
stats[1113]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233584128ULL)(((void*)545221199104ULL),((void*)545222439168ULL));
stats[1114]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545233580032ULL)(((void*)545225060608ULL),((void*)545222439168ULL),((void*)545221194496ULL),((void*)545216669696ULL),((void*)545546043392ULL));
stats[1115]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233575936ULL)(((void*)545962360832ULL),((void*)545222439168ULL),((void*)545221198592ULL),((void*)545216670720ULL),((void*)545546043392ULL),((void*)545221199104ULL));
stats[1116]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233563648ULL)(((void*)545222439168ULL),((void*)545225060608ULL),((void*)545962360832ULL));
stats[1117]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233559552ULL)(((void*)545217786112ULL),((void*)545222439168ULL));
stats[1118]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233555456ULL)(((void*)545224536320ULL),((void*)545222439168ULL));
stats[1119]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545257508864ULL),((void*)545217786112ULL),((void*)545216669696ULL));
stats[1120]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545257771264ULL),((void*)545224536320ULL),((void*)545216669952ULL));
stats[1121]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001120;}
stats[1122]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,262400ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001121;}
stats[1123]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001122;}
{struct Submit submit={5,6000,0,3,0,0,18446743525374396416ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001122;stats[0]++;stats[1]+=3;}
stats[1124]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545257771264ULL)[r];unsigned b=((const unsigned*)545257771264ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001123;}
{struct Submit submit={5,6000,0,3,0,0,18446743525374398464ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001123;stats[0]++;stats[1]+=3;}
stats[1125]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258033664ULL,393216UL))return 2001124;
stats[1126]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258426880ULL,393216UL))return 2001125;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545258426880ULL),393216UL);
stats[1127]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545220407552ULL),((void*)545258033664ULL),((void*)545238753280ULL),((void*)545216669696ULL),((void*)545216669952ULL),((void*)548073689088ULL));
stats[1128]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216669696ULL),((void*)545220407552ULL));
stats[1129]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545216311296ULL)(((void*)545217786112ULL),((void*)545216999680ULL),((void*)545220407552ULL),((void*)545216669696ULL),((void*)545216663552ULL));
stats[1130]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545216999680ULL),((void*)545217786112ULL));
stats[1131]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545220407552ULL),((void*)545216999680ULL),((void*)545216660480ULL));
stats[1132]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216669696ULL));
stats[1133]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001132;}
stats[1134]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001133;}
{struct Submit submit={5,6000,0,6,0,0,18446743525374400512ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001133;stats[0]++;stats[1]+=6;}
stats[1135]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,6291456UL))return 2001134;
stats[1136]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233895424ULL)(((void*)545263997440ULL),((void*)545257705984ULL),((void*)545216669696ULL),((void*)548113186816ULL),((void*)545221193984ULL),((void*)545216670208ULL));
stats[1137]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,6488576ULL,787456ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001136;}
stats[1138]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233891328ULL)(((void*)545216671232ULL),((void*)545216670208ULL));
stats[1139]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233887232ULL)(((void*)545216669696ULL),((void*)545216670208ULL));
stats[1140]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545263997440ULL)[r];unsigned b=((const unsigned*)545263997440ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001139;}
{struct Submit submit={5,6000,0,3,0,0,18446743525374402560ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001139;stats[0]++;stats[1]+=3;}
stats[1141]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545264259840ULL)[r];unsigned b=((const unsigned*)545264259840ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001140;}
{struct Submit submit={5,6000,0,3,0,0,18446743525374404608ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001140;stats[0]++;stats[1]+=3;}
stats[1142]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545264522240ULL)[r];unsigned b=((const unsigned*)545264522240ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001141;}
{struct Submit submit={5,6000,0,3,0,0,18446743525374406656ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001141;stats[0]++;stats[1]+=3;}
stats[1143]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257508864ULL,393216UL))return 2001142;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545257508864ULL),393216UL);
stats[1144]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257902080ULL,393216UL))return 2001143;
stats[1145]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258295296ULL,786432UL))return 2001144;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239539712ULL),((void*)545258295296ULL),786432UL);
stats[1146]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545216999680ULL),((void*)545238753280ULL),((void*)545257902080ULL),((void*)545216670208ULL),((void*)545216671232ULL),((void*)548073705472ULL));
stats[1147]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220407552ULL),((void*)545239539712ULL),((void*)545216669696ULL),((void*)548073697280ULL));
stats[1148]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545216307200ULL)(((void*)545216669696ULL),((void*)545216999680ULL),((void*)545220407552ULL));
stats[1149]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216303104ULL)(((void*)545222439168ULL),((void*)545217786112ULL),((void*)545216999680ULL),((void*)545220407552ULL),((void*)545216669696ULL),((void*)545216666624ULL));
stats[1150]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545220407552ULL),((void*)545222439168ULL));
stats[1151]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545221194496ULL));
stats[1152]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001151;}
stats[1153]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001152;}
{struct Submit submit={5,6000,0,3,0,0,18446743525374408704ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001152;stats[0]++;stats[1]+=3;}
stats[1154]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,131072UL))return 2001153;
stats[1155]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545216421888ULL),((void*)545257705984ULL),((void*)545221194496ULL),((void*)548073684992ULL));
stats[1156]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545220407552ULL),((void*)545216421888ULL),((void*)545218834688ULL),((void*)545221194240ULL));
stats[1157]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216421888ULL));
stats[1158]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001157;}
stats[1159]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001158;}
{struct Submit submit={5,6000,0,3,0,0,18446743525374410752ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001158;stats[0]++;stats[1]+=3;}
stats[1160]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257574912ULL,786432UL))return 2001159;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238819328ULL),((void*)545257574912ULL),786432UL);
stats[1161]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220407552ULL),((void*)545238819328ULL),((void*)545216421888ULL),((void*)548073676800ULL));
stats[1162]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545221193984ULL),((void*)545220407552ULL));
stats[1163]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216299008ULL)(((void*)545216999680ULL),((void*)545222439168ULL),((void*)545220407552ULL),((void*)545221193984ULL),((void*)545216672000ULL),((void*)545216671744ULL));
stats[1164]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545220407552ULL),((void*)545216999680ULL),((void*)545216983552ULL));
stats[1165]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216983552ULL));
stats[1166]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216983808ULL));
stats[1167]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216984064ULL));
stats[1168]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001167;}
stats[1169]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001168;}
{struct Submit submit={5,6000,0,3,0,0,18446743525374412800ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001168;stats[0]++;stats[1]+=3;}
stats[1170]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,1048576UL))return 2001169;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238950400ULL),((void*)545257705984ULL),1048576UL);
stats[1171]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545217786112ULL),((void*)545238950400ULL),((void*)545216984064ULL),((void*)548073631744ULL));
stats[1172]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216290816ULL)(((void*)545218834688ULL),((void*)545217786112ULL));
stats[1173]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545232748544ULL)(((void*)545222439168ULL),((void*)545217786112ULL),((void*)545218834688ULL),((void*)545216995840ULL),((void*)545930379264ULL));
stats[1174]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233960960ULL)(((void*)545217786112ULL),((void*)545222439168ULL),((void*)545963409408ULL));
stats[1175]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233956864ULL)(((void*)545222439168ULL),((void*)545217786112ULL));
stats[1176]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545257508864ULL),((void*)545222439168ULL),((void*)545216995840ULL));
stats[1177]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001176;}
stats[1178]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001177;}
{struct Submit submit={5,6000,0,3,0,0,18446743525374414848ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001177;stats[0]++;stats[1]+=3;}
stats[1179]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257771520ULL,786432UL))return 2001178;
stats[1180]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220407552ULL),((void*)545257771520ULL),((void*)545216995840ULL),((void*)548073607168ULL));
stats[1181]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216995840ULL),((void*)545220407552ULL));
stats[1182]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545216311296ULL)(((void*)545217786112ULL),((void*)545216999680ULL),((void*)545220407552ULL),((void*)545216995840ULL),((void*)545216989696ULL));
stats[1183]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545216999680ULL),((void*)545217786112ULL));
stats[1184]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545220407552ULL),((void*)545216999680ULL),((void*)545216986624ULL));
stats[1185]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216995840ULL));
stats[1186]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001185;}
stats[1187]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001186;}
{struct Submit submit={5,6000,0,6,0,0,18446743525374416896ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001186;stats[0]++;stats[1]+=6;}
stats[1188]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001187;}
{struct Submit submit={5,6000,0,6,0,0,18446743525374418944ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001187;stats[0]++;stats[1]+=6;}
stats[1189]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,6291456UL))return 2001188;
stats[1190]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545263997440ULL,6291456UL))return 2001189;
stats[1191]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545270288896ULL),((void*)545257705984ULL),((void*)545263997440ULL),((void*)545216995840ULL),((void*)548113088512ULL),((void*)545216983552ULL),((void*)545216984064ULL));
stats[1192]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001191;}
stats[1193]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545216983552ULL),((void*)545216984064ULL));
stats[1194]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545216995840ULL),((void*)545216984064ULL));
stats[1195]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545216996096ULL),((void*)545216984064ULL));
stats[1196]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545216985600ULL),((void*)545216984064ULL));
stats[1197]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545216985856ULL),((void*)545216984064ULL));
stats[1198]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270288896ULL)[r];unsigned b=((const unsigned*)545270288896ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001197;}
{struct Submit submit={5,6000,0,3,0,0,18446743525374420992ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001197;stats[0]++;stats[1]+=3;}
stats[1199]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270551296ULL)[r];unsigned b=((const unsigned*)545270551296ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001198;}
{struct Submit submit={5,6000,0,3,0,0,18446743525374423040ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001198;stats[0]++;stats[1]+=3;}
stats[1200]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270813696ULL)[r];unsigned b=((const unsigned*)545270813696ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001199;}
{struct Submit submit={5,6000,0,3,0,0,18446743525374425088ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001199;stats[0]++;stats[1]+=3;}
stats[1201]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271076096ULL)[r];unsigned b=((const unsigned*)545271076096ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001200;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100683264ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001200;stats[0]++;stats[1]+=3;}
stats[1202]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271338496ULL)[r];unsigned b=((const unsigned*)545271338496ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001201;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100685312ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001201;stats[0]++;stats[1]+=3;}
stats[1203]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271600896ULL)[r];unsigned b=((const unsigned*)545271600896ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001202;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100687360ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001202;stats[0]++;stats[1]+=3;}
stats[1204]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257508864ULL,393216UL))return 2001203;
stats[1205]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257902080ULL,393216UL))return 2001204;
stats[1206]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258295296ULL,393216UL))return 2001205;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239539712ULL),((void*)545258295296ULL),393216UL);
stats[1207]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258688512ULL,393216UL))return 2001206;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239932928ULL),((void*)545258688512ULL),393216UL);
stats[1208]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545259081728ULL,393216UL))return 2001207;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545240326144ULL),((void*)545259081728ULL),393216UL);
stats[1209]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545259474944ULL,393216UL))return 2001208;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545240719360ULL),((void*)545259474944ULL),393216UL);
stats[1210]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545216999680ULL),((void*)545257508864ULL),((void*)545257902080ULL),((void*)545216984064ULL),((void*)545216983552ULL),((void*)548073664512ULL));
stats[1211]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545220407552ULL),((void*)545239539712ULL),((void*)545239932928ULL),((void*)545216995840ULL),((void*)545216996096ULL),((void*)548073652224ULL));
stats[1212]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545222439168ULL),((void*)545240326144ULL),((void*)545240719360ULL),((void*)545216985600ULL),((void*)545216985856ULL),((void*)548073639936ULL));
stats[1213]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545216286720ULL)(((void*)545216995840ULL),((void*)545216999680ULL),((void*)545220407552ULL),((void*)545222439168ULL));
stats[1214]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545216278528ULL)(((void*)545223225600ULL),((void*)545217786112ULL),((void*)545216999680ULL),((void*)545220407552ULL),((void*)545222439168ULL),((void*)545216995840ULL),((void*)545216992768ULL));
stats[1215]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545222439168ULL),((void*)545223225600ULL));
stats[1216]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545222439168ULL),((void*)545216984064ULL));
stats[1217]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001216;}
stats[1218]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001217;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100689408ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001217;stats[0]++;stats[1]+=3;}
stats[1219]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,131072UL))return 2001218;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545257705984ULL),131072UL);
stats[1220]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545216421888ULL),((void*)545238753280ULL),((void*)545216984064ULL),((void*)548073619456ULL));
stats[1221]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545222439168ULL),((void*)545216421888ULL),((void*)545218965760ULL),((void*)545216983808ULL));
stats[1222]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545257508864ULL),((void*)545222439168ULL),((void*)545216983552ULL));
stats[1223]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001222;}
stats[1224]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001223;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100691456ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001223;stats[0]++;stats[1]+=3;}
stats[1225]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257574912ULL,786432UL))return 2001224;
stats[1226]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545222439168ULL),((void*)545257574912ULL),((void*)545216983552ULL),((void*)548073598976ULL));
stats[1227]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216983552ULL),((void*)545222439168ULL));
stats[1228]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216299008ULL)(((void*)545220407552ULL),((void*)545223225600ULL),((void*)545222439168ULL),((void*)545216983552ULL),((void*)545216996608ULL),((void*)545216996352ULL));
stats[1229]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545216983552ULL),((void*)545220407552ULL),((void*)545216967424ULL));
stats[1230]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216967424ULL));
stats[1231]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216967680ULL));
stats[1232]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545216983552ULL),((void*)545216967936ULL));
stats[1233]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001232;}
stats[1234]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001233;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100693504ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001233;stats[0]++;stats[1]+=3;}
stats[1235]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,1048576UL))return 2001234;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238950400ULL),((void*)545257705984ULL),1048576UL);
stats[1236]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545216983552ULL),((void*)545238950400ULL),((void*)545216967936ULL),((void*)548073566208ULL));
stats[1237]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216290816ULL)(((void*)545221193984ULL),((void*)545216983552ULL));
stats[1238]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545232748544ULL)(((void*)545218032128ULL),((void*)545216983552ULL),((void*)545221193984ULL),((void*)545216979712ULL),((void*)545930379264ULL));
stats[1239]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233960960ULL)(((void*)545216983552ULL),((void*)545218032128ULL),((void*)545963409408ULL));
stats[1240]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233956864ULL)(((void*)545218032128ULL),((void*)545216983552ULL));
stats[1241]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545257508864ULL),((void*)545218032128ULL),((void*)545216979712ULL));
stats[1242]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001241;}
stats[1243]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001242;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100695552ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001242;stats[0]++;stats[1]+=3;}
stats[1244]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257771520ULL,786432UL))return 2001243;
stats[1245]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545216983552ULL),((void*)545257771520ULL),((void*)545216979712ULL),((void*)548073558016ULL));
stats[1246]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216979712ULL),((void*)545216983552ULL));
stats[1247]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545216311296ULL)(((void*)545217769984ULL),((void*)545220407552ULL),((void*)545216983552ULL),((void*)545216979712ULL),((void*)545216973568ULL));
stats[1248]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545216983552ULL),((void*)545217769984ULL));
stats[1249]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545220407552ULL),((void*)545216983552ULL),((void*)545216970496ULL));
stats[1250]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216979712ULL));
stats[1251]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001250;}
stats[1252]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001251;}
{struct Submit submit={5,6000,0,6,0,0,18446743525100697600ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001251;stats[0]++;stats[1]+=6;}
stats[1253]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001252;}
{struct Submit submit={5,6000,0,6,0,0,18446743525100699648ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001252;stats[0]++;stats[1]+=6;}
stats[1254]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,6291456UL))return 2001253;
stats[1255]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545263997440ULL,6291456UL))return 2001254;
stats[1256]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545270288896ULL),((void*)545257705984ULL),((void*)545263997440ULL),((void*)545216979712ULL),((void*)548112990208ULL),((void*)545216967424ULL),((void*)545216967936ULL));
stats[1257]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001256;}
stats[1258]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545216967424ULL),((void*)545216967936ULL));
stats[1259]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545216979712ULL),((void*)545216967936ULL));
stats[1260]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545216979968ULL),((void*)545216967936ULL));
stats[1261]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545216969472ULL),((void*)545216967936ULL));
stats[1262]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545216969728ULL),((void*)545216967936ULL));
stats[1263]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270288896ULL)[r];unsigned b=((const unsigned*)545270288896ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001262;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100701696ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001262;stats[0]++;stats[1]+=3;}
stats[1264]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270551296ULL)[r];unsigned b=((const unsigned*)545270551296ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001263;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100703744ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001263;stats[0]++;stats[1]+=3;}
stats[1265]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270813696ULL)[r];unsigned b=((const unsigned*)545270813696ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001264;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100705792ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001264;stats[0]++;stats[1]+=3;}
stats[1266]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271076096ULL)[r];unsigned b=((const unsigned*)545271076096ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001265;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100707840ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001265;stats[0]++;stats[1]+=3;}
stats[1267]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271338496ULL)[r];unsigned b=((const unsigned*)545271338496ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001266;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100709888ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001266;stats[0]++;stats[1]+=3;}
stats[1268]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271600896ULL)[r];unsigned b=((const unsigned*)545271600896ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001267;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100711936ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001267;stats[0]++;stats[1]+=3;}
stats[1269]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257508864ULL,393216UL))return 2001268;
stats[1270]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257902080ULL,393216UL))return 2001269;
stats[1271]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258295296ULL,393216UL))return 2001270;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239539712ULL),((void*)545258295296ULL),393216UL);
stats[1272]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258688512ULL,393216UL))return 2001271;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239932928ULL),((void*)545258688512ULL),393216UL);
stats[1273]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545259081728ULL,393216UL))return 2001272;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545240326144ULL),((void*)545259081728ULL),393216UL);
stats[1274]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545259474944ULL,393216UL))return 2001273;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545240719360ULL),((void*)545259474944ULL),393216UL);
stats[1275]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545216983552ULL),((void*)545257508864ULL),((void*)545257902080ULL),((void*)545216967936ULL),((void*)545216967424ULL),((void*)548073590784ULL));
stats[1276]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545220407552ULL),((void*)545239539712ULL),((void*)545239932928ULL),((void*)545216979712ULL),((void*)545216979968ULL),((void*)548073582592ULL));
stats[1277]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545222439168ULL),((void*)545240326144ULL),((void*)545240719360ULL),((void*)545216969472ULL),((void*)545216969728ULL),((void*)548073574400ULL));
stats[1278]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545216286720ULL)(((void*)545216979712ULL),((void*)545216983552ULL),((void*)545220407552ULL),((void*)545222439168ULL));
stats[1279]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545216278528ULL)(((void*)545223225600ULL),((void*)545217769984ULL),((void*)545216983552ULL),((void*)545220407552ULL),((void*)545222439168ULL),((void*)545216979712ULL),((void*)545216976640ULL));
stats[1280]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545222439168ULL),((void*)545223225600ULL));
stats[1281]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545222439168ULL),((void*)545216967936ULL));
stats[1282]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001281;}
stats[1283]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001282;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100713984ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001282;stats[0]++;stats[1]+=3;}
stats[1284]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,131072UL))return 2001283;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545257705984ULL),131072UL);
stats[1285]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545216421888ULL),((void*)545238753280ULL),((void*)545216967936ULL),((void*)548073553920ULL));
stats[1286]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545222439168ULL),((void*)545216421888ULL),((void*)545219096832ULL),((void*)545216967680ULL));
stats[1287]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545257508864ULL),((void*)545222439168ULL),((void*)545216967424ULL));
stats[1288]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001287;}
stats[1289]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001288;}
{struct Submit submit={5,6000,0,3,0,0,18446743525985157120ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001288;stats[0]++;stats[1]+=3;}
stats[1290]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257574912ULL,786432UL))return 2001289;
stats[1291]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545222439168ULL),((void*)545257574912ULL),((void*)545216967424ULL),((void*)548073545728ULL));
stats[1292]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216967424ULL),((void*)545222439168ULL));
stats[1293]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216299008ULL)(((void*)545220407552ULL),((void*)545223225600ULL),((void*)545222439168ULL),((void*)545216967424ULL),((void*)545216980480ULL),((void*)545216980224ULL));
stats[1294]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545216967424ULL),((void*)545220407552ULL),((void*)545216951296ULL));
stats[1295]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216951296ULL));
stats[1296]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216951552ULL));
stats[1297]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545216967424ULL),((void*)545216951808ULL));
stats[1298]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001297;}
stats[1299]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001298;}
{struct Submit submit={5,6000,0,3,0,0,18446743525985159168ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001298;stats[0]++;stats[1]+=3;}
stats[1300]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,1048576UL))return 2001299;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238950400ULL),((void*)545257705984ULL),1048576UL);
stats[1301]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545216967424ULL),((void*)545238950400ULL),((void*)545216951808ULL),((void*)548073512960ULL));
stats[1302]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216290816ULL)(((void*)545221193984ULL),((void*)545216967424ULL));
stats[1303]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545232748544ULL)(((void*)545218016000ULL),((void*)545216967424ULL),((void*)545221193984ULL),((void*)545216963584ULL),((void*)545930379264ULL));
stats[1304]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233960960ULL)(((void*)545216967424ULL),((void*)545218016000ULL),((void*)545963409408ULL));
stats[1305]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233956864ULL)(((void*)545218016000ULL),((void*)545216967424ULL));
stats[1306]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545257508864ULL),((void*)545218016000ULL),((void*)545216963584ULL));
stats[1307]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001306;}
stats[1308]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001307;}
{struct Submit submit={5,6000,0,3,0,0,18446743525985161216ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001307;stats[0]++;stats[1]+=3;}
stats[1309]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257771520ULL,786432UL))return 2001308;
stats[1310]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545216967424ULL),((void*)545257771520ULL),((void*)545216963584ULL),((void*)548073504768ULL));
stats[1311]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216963584ULL),((void*)545216967424ULL));
stats[1312]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545216311296ULL)(((void*)545217753856ULL),((void*)545220407552ULL),((void*)545216967424ULL),((void*)545216963584ULL),((void*)545216957440ULL));
stats[1313]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545216967424ULL),((void*)545217753856ULL));
stats[1314]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545220407552ULL),((void*)545216967424ULL),((void*)545216954368ULL));
stats[1315]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216963584ULL));
stats[1316]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001315;}
stats[1317]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001316;}
{struct Submit submit={5,6000,0,6,0,0,18446743525985163264ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001316;stats[0]++;stats[1]+=6;}
stats[1318]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001317;}
{struct Submit submit={5,6000,0,6,0,0,18446743525985165312ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001317;stats[0]++;stats[1]+=6;}
stats[1319]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,6291456UL))return 2001318;
stats[1320]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545263997440ULL,6291456UL))return 2001319;
stats[1321]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545270288896ULL),((void*)545257705984ULL),((void*)545263997440ULL),((void*)545216963584ULL),((void*)548112891904ULL),((void*)545216951296ULL),((void*)545216951808ULL));
stats[1322]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001321;}
stats[1323]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545216951296ULL),((void*)545216951808ULL));
stats[1324]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545216963584ULL),((void*)545216951808ULL));
stats[1325]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545216963840ULL),((void*)545216951808ULL));
stats[1326]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545216953344ULL),((void*)545216951808ULL));
stats[1327]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545216953600ULL),((void*)545216951808ULL));
stats[1328]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270288896ULL)[r];unsigned b=((const unsigned*)545270288896ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001327;}
{struct Submit submit={5,6000,0,3,0,0,18446743525985167360ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001327;stats[0]++;stats[1]+=3;}
stats[1329]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270551296ULL)[r];unsigned b=((const unsigned*)545270551296ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001328;}
{struct Submit submit={5,6000,0,3,0,0,18446743525985169408ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001328;stats[0]++;stats[1]+=3;}
stats[1330]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270813696ULL)[r];unsigned b=((const unsigned*)545270813696ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001329;}
{struct Submit submit={5,6000,0,3,0,0,18446743525985171456ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001329;stats[0]++;stats[1]+=3;}
stats[1331]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271076096ULL)[r];unsigned b=((const unsigned*)545271076096ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001330;}
{struct Submit submit={5,6000,0,3,0,0,18446743525985173504ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001330;stats[0]++;stats[1]+=3;}
stats[1332]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271338496ULL)[r];unsigned b=((const unsigned*)545271338496ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001331;}
{struct Submit submit={5,6000,0,3,0,0,18446743525985175552ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001331;stats[0]++;stats[1]+=3;}
stats[1333]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271600896ULL)[r];unsigned b=((const unsigned*)545271600896ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001332;}
{struct Submit submit={5,6000,0,3,0,0,18446743525985177600ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001332;stats[0]++;stats[1]+=3;}
stats[1334]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257508864ULL,393216UL))return 2001333;
stats[1335]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257902080ULL,393216UL))return 2001334;
stats[1336]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258295296ULL,393216UL))return 2001335;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239539712ULL),((void*)545258295296ULL),393216UL);
stats[1337]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258688512ULL,393216UL))return 2001336;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239932928ULL),((void*)545258688512ULL),393216UL);
stats[1338]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545259081728ULL,393216UL))return 2001337;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545240326144ULL),((void*)545259081728ULL),393216UL);
stats[1339]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545259474944ULL,393216UL))return 2001338;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545240719360ULL),((void*)545259474944ULL),393216UL);
stats[1340]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545216967424ULL),((void*)545257508864ULL),((void*)545257902080ULL),((void*)545216951808ULL),((void*)545216951296ULL),((void*)548073537536ULL));
stats[1341]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545220407552ULL),((void*)545239539712ULL),((void*)545239932928ULL),((void*)545216963584ULL),((void*)545216963840ULL),((void*)548073529344ULL));
stats[1342]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545222439168ULL),((void*)545240326144ULL),((void*)545240719360ULL),((void*)545216953344ULL),((void*)545216953600ULL),((void*)548073521152ULL));
stats[1343]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545216286720ULL)(((void*)545216963584ULL),((void*)545216967424ULL),((void*)545220407552ULL),((void*)545222439168ULL));
stats[1344]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545216278528ULL)(((void*)545223225600ULL),((void*)545217753856ULL),((void*)545216967424ULL),((void*)545220407552ULL),((void*)545222439168ULL),((void*)545216963584ULL),((void*)545216960512ULL));
stats[1345]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545222439168ULL),((void*)545223225600ULL));
stats[1346]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545222439168ULL),((void*)545216951808ULL));
stats[1347]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001346;}
stats[1348]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001347;}
{struct Submit submit={5,6000,0,3,0,0,18446743525985179648ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001347;stats[0]++;stats[1]+=3;}
stats[1349]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,131072UL))return 2001348;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545257705984ULL),131072UL);
stats[1350]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545216421888ULL),((void*)545238753280ULL),((void*)545216951808ULL),((void*)548073500672ULL));
stats[1351]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545222439168ULL),((void*)545216421888ULL),((void*)545219227904ULL),((void*)545216951552ULL));
stats[1352]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545257508864ULL),((void*)545222439168ULL),((void*)545216951296ULL));
stats[1353]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001352;}
stats[1354]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001353;}
{struct Submit submit={5,6000,0,3,0,0,18446743525985181696ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001353;stats[0]++;stats[1]+=3;}
stats[1355]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257574912ULL,786432UL))return 2001354;
stats[1356]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545222439168ULL),((void*)545257574912ULL),((void*)545216951296ULL),((void*)548073492480ULL));
stats[1357]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216951296ULL),((void*)545222439168ULL));
stats[1358]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216299008ULL)(((void*)545220407552ULL),((void*)545223225600ULL),((void*)545222439168ULL),((void*)545216951296ULL),((void*)545216964352ULL),((void*)545216964096ULL));
stats[1359]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545216951296ULL),((void*)545220407552ULL),((void*)545216935168ULL));
stats[1360]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216935168ULL));
stats[1361]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216935424ULL));
stats[1362]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545216951296ULL),((void*)545216935680ULL));
stats[1363]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001362;}
stats[1364]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001363;}
{struct Submit submit={5,6000,0,3,0,0,18446743525985183744ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001363;stats[0]++;stats[1]+=3;}
stats[1365]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,1048576UL))return 2001364;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238950400ULL),((void*)545257705984ULL),1048576UL);
stats[1366]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545216951296ULL),((void*)545238950400ULL),((void*)545216935680ULL),((void*)548073459712ULL));
stats[1367]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216290816ULL)(((void*)545221193984ULL),((void*)545216951296ULL));
stats[1368]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545232748544ULL)(((void*)545217999872ULL),((void*)545216951296ULL),((void*)545221193984ULL),((void*)545216947456ULL),((void*)545930379264ULL));
stats[1369]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233960960ULL)(((void*)545216951296ULL),((void*)545217999872ULL),((void*)545963409408ULL));
stats[1370]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233956864ULL)(((void*)545217999872ULL),((void*)545216951296ULL));
stats[1371]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545257508864ULL),((void*)545217999872ULL),((void*)545216947456ULL));
stats[1372]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001371;}
stats[1373]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001372;}
{struct Submit submit={5,6000,0,3,0,0,18446743525985185792ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001372;stats[0]++;stats[1]+=3;}
stats[1374]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257771520ULL,786432UL))return 2001373;
stats[1375]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545216951296ULL),((void*)545257771520ULL),((void*)545216947456ULL),((void*)548073451520ULL));
stats[1376]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216947456ULL),((void*)545216951296ULL));
stats[1377]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545216311296ULL)(((void*)545217737728ULL),((void*)545220407552ULL),((void*)545216951296ULL),((void*)545216947456ULL),((void*)545216941312ULL));
stats[1378]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545216951296ULL),((void*)545217737728ULL));
stats[1379]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545218524160ULL),((void*)545216951296ULL),((void*)545216938240ULL));
stats[1380]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545257508864ULL),((void*)545218524160ULL),((void*)545216947456ULL));
stats[1381]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001380;}
stats[1382]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001381;}
{struct Submit submit={5,6000,0,6,0,0,18446743525985187840ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001381;stats[0]++;stats[1]+=6;}
stats[1383]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001382;}
{struct Submit submit={5,6000,0,6,0,0,18446743525658460160ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001382;stats[0]++;stats[1]+=6;}
stats[1384]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,6291456UL))return 2001383;
stats[1385]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545263997440ULL,6291456UL))return 2001384;
stats[1386]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545270288896ULL),((void*)545257705984ULL),((void*)545263997440ULL),((void*)545216947456ULL),((void*)548111548416ULL),((void*)545216935168ULL),((void*)545216935680ULL));
stats[1387]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001386;}
stats[1388]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545216935168ULL),((void*)545216935680ULL));
stats[1389]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545216947456ULL),((void*)545216935680ULL));
stats[1390]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545216947712ULL),((void*)545216935680ULL));
stats[1391]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545216937216ULL),((void*)545216935680ULL));
stats[1392]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545216937472ULL),((void*)545216935680ULL));
stats[1393]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270288896ULL)[r];unsigned b=((const unsigned*)545270288896ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001392;}
{struct Submit submit={5,6000,0,3,0,0,18446743525658462208ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001392;stats[0]++;stats[1]+=3;}
stats[1394]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270551296ULL)[r];unsigned b=((const unsigned*)545270551296ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001393;}
{struct Submit submit={5,6000,0,3,0,0,18446743525658464256ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001393;stats[0]++;stats[1]+=3;}
stats[1395]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270813696ULL)[r];unsigned b=((const unsigned*)545270813696ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001394;}
{struct Submit submit={5,6000,0,3,0,0,18446743525658466304ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001394;stats[0]++;stats[1]+=3;}
stats[1396]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271076096ULL)[r];unsigned b=((const unsigned*)545271076096ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001395;}
{struct Submit submit={5,6000,0,3,0,0,18446743525658468352ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001395;stats[0]++;stats[1]+=3;}
stats[1397]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271338496ULL)[r];unsigned b=((const unsigned*)545271338496ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001396;}
{struct Submit submit={5,6000,0,3,0,0,18446743525658470400ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001396;stats[0]++;stats[1]+=3;}
stats[1398]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271600896ULL)[r];unsigned b=((const unsigned*)545271600896ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001397;}
{struct Submit submit={5,6000,0,3,0,0,18446743525658472448ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001397;stats[0]++;stats[1]+=3;}
stats[1399]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257508864ULL,393216UL))return 2001398;
stats[1400]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257902080ULL,393216UL))return 2001399;
stats[1401]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258295296ULL,393216UL))return 2001400;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239539712ULL),((void*)545258295296ULL),393216UL);
stats[1402]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258688512ULL,393216UL))return 2001401;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239932928ULL),((void*)545258688512ULL),393216UL);
stats[1403]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545259081728ULL,393216UL))return 2001402;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545240326144ULL),((void*)545259081728ULL),393216UL);
stats[1404]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545259474944ULL,393216UL))return 2001403;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545240719360ULL),((void*)545259474944ULL),393216UL);
stats[1405]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545216951296ULL),((void*)545257508864ULL),((void*)545257902080ULL),((void*)545216935680ULL),((void*)545216935168ULL),((void*)548073484288ULL));
stats[1406]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545218524160ULL),((void*)545239539712ULL),((void*)545239932928ULL),((void*)545216947456ULL),((void*)545216947712ULL),((void*)548073476096ULL));
stats[1407]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545220407552ULL),((void*)545240326144ULL),((void*)545240719360ULL),((void*)545216937216ULL),((void*)545216937472ULL),((void*)548073467904ULL));
stats[1408]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545216286720ULL)(((void*)545216947456ULL),((void*)545216951296ULL),((void*)545218524160ULL),((void*)545220407552ULL));
stats[1409]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545216278528ULL)(((void*)545222439168ULL),((void*)545217737728ULL),((void*)545216951296ULL),((void*)545218524160ULL),((void*)545220407552ULL),((void*)545216947456ULL),((void*)545216944384ULL));
stats[1410]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545220407552ULL),((void*)545222439168ULL));
stats[1411]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216935680ULL));
stats[1412]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001411;}
stats[1413]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001412;}
{struct Submit submit={5,6000,0,3,0,0,18446743525658474496ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001412;stats[0]++;stats[1]+=3;}
stats[1414]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,131072UL))return 2001413;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545257705984ULL),131072UL);
stats[1415]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545216421888ULL),((void*)545238753280ULL),((void*)545216935680ULL),((void*)548073447424ULL));
stats[1416]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545220407552ULL),((void*)545216421888ULL),((void*)545219358976ULL),((void*)545216935424ULL));
stats[1417]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216935168ULL));
stats[1418]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001417;}
stats[1419]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001418;}
{struct Submit submit={5,6000,0,3,0,0,18446743525658476544ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001418;stats[0]++;stats[1]+=3;}
stats[1420]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257574912ULL,786432UL))return 2001419;
stats[1421]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220407552ULL),((void*)545257574912ULL),((void*)545216935168ULL),((void*)548073439232ULL));
stats[1422]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216935168ULL),((void*)545220407552ULL));
stats[1423]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216299008ULL)(((void*)545216951296ULL),((void*)545222439168ULL),((void*)545220407552ULL),((void*)545216935168ULL),((void*)545216948224ULL),((void*)545216947968ULL));
stats[1424]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545220407552ULL),((void*)545216951296ULL),((void*)545216918528ULL));
stats[1425]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216918528ULL));
stats[1426]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216918784ULL));
stats[1427]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216919040ULL));
stats[1428]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001427;}
stats[1429]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001428;}
{struct Submit submit={5,6000,0,3,0,0,18446743525658478592ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001428;stats[0]++;stats[1]+=3;}
stats[1430]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,2097152UL))return 2001429;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238950400ULL),((void*)545257705984ULL),2097152UL);
stats[1431]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232273408ULL)(((void*)545222439168ULL),((void*)545238950400ULL),((void*)545216919040ULL),((void*)548073398272ULL));
stats[1432]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216274432ULL)(((void*)545216935168ULL),((void*)545222439168ULL));
stats[1433]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545232265216ULL)(((void*)545224536320ULL),((void*)545222439168ULL),((void*)545216935168ULL),((void*)545216930816ULL),((void*)545546043392ULL));
stats[1434]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233563648ULL)(((void*)545222439168ULL),((void*)545224536320ULL),((void*)545962360832ULL));
stats[1435]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233559552ULL)(((void*)545217737728ULL),((void*)545222439168ULL));
stats[1436]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233555456ULL)(((void*)545224536320ULL),((void*)545222439168ULL));
stats[1437]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545257508864ULL),((void*)545217737728ULL),((void*)545216930816ULL));
stats[1438]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545257771264ULL),((void*)545224536320ULL),((void*)545216931072ULL));
stats[1439]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001438;}
stats[1440]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,262400ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001439;}
stats[1441]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001440;}
{struct Submit submit={5,6000,0,3,0,0,18446743525658480640ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001440;stats[0]++;stats[1]+=3;}
stats[1442]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545257771264ULL)[r];unsigned b=((const unsigned*)545257771264ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001441;}
{struct Submit submit={5,6000,0,3,0,0,18446743525658482688ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001441;stats[0]++;stats[1]+=3;}
stats[1443]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258033664ULL,393216UL))return 2001442;
stats[1444]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258426880ULL,393216UL))return 2001443;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545258426880ULL),393216UL);
stats[1445]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545220407552ULL),((void*)545258033664ULL),((void*)545238753280ULL),((void*)545216930816ULL),((void*)545216931072ULL),((void*)548073381888ULL));
stats[1446]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216930816ULL),((void*)545220407552ULL));
stats[1447]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545216311296ULL)(((void*)545217737728ULL),((void*)545216951296ULL),((void*)545220407552ULL),((void*)545216930816ULL),((void*)545216924672ULL));
stats[1448]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545216935168ULL),((void*)545217737728ULL));
stats[1449]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545220407552ULL),((void*)545216935168ULL),((void*)545216921600ULL));
stats[1450]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216930816ULL));
stats[1451]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001450;}
stats[1452]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001451;}
{struct Submit submit={5,6000,0,6,0,0,18446743525658484736ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001451;stats[0]++;stats[1]+=6;}
stats[1453]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001452;}
{struct Submit submit={5,6000,0,6,0,0,18446743525658486784ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001452;stats[0]++;stats[1]+=6;}
stats[1454]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,6291456UL))return 2001453;
stats[1455]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545263997440ULL,6291456UL))return 2001454;
stats[1456]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545270288896ULL),((void*)545257705984ULL),((void*)545263997440ULL),((void*)545216930816ULL),((void*)548111450112ULL),((void*)545216918528ULL),((void*)545216919040ULL));
stats[1457]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001456;}
stats[1458]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545216918528ULL),((void*)545216919040ULL));
stats[1459]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545216930816ULL),((void*)545216919040ULL));
stats[1460]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545216931072ULL),((void*)545216919040ULL));
stats[1461]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545216931328ULL),((void*)545216919040ULL));
stats[1462]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545216931584ULL),((void*)545216919040ULL));
stats[1463]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270288896ULL)[r];unsigned b=((const unsigned*)545270288896ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001462;}
{struct Submit submit={5,6000,0,3,0,0,18446743525658488832ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001462;stats[0]++;stats[1]+=3;}
stats[1464]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270551296ULL)[r];unsigned b=((const unsigned*)545270551296ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001463;}
{struct Submit submit={5,6000,0,3,0,0,18446743525658490880ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001463;stats[0]++;stats[1]+=3;}
stats[1465]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270813696ULL)[r];unsigned b=((const unsigned*)545270813696ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001464;}
{struct Submit submit={5,6000,0,3,0,0,18446743524723621888ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001464;stats[0]++;stats[1]+=3;}
stats[1466]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271076096ULL)[r];unsigned b=((const unsigned*)545271076096ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001465;}
{struct Submit submit={5,6000,0,3,0,0,18446743524723623936ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001465;stats[0]++;stats[1]+=3;}
stats[1467]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271338496ULL)[r];unsigned b=((const unsigned*)545271338496ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001466;}
{struct Submit submit={5,6000,0,3,0,0,18446743524723625984ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001466;stats[0]++;stats[1]+=3;}
stats[1468]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271600896ULL)[r];unsigned b=((const unsigned*)545271600896ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001467;}
{struct Submit submit={5,6000,0,3,0,0,18446743524723628032ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001467;stats[0]++;stats[1]+=3;}
stats[1469]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257508864ULL,393216UL))return 2001468;
stats[1470]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257902080ULL,393216UL))return 2001469;
stats[1471]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258295296ULL,393216UL))return 2001470;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239539712ULL),((void*)545258295296ULL),393216UL);
stats[1472]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258688512ULL,393216UL))return 2001471;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239932928ULL),((void*)545258688512ULL),393216UL);
stats[1473]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545259081728ULL,393216UL))return 2001472;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545240326144ULL),((void*)545259081728ULL),393216UL);
stats[1474]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545259474944ULL,393216UL))return 2001473;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545240719360ULL),((void*)545259474944ULL),393216UL);
stats[1475]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545216935168ULL),((void*)545257508864ULL),((void*)545257902080ULL),((void*)545216919040ULL),((void*)545216918528ULL),((void*)548073431040ULL));
stats[1476]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545220407552ULL),((void*)545239539712ULL),((void*)545239932928ULL),((void*)545216930816ULL),((void*)545216931072ULL),((void*)548073422848ULL));
stats[1477]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545218524160ULL),((void*)545240326144ULL),((void*)545240719360ULL),((void*)545216931328ULL),((void*)545216931584ULL),((void*)548073414656ULL));
stats[1478]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545216286720ULL)(((void*)545216930816ULL),((void*)545216935168ULL),((void*)545220407552ULL),((void*)545218524160ULL));
stats[1479]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545216278528ULL)(((void*)545222439168ULL),((void*)545217737728ULL),((void*)545216935168ULL),((void*)545220407552ULL),((void*)545218524160ULL),((void*)545216930816ULL),((void*)545216927744ULL));
stats[1480]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545220407552ULL),((void*)545222439168ULL));
stats[1481]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216919040ULL));
stats[1482]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001481;}
stats[1483]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001482;}
{struct Submit submit={5,6000,0,3,0,0,18446743524723630080ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001482;stats[0]++;stats[1]+=3;}
stats[1484]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,131072UL))return 2001483;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545257705984ULL),131072UL);
stats[1485]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545216421888ULL),((void*)545238753280ULL),((void*)545216919040ULL),((void*)548073377792ULL));
stats[1486]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545220407552ULL),((void*)545216421888ULL),((void*)545219490048ULL),((void*)545216918784ULL));
stats[1487]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216918528ULL));
stats[1488]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001487;}
stats[1489]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001488;}
{struct Submit submit={5,6000,0,3,0,0,18446743524723632128ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001488;stats[0]++;stats[1]+=3;}
stats[1490]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257574912ULL,786432UL))return 2001489;
stats[1491]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220407552ULL),((void*)545257574912ULL),((void*)545216918528ULL),((void*)548073369600ULL));
stats[1492]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216918528ULL),((void*)545220407552ULL));
stats[1493]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216299008ULL)(((void*)545216935168ULL),((void*)545222439168ULL),((void*)545220407552ULL),((void*)545216918528ULL),((void*)545216932096ULL),((void*)545216931840ULL));
stats[1494]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545220407552ULL),((void*)545216935168ULL),((void*)545216902400ULL));
stats[1495]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216902400ULL));
stats[1496]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216902656ULL));
stats[1497]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216902912ULL));
stats[1498]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001497;}
stats[1499]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001498;}
{struct Submit submit={5,6000,0,3,0,0,18446743524723634176ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001498;stats[0]++;stats[1]+=3;}
stats[1500]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,1048576UL))return 2001499;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238950400ULL),((void*)545257705984ULL),1048576UL);
stats[1501]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545217721600ULL),((void*)545238950400ULL),((void*)545216902912ULL),((void*)548073336832ULL));
stats[1502]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216290816ULL)(((void*)545216918528ULL),((void*)545217721600ULL));
stats[1503]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545232748544ULL)(((void*)545222439168ULL),((void*)545217721600ULL),((void*)545216918528ULL),((void*)545216914688ULL),((void*)545930379264ULL));
stats[1504]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233960960ULL)(((void*)545217721600ULL),((void*)545222439168ULL),((void*)545963409408ULL));
stats[1505]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233956864ULL)(((void*)545222439168ULL),((void*)545217721600ULL));
stats[1506]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545257508864ULL),((void*)545222439168ULL),((void*)545216914688ULL));
stats[1507]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001506;}
stats[1508]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001507;}
{struct Submit submit={5,6000,0,3,0,0,18446743524723636224ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001507;stats[0]++;stats[1]+=3;}
stats[1509]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257771520ULL,786432UL))return 2001508;
stats[1510]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220407552ULL),((void*)545257771520ULL),((void*)545216914688ULL),((void*)548073328640ULL));
stats[1511]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216914688ULL),((void*)545220407552ULL));
stats[1512]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545216311296ULL)(((void*)545217721600ULL),((void*)545216935168ULL),((void*)545220407552ULL),((void*)545216914688ULL),((void*)545216908544ULL));
stats[1513]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545216918528ULL),((void*)545217721600ULL));
stats[1514]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545220407552ULL),((void*)545216918528ULL),((void*)545216905472ULL));
stats[1515]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216914688ULL));
stats[1516]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001515;}
stats[1517]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001516;}
{struct Submit submit={5,6000,0,6,0,0,18446743524723638272ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001516;stats[0]++;stats[1]+=6;}
stats[1518]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001517;}
{struct Submit submit={5,6000,0,6,0,0,18446743524723640320ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001517;stats[0]++;stats[1]+=6;}
stats[1519]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,6291456UL))return 2001518;
stats[1520]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545263997440ULL,6291456UL))return 2001519;
stats[1521]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545270288896ULL),((void*)545257705984ULL),((void*)545263997440ULL),((void*)545216914688ULL),((void*)548111351808ULL),((void*)545216902400ULL),((void*)545216902912ULL));
stats[1522]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001521;}
stats[1523]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545216902400ULL),((void*)545216902912ULL));
stats[1524]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545216914688ULL),((void*)545216902912ULL));
stats[1525]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545216914944ULL),((void*)545216902912ULL));
stats[1526]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545216904448ULL),((void*)545216902912ULL));
stats[1527]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545216904704ULL),((void*)545216902912ULL));
stats[1528]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270288896ULL)[r];unsigned b=((const unsigned*)545270288896ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001527;}
{struct Submit submit={5,6000,0,3,0,0,18446743524723642368ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001527;stats[0]++;stats[1]+=3;}
stats[1529]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270551296ULL)[r];unsigned b=((const unsigned*)545270551296ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001528;}
{struct Submit submit={5,6000,0,3,0,0,18446743524723644416ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001528;stats[0]++;stats[1]+=3;}
stats[1530]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270813696ULL)[r];unsigned b=((const unsigned*)545270813696ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001529;}
{struct Submit submit={5,6000,0,3,0,0,18446743524723646464ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001529;stats[0]++;stats[1]+=3;}
stats[1531]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271076096ULL)[r];unsigned b=((const unsigned*)545271076096ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001530;}
{struct Submit submit={5,6000,0,3,0,0,18446743524723648512ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001530;stats[0]++;stats[1]+=3;}
stats[1532]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271338496ULL)[r];unsigned b=((const unsigned*)545271338496ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001531;}
{struct Submit submit={5,6000,0,3,0,0,18446743524723650560ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001531;stats[0]++;stats[1]+=3;}
stats[1533]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271600896ULL)[r];unsigned b=((const unsigned*)545271600896ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001532;}
{struct Submit submit={5,6000,0,3,0,0,18446743524723652608ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001532;stats[0]++;stats[1]+=3;}
stats[1534]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257508864ULL,393216UL))return 2001533;
stats[1535]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257902080ULL,393216UL))return 2001534;
stats[1536]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258295296ULL,393216UL))return 2001535;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239539712ULL),((void*)545258295296ULL),393216UL);
stats[1537]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258688512ULL,393216UL))return 2001536;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239932928ULL),((void*)545258688512ULL),393216UL);
stats[1538]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545259081728ULL,393216UL))return 2001537;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545240326144ULL),((void*)545259081728ULL),393216UL);
stats[1539]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545259474944ULL,393216UL))return 2001538;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545240719360ULL),((void*)545259474944ULL),393216UL);
stats[1540]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545216918528ULL),((void*)545257508864ULL),((void*)545257902080ULL),((void*)545216902912ULL),((void*)545216902400ULL),((void*)548073361408ULL));
stats[1541]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545220407552ULL),((void*)545239539712ULL),((void*)545239932928ULL),((void*)545216914688ULL),((void*)545216914944ULL),((void*)548073353216ULL));
stats[1542]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545218508032ULL),((void*)545240326144ULL),((void*)545240719360ULL),((void*)545216904448ULL),((void*)545216904704ULL),((void*)548073345024ULL));
stats[1543]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545216286720ULL)(((void*)545216914688ULL),((void*)545216918528ULL),((void*)545220407552ULL),((void*)545218508032ULL));
stats[1544]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545216278528ULL)(((void*)545222439168ULL),((void*)545217721600ULL),((void*)545216918528ULL),((void*)545220407552ULL),((void*)545218508032ULL),((void*)545216914688ULL),((void*)545216911616ULL));
stats[1545]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545220407552ULL),((void*)545222439168ULL));
stats[1546]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216902912ULL));
stats[1547]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001546;}
stats[1548]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001547;}
{struct Submit submit={5,6000,0,3,0,0,18446743524327522304ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001547;stats[0]++;stats[1]+=3;}
stats[1549]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,131072UL))return 2001548;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545257705984ULL),131072UL);
stats[1550]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545216421888ULL),((void*)545238753280ULL),((void*)545216902912ULL),((void*)548073324544ULL));
stats[1551]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545220407552ULL),((void*)545216421888ULL),((void*)545219621120ULL),((void*)545216902656ULL));
stats[1552]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216902400ULL));
stats[1553]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001552;}
stats[1554]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001553;}
{struct Submit submit={5,6000,0,3,0,0,18446743524327524352ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001553;stats[0]++;stats[1]+=3;}
stats[1555]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257574912ULL,786432UL))return 2001554;
stats[1556]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220407552ULL),((void*)545257574912ULL),((void*)545216902400ULL),((void*)548073316352ULL));
stats[1557]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216902400ULL),((void*)545220407552ULL));
stats[1558]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216299008ULL)(((void*)545216918528ULL),((void*)545222439168ULL),((void*)545220407552ULL),((void*)545216902400ULL),((void*)545216915456ULL),((void*)545216915200ULL));
stats[1559]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545220407552ULL),((void*)545216918528ULL),((void*)545216886272ULL));
stats[1560]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216886272ULL));
stats[1561]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216886528ULL));
stats[1562]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216886784ULL));
stats[1563]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001562;}
stats[1564]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001563;}
{struct Submit submit={5,6000,0,3,0,0,18446743524327526400ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001563;stats[0]++;stats[1]+=3;}
stats[1565]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,1048576UL))return 2001564;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238950400ULL),((void*)545257705984ULL),1048576UL);
stats[1566]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545217704960ULL),((void*)545238950400ULL),((void*)545216886784ULL),((void*)548073283584ULL));
stats[1567]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216290816ULL)(((void*)545216902400ULL),((void*)545217704960ULL));
stats[1568]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545232748544ULL)(((void*)545222439168ULL),((void*)545217704960ULL),((void*)545216902400ULL),((void*)545216898560ULL),((void*)545930379264ULL));
stats[1569]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233960960ULL)(((void*)545217704960ULL),((void*)545222439168ULL),((void*)545963409408ULL));
stats[1570]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233956864ULL)(((void*)545222439168ULL),((void*)545217704960ULL));
stats[1571]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545257508864ULL),((void*)545222439168ULL),((void*)545216898560ULL));
stats[1572]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001571;}
stats[1573]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001572;}
{struct Submit submit={5,6000,0,3,0,0,18446743524327528448ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001572;stats[0]++;stats[1]+=3;}
stats[1574]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257771520ULL,786432UL))return 2001573;
stats[1575]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220407552ULL),((void*)545257771520ULL),((void*)545216898560ULL),((void*)548073275392ULL));
stats[1576]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216898560ULL),((void*)545220407552ULL));
stats[1577]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545216311296ULL)(((void*)545217704960ULL),((void*)545216918528ULL),((void*)545220407552ULL),((void*)545216898560ULL),((void*)545216892416ULL));
stats[1578]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545216902400ULL),((void*)545217704960ULL));
stats[1579]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545220407552ULL),((void*)545216902400ULL),((void*)545216889344ULL));
stats[1580]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216898560ULL));
stats[1581]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001580;}
stats[1582]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001581;}
{struct Submit submit={5,6000,0,6,0,0,18446743524327530496ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001581;stats[0]++;stats[1]+=6;}
stats[1583]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001582;}
{struct Submit submit={5,6000,0,6,0,0,18446743524327532544ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001582;stats[0]++;stats[1]+=6;}
stats[1584]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,6291456UL))return 2001583;
stats[1585]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545263997440ULL,6291456UL))return 2001584;
stats[1586]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545270288896ULL),((void*)545257705984ULL),((void*)545263997440ULL),((void*)545216898560ULL),((void*)548111253504ULL),((void*)545216886272ULL),((void*)545216886784ULL));
stats[1587]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001586;}
stats[1588]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545216886272ULL),((void*)545216886784ULL));
stats[1589]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545216898560ULL),((void*)545216886784ULL));
stats[1590]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545216898816ULL),((void*)545216886784ULL));
stats[1591]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545216888320ULL),((void*)545216886784ULL));
stats[1592]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545216888576ULL),((void*)545216886784ULL));
stats[1593]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270288896ULL)[r];unsigned b=((const unsigned*)545270288896ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001592;}
{struct Submit submit={5,6000,0,3,0,0,18446743524327534592ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001592;stats[0]++;stats[1]+=3;}
stats[1594]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270551296ULL)[r];unsigned b=((const unsigned*)545270551296ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001593;}
{struct Submit submit={5,6000,0,3,0,0,18446743524327536640ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001593;stats[0]++;stats[1]+=3;}
stats[1595]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270813696ULL)[r];unsigned b=((const unsigned*)545270813696ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001594;}
{struct Submit submit={5,6000,0,3,0,0,18446743524327538688ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001594;stats[0]++;stats[1]+=3;}
stats[1596]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271076096ULL)[r];unsigned b=((const unsigned*)545271076096ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001595;}
{struct Submit submit={5,6000,0,3,0,0,18446743524327540736ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001595;stats[0]++;stats[1]+=3;}
stats[1597]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271338496ULL)[r];unsigned b=((const unsigned*)545271338496ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001596;}
{struct Submit submit={5,6000,0,3,0,0,18446743524327542784ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001596;stats[0]++;stats[1]+=3;}
stats[1598]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271600896ULL)[r];unsigned b=((const unsigned*)545271600896ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001597;}
{struct Submit submit={5,6000,0,3,0,0,18446743524327544832ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001597;stats[0]++;stats[1]+=3;}
stats[1599]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257508864ULL,393216UL))return 2001598;
stats[1600]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257902080ULL,393216UL))return 2001599;
stats[1601]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258295296ULL,393216UL))return 2001600;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239539712ULL),((void*)545258295296ULL),393216UL);
stats[1602]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258688512ULL,393216UL))return 2001601;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239932928ULL),((void*)545258688512ULL),393216UL);
stats[1603]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545259081728ULL,393216UL))return 2001602;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545240326144ULL),((void*)545259081728ULL),393216UL);
stats[1604]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545259474944ULL,393216UL))return 2001603;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545240719360ULL),((void*)545259474944ULL),393216UL);
stats[1605]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545216902400ULL),((void*)545257508864ULL),((void*)545257902080ULL),((void*)545216886784ULL),((void*)545216886272ULL),((void*)548073308160ULL));
stats[1606]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545220407552ULL),((void*)545239539712ULL),((void*)545239932928ULL),((void*)545216898560ULL),((void*)545216898816ULL),((void*)548073299968ULL));
stats[1607]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545218491392ULL),((void*)545240326144ULL),((void*)545240719360ULL),((void*)545216888320ULL),((void*)545216888576ULL),((void*)548073291776ULL));
stats[1608]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545216286720ULL)(((void*)545216898560ULL),((void*)545216902400ULL),((void*)545220407552ULL),((void*)545218491392ULL));
stats[1609]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545216278528ULL)(((void*)545222439168ULL),((void*)545217704960ULL),((void*)545216902400ULL),((void*)545220407552ULL),((void*)545218491392ULL),((void*)545216898560ULL),((void*)545216895488ULL));
stats[1610]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545220407552ULL),((void*)545222439168ULL));
stats[1611]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216886784ULL));
stats[1612]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001611;}
stats[1613]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001612;}
{struct Submit submit={5,6000,0,3,0,0,18446743524327546880ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001612;stats[0]++;stats[1]+=3;}
stats[1614]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,131072UL))return 2001613;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545257705984ULL),131072UL);
stats[1615]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545216421888ULL),((void*)545238753280ULL),((void*)545216886784ULL),((void*)548073271296ULL));
stats[1616]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545220407552ULL),((void*)545216421888ULL),((void*)545219752192ULL),((void*)545216886528ULL));
stats[1617]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216886272ULL));
stats[1618]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001617;}
stats[1619]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001618;}
{struct Submit submit={5,6000,0,3,0,0,18446743524327548928ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001618;stats[0]++;stats[1]+=3;}
stats[1620]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257574912ULL,786432UL))return 2001619;
stats[1621]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220407552ULL),((void*)545257574912ULL),((void*)545216886272ULL),((void*)548073263104ULL));
stats[1622]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216886272ULL),((void*)545220407552ULL));
stats[1623]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216299008ULL)(((void*)545216902400ULL),((void*)545222439168ULL),((void*)545220407552ULL),((void*)545216886272ULL),((void*)545216899328ULL),((void*)545216899072ULL));
stats[1624]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545220407552ULL),((void*)545216902400ULL),((void*)545216870144ULL));
stats[1625]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216870144ULL));
stats[1626]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216870400ULL));
stats[1627]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216870656ULL));
stats[1628]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001627;}
stats[1629]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001628;}
{struct Submit submit={5,6000,0,3,0,0,18446743524327550976ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001628;stats[0]++;stats[1]+=3;}
stats[1630]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,1048576UL))return 2001629;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238950400ULL),((void*)545257705984ULL),1048576UL);
stats[1631]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545217688832ULL),((void*)545238950400ULL),((void*)545216870656ULL),((void*)548073230336ULL));
stats[1632]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216290816ULL)(((void*)545216886272ULL),((void*)545217688832ULL));
stats[1633]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545232748544ULL)(((void*)545218737408ULL),((void*)545217688832ULL),((void*)545216886272ULL),((void*)545216882432ULL),((void*)545930379264ULL));
stats[1634]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233960960ULL)(((void*)545217688832ULL),((void*)545218737408ULL),((void*)545963409408ULL));
stats[1635]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233956864ULL)(((void*)545218737408ULL),((void*)545217688832ULL));
stats[1636]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545257508864ULL),((void*)545218737408ULL),((void*)545216882432ULL));
stats[1637]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001636;}
stats[1638]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001637;}
{struct Submit submit={5,6000,0,3,0,0,18446743524327553024ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001637;stats[0]++;stats[1]+=3;}
stats[1639]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257771520ULL,786432UL))return 2001638;
stats[1640]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220407552ULL),((void*)545257771520ULL),((void*)545216882432ULL),((void*)548073222144ULL));
stats[1641]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216882432ULL),((void*)545220407552ULL));
stats[1642]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545216311296ULL)(((void*)545217688832ULL),((void*)545216902400ULL),((void*)545220407552ULL),((void*)545216882432ULL),((void*)545216876288ULL));
stats[1643]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545216886272ULL),((void*)545217688832ULL));
stats[1644]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545220407552ULL),((void*)545216886272ULL),((void*)545216873216ULL));
stats[1645]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216882432ULL));
stats[1646]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001645;}
stats[1647]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001646;}
{struct Submit submit={5,6000,0,6,0,0,18446743524559749120ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001646;stats[0]++;stats[1]+=6;}
stats[1648]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001647;}
{struct Submit submit={5,6000,0,6,0,0,18446743524559751168ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001647;stats[0]++;stats[1]+=6;}
stats[1649]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,6291456UL))return 2001648;
stats[1650]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545263997440ULL,6291456UL))return 2001649;
stats[1651]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545270288896ULL),((void*)545257705984ULL),((void*)545263997440ULL),((void*)545216882432ULL),((void*)548111155200ULL),((void*)545216870144ULL),((void*)545216870656ULL));
stats[1652]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001651;}
stats[1653]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545216870144ULL),((void*)545216870656ULL));
stats[1654]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545216882432ULL),((void*)545216870656ULL));
stats[1655]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545216882688ULL),((void*)545216870656ULL));
stats[1656]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545216872192ULL),((void*)545216870656ULL));
stats[1657]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545216872448ULL),((void*)545216870656ULL));
stats[1658]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270288896ULL)[r];unsigned b=((const unsigned*)545270288896ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001657;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559753216ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001657;stats[0]++;stats[1]+=3;}
stats[1659]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270551296ULL)[r];unsigned b=((const unsigned*)545270551296ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001658;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559755264ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001658;stats[0]++;stats[1]+=3;}
stats[1660]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270813696ULL)[r];unsigned b=((const unsigned*)545270813696ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001659;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559757312ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001659;stats[0]++;stats[1]+=3;}
stats[1661]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271076096ULL)[r];unsigned b=((const unsigned*)545271076096ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001660;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559759360ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001660;stats[0]++;stats[1]+=3;}
stats[1662]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271338496ULL)[r];unsigned b=((const unsigned*)545271338496ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001661;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559761408ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001661;stats[0]++;stats[1]+=3;}
stats[1663]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271600896ULL)[r];unsigned b=((const unsigned*)545271600896ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001662;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559763456ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001662;stats[0]++;stats[1]+=3;}
stats[1664]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257508864ULL,393216UL))return 2001663;
stats[1665]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257902080ULL,393216UL))return 2001664;
stats[1666]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258295296ULL,393216UL))return 2001665;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239539712ULL),((void*)545258295296ULL),393216UL);
stats[1667]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258688512ULL,393216UL))return 2001666;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239932928ULL),((void*)545258688512ULL),393216UL);
stats[1668]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545259081728ULL,393216UL))return 2001667;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545240326144ULL),((void*)545259081728ULL),393216UL);
stats[1669]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545259474944ULL,393216UL))return 2001668;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545240719360ULL),((void*)545259474944ULL),393216UL);
stats[1670]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545216886272ULL),((void*)545257508864ULL),((void*)545257902080ULL),((void*)545216870656ULL),((void*)545216870144ULL),((void*)548073254912ULL));
stats[1671]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545220407552ULL),((void*)545239539712ULL),((void*)545239932928ULL),((void*)545216882432ULL),((void*)545216882688ULL),((void*)548073246720ULL));
stats[1672]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545218475264ULL),((void*)545240326144ULL),((void*)545240719360ULL),((void*)545216872192ULL),((void*)545216872448ULL),((void*)548073238528ULL));
stats[1673]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545216286720ULL)(((void*)545216882432ULL),((void*)545216886272ULL),((void*)545220407552ULL),((void*)545218475264ULL));
stats[1674]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545216278528ULL)(((void*)545222439168ULL),((void*)545217688832ULL),((void*)545216886272ULL),((void*)545220407552ULL),((void*)545218475264ULL),((void*)545216882432ULL),((void*)545216879360ULL));
stats[1675]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545220407552ULL),((void*)545222439168ULL));
stats[1676]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216870656ULL));
stats[1677]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001676;}
stats[1678]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001677;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559765504ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001677;stats[0]++;stats[1]+=3;}
stats[1679]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,131072UL))return 2001678;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545257705984ULL),131072UL);
stats[1680]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545216421888ULL),((void*)545238753280ULL),((void*)545216870656ULL),((void*)548072824832ULL));
stats[1681]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545220407552ULL),((void*)545216421888ULL),((void*)545219883264ULL),((void*)545216870400ULL));
stats[1682]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216870144ULL));
stats[1683]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001682;}
stats[1684]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001683;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559767552ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001683;stats[0]++;stats[1]+=3;}
stats[1685]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257574912ULL,786432UL))return 2001684;
stats[1686]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220407552ULL),((void*)545257574912ULL),((void*)545216870144ULL),((void*)548072816640ULL));
stats[1687]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216870144ULL),((void*)545220407552ULL));
stats[1688]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216299008ULL)(((void*)545216886272ULL),((void*)545222439168ULL),((void*)545220407552ULL),((void*)545216870144ULL),((void*)545216883200ULL),((void*)545216882944ULL));
stats[1689]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545220407552ULL),((void*)545216886272ULL),((void*)545216854016ULL));
stats[1690]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216854016ULL));
stats[1691]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216854272ULL));
stats[1692]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216854528ULL));
stats[1693]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001692;}
stats[1694]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001693;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559769600ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001693;stats[0]++;stats[1]+=3;}
stats[1695]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,1048576UL))return 2001694;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238950400ULL),((void*)545257705984ULL),1048576UL);
stats[1696]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545217672704ULL),((void*)545238950400ULL),((void*)545216854528ULL),((void*)548072783872ULL));
stats[1697]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216290816ULL)(((void*)545216870144ULL),((void*)545217672704ULL));
stats[1698]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545232748544ULL)(((void*)545218721280ULL),((void*)545217672704ULL),((void*)545216870144ULL),((void*)545216866304ULL),((void*)545930379264ULL));
stats[1699]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233960960ULL)(((void*)545217672704ULL),((void*)545218721280ULL),((void*)545963409408ULL));
stats[1700]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233956864ULL)(((void*)545218721280ULL),((void*)545217672704ULL));
stats[1701]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545257508864ULL),((void*)545218721280ULL),((void*)545216866304ULL));
stats[1702]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001701;}
stats[1703]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001702;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559771648ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001702;stats[0]++;stats[1]+=3;}
stats[1704]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257771520ULL,786432UL))return 2001703;
stats[1705]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220407552ULL),((void*)545257771520ULL),((void*)545216866304ULL),((void*)548072775680ULL));
stats[1706]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216866304ULL),((void*)545220407552ULL));
stats[1707]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545216311296ULL)(((void*)545217672704ULL),((void*)545216886272ULL),((void*)545220407552ULL),((void*)545216866304ULL),((void*)545216860160ULL));
stats[1708]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545216870144ULL),((void*)545217672704ULL));
stats[1709]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545220407552ULL),((void*)545216870144ULL),((void*)545216857088ULL));
stats[1710]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216866304ULL));
stats[1711]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001710;}
stats[1712]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001711;}
{struct Submit submit={5,6000,0,6,0,0,18446743524559773696ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001711;stats[0]++;stats[1]+=6;}
stats[1713]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001712;}
{struct Submit submit={5,6000,0,6,0,0,18446743524559775744ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001712;stats[0]++;stats[1]+=6;}
stats[1714]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,6291456UL))return 2001713;
stats[1715]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545263997440ULL,6291456UL))return 2001714;
stats[1716]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545270288896ULL),((void*)545257705984ULL),((void*)545263997440ULL),((void*)545216866304ULL),((void*)548111056896ULL),((void*)545216854016ULL),((void*)545216854528ULL));
stats[1717]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001716;}
stats[1718]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545216854016ULL),((void*)545216854528ULL));
stats[1719]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545216866304ULL),((void*)545216854528ULL));
stats[1720]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545216866560ULL),((void*)545216854528ULL));
stats[1721]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545216856064ULL),((void*)545216854528ULL));
stats[1722]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545216856320ULL),((void*)545216854528ULL));
stats[1723]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270288896ULL)[r];unsigned b=((const unsigned*)545270288896ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001722;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559777792ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001722;stats[0]++;stats[1]+=3;}
stats[1724]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270551296ULL)[r];unsigned b=((const unsigned*)545270551296ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001723;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559779840ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001723;stats[0]++;stats[1]+=3;}
stats[1725]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270813696ULL)[r];unsigned b=((const unsigned*)545270813696ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001724;}
{struct Submit submit={5,6000,0,3,0,0,18446743524203528192ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001724;stats[0]++;stats[1]+=3;}
stats[1726]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271076096ULL)[r];unsigned b=((const unsigned*)545271076096ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001725;}
{struct Submit submit={5,6000,0,3,0,0,18446743524203530240ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001725;stats[0]++;stats[1]+=3;}
stats[1727]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271338496ULL)[r];unsigned b=((const unsigned*)545271338496ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001726;}
{struct Submit submit={5,6000,0,3,0,0,18446743524203532288ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001726;stats[0]++;stats[1]+=3;}
stats[1728]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271600896ULL)[r];unsigned b=((const unsigned*)545271600896ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001727;}
{struct Submit submit={5,6000,0,3,0,0,18446743524203534336ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001727;stats[0]++;stats[1]+=3;}
stats[1729]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257508864ULL,393216UL))return 2001728;
stats[1730]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257902080ULL,393216UL))return 2001729;
stats[1731]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258295296ULL,393216UL))return 2001730;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239539712ULL),((void*)545258295296ULL),393216UL);
stats[1732]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258688512ULL,393216UL))return 2001731;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239932928ULL),((void*)545258688512ULL),393216UL);
stats[1733]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545259081728ULL,393216UL))return 2001732;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545240326144ULL),((void*)545259081728ULL),393216UL);
stats[1734]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545259474944ULL,393216UL))return 2001733;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545240719360ULL),((void*)545259474944ULL),393216UL);
stats[1735]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545216870144ULL),((void*)545257508864ULL),((void*)545257902080ULL),((void*)545216854528ULL),((void*)545216854016ULL),((void*)548072808448ULL));
stats[1736]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545220407552ULL),((void*)545239539712ULL),((void*)545239932928ULL),((void*)545216866304ULL),((void*)545216866560ULL),((void*)548072800256ULL));
stats[1737]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545218459136ULL),((void*)545240326144ULL),((void*)545240719360ULL),((void*)545216856064ULL),((void*)545216856320ULL),((void*)548072792064ULL));
stats[1738]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545216286720ULL)(((void*)545216866304ULL),((void*)545216870144ULL),((void*)545220407552ULL),((void*)545218459136ULL));
stats[1739]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545216278528ULL)(((void*)545222439168ULL),((void*)545217672704ULL),((void*)545216870144ULL),((void*)545220407552ULL),((void*)545218459136ULL),((void*)545216866304ULL),((void*)545216863232ULL));
stats[1740]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545220407552ULL),((void*)545222439168ULL));
stats[1741]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216854528ULL));
stats[1742]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001741;}
stats[1743]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001742;}
{struct Submit submit={5,6000,0,3,0,0,18446743524203536384ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001742;stats[0]++;stats[1]+=3;}
stats[1744]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,131072UL))return 2001743;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545257705984ULL),131072UL);
stats[1745]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545216421888ULL),((void*)545238753280ULL),((void*)545216854528ULL),((void*)548072771584ULL));
stats[1746]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545220407552ULL),((void*)545216421888ULL),((void*)545220014336ULL),((void*)545216854272ULL));
stats[1747]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216854016ULL));
stats[1748]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001747;}
stats[1749]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001748;}
{struct Submit submit={5,6000,0,3,0,0,18446743524203538432ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001748;stats[0]++;stats[1]+=3;}
stats[1750]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257574912ULL,786432UL))return 2001749;
stats[1751]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220407552ULL),((void*)545257574912ULL),((void*)545216854016ULL),((void*)548072763392ULL));
stats[1752]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216854016ULL),((void*)545220407552ULL));
stats[1753]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216299008ULL)(((void*)545216870144ULL),((void*)545222439168ULL),((void*)545220407552ULL),((void*)545216854016ULL),((void*)545216867072ULL),((void*)545216866816ULL));
stats[1754]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545220407552ULL),((void*)545216870144ULL),((void*)545216837376ULL));
stats[1755]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216837376ULL));
stats[1756]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216837632ULL));
stats[1757]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216837888ULL));
stats[1758]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001757;}
stats[1759]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001758;}
{struct Submit submit={5,6000,0,3,0,0,18446743524203540480ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001758;stats[0]++;stats[1]+=3;}
stats[1760]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,2097152UL))return 2001759;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238950400ULL),((void*)545257705984ULL),2097152UL);
stats[1761]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232273408ULL)(((void*)545217656576ULL),((void*)545238950400ULL),((void*)545216837888ULL),((void*)548072722432ULL));
stats[1762]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216274432ULL)(((void*)545216854016ULL),((void*)545217656576ULL));
stats[1763]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545232265216ULL)(((void*)545222439168ULL),((void*)545217656576ULL),((void*)545216854016ULL),((void*)545216849664ULL),((void*)545546043392ULL));
stats[1764]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233563648ULL)(((void*)545217656576ULL),((void*)545222439168ULL),((void*)545962360832ULL));
stats[1765]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233559552ULL)(((void*)545222439168ULL),((void*)545217656576ULL));
stats[1766]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233555456ULL)(((void*)545223487744ULL),((void*)545217656576ULL));
stats[1767]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545257508864ULL),((void*)545222439168ULL),((void*)545216849664ULL));
stats[1768]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545257771264ULL),((void*)545223487744ULL),((void*)545216849920ULL));
stats[1769]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001768;}
stats[1770]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,262400ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001769;}
stats[1771]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001770;}
{struct Submit submit={5,6000,0,3,0,0,18446743524203542528ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001770;stats[0]++;stats[1]+=3;}
stats[1772]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545257771264ULL)[r];unsigned b=((const unsigned*)545257771264ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001771;}
{struct Submit submit={5,6000,0,3,0,0,18446743524203544576ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001771;stats[0]++;stats[1]+=3;}
stats[1773]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258033664ULL,393216UL))return 2001772;
stats[1774]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258426880ULL,393216UL))return 2001773;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545258426880ULL),393216UL);
stats[1775]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545220407552ULL),((void*)545258033664ULL),((void*)545238753280ULL),((void*)545216849664ULL),((void*)545216849920ULL),((void*)548072714240ULL));
stats[1776]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216849664ULL),((void*)545220407552ULL));
stats[1777]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545216311296ULL)(((void*)545217656576ULL),((void*)545216870144ULL),((void*)545220407552ULL),((void*)545216849664ULL),((void*)545216843520ULL));
stats[1778]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545216854016ULL),((void*)545217656576ULL));
stats[1779]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545220407552ULL),((void*)545216854016ULL),((void*)545216840448ULL));
stats[1780]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216849664ULL));
stats[1781]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001780;}
stats[1782]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001781;}
{struct Submit submit={5,6000,0,6,0,0,18446743524203546624ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001781;stats[0]++;stats[1]+=6;}
stats[1783]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001782;}
{struct Submit submit={5,6000,0,6,0,0,18446743524203548672ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001782;stats[0]++;stats[1]+=6;}
stats[1784]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,6291456UL))return 2001783;
stats[1785]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545263997440ULL,6291456UL))return 2001784;
stats[1786]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545270288896ULL),((void*)545257705984ULL),((void*)545263997440ULL),((void*)545216849664ULL),((void*)548110958592ULL),((void*)545216837376ULL),((void*)545216837888ULL));
stats[1787]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001786;}
stats[1788]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545216837376ULL),((void*)545216837888ULL));
stats[1789]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545216849664ULL),((void*)545216837888ULL));
stats[1790]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545216849920ULL),((void*)545216837888ULL));
stats[1791]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545216850176ULL),((void*)545216837888ULL));
stats[1792]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545216850432ULL),((void*)545216837888ULL));
stats[1793]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270288896ULL)[r];unsigned b=((const unsigned*)545270288896ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001792;}
{struct Submit submit={5,6000,0,3,0,0,18446743524203550720ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001792;stats[0]++;stats[1]+=3;}
stats[1794]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270551296ULL)[r];unsigned b=((const unsigned*)545270551296ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001793;}
{struct Submit submit={5,6000,0,3,0,0,18446743524203552768ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001793;stats[0]++;stats[1]+=3;}
stats[1795]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270813696ULL)[r];unsigned b=((const unsigned*)545270813696ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001794;}
{struct Submit submit={5,6000,0,3,0,0,18446743524203554816ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001794;stats[0]++;stats[1]+=3;}
stats[1796]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271076096ULL)[r];unsigned b=((const unsigned*)545271076096ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001795;}
{struct Submit submit={5,6000,0,3,0,0,18446743524203556864ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001795;stats[0]++;stats[1]+=3;}
stats[1797]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271338496ULL)[r];unsigned b=((const unsigned*)545271338496ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001796;}
{struct Submit submit={5,6000,0,3,0,0,18446743524203558912ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001796;stats[0]++;stats[1]+=3;}
stats[1798]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271600896ULL)[r];unsigned b=((const unsigned*)545271600896ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001797;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431817728ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001797;stats[0]++;stats[1]+=3;}
stats[1799]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257508864ULL,393216UL))return 2001798;
stats[1800]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257902080ULL,393216UL))return 2001799;
stats[1801]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258295296ULL,393216UL))return 2001800;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239539712ULL),((void*)545258295296ULL),393216UL);
stats[1802]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258688512ULL,393216UL))return 2001801;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239932928ULL),((void*)545258688512ULL),393216UL);
stats[1803]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545259081728ULL,393216UL))return 2001802;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545240326144ULL),((void*)545259081728ULL),393216UL);
stats[1804]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545259474944ULL,393216UL))return 2001803;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545240719360ULL),((void*)545259474944ULL),393216UL);
stats[1805]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545216854016ULL),((void*)545257508864ULL),((void*)545257902080ULL),((void*)545216837888ULL),((void*)545216837376ULL),((void*)548072755200ULL));
stats[1806]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545220407552ULL),((void*)545239539712ULL),((void*)545239932928ULL),((void*)545216849664ULL),((void*)545216849920ULL),((void*)548072747008ULL));
stats[1807]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545218443008ULL),((void*)545240326144ULL),((void*)545240719360ULL),((void*)545216850176ULL),((void*)545216850432ULL),((void*)548072738816ULL));
stats[1808]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545216286720ULL)(((void*)545216849664ULL),((void*)545216854016ULL),((void*)545220407552ULL),((void*)545218443008ULL));
stats[1809]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545216278528ULL)(((void*)545219229440ULL),((void*)545217656576ULL),((void*)545216854016ULL),((void*)545220407552ULL),((void*)545218443008ULL),((void*)545216849664ULL),((void*)545216846592ULL));
stats[1810]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545220407552ULL),((void*)545219229440ULL));
stats[1811]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216837888ULL));
stats[1812]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001811;}
stats[1813]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001812;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431819776ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001812;stats[0]++;stats[1]+=3;}
stats[1814]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,131072UL))return 2001813;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545257705984ULL),131072UL);
stats[1815]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545216421888ULL),((void*)545238753280ULL),((void*)545216837888ULL),((void*)548072710144ULL));
stats[1816]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545220407552ULL),((void*)545216421888ULL),((void*)545220145408ULL),((void*)545216837632ULL));
stats[1817]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216837376ULL));
stats[1818]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001817;}
stats[1819]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001818;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431821824ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001818;stats[0]++;stats[1]+=3;}
stats[1820]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257574912ULL,786432UL))return 2001819;
stats[1821]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220407552ULL),((void*)545257574912ULL),((void*)545216837376ULL),((void*)548072701952ULL));
stats[1822]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216837376ULL),((void*)545220407552ULL));
stats[1823]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216299008ULL)(((void*)545216854016ULL),((void*)545219229440ULL),((void*)545220407552ULL),((void*)545216837376ULL),((void*)545216850944ULL),((void*)545216850688ULL));
stats[1824]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545220407552ULL),((void*)545216854016ULL),((void*)545216821248ULL));
stats[1825]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216821248ULL));
stats[1826]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216821504ULL));
stats[1827]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216821760ULL));
stats[1828]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001827;}
stats[1829]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001828;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431823872ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001828;stats[0]++;stats[1]+=3;}
stats[1830]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,1048576UL))return 2001829;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238950400ULL),((void*)545257705984ULL),1048576UL);
stats[1831]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545217640448ULL),((void*)545238950400ULL),((void*)545216821760ULL),((void*)548072669184ULL));
stats[1832]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216290816ULL)(((void*)545216837376ULL),((void*)545217640448ULL));
stats[1833]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545232748544ULL)(((void*)545218689024ULL),((void*)545217640448ULL),((void*)545216837376ULL),((void*)545216833536ULL),((void*)545930379264ULL));
stats[1834]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233960960ULL)(((void*)545217640448ULL),((void*)545218689024ULL),((void*)545963409408ULL));
stats[1835]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233956864ULL)(((void*)545218689024ULL),((void*)545217640448ULL));
stats[1836]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545257508864ULL),((void*)545218689024ULL),((void*)545216833536ULL));
stats[1837]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001836;}
stats[1838]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001837;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431825920ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001837;stats[0]++;stats[1]+=3;}
stats[1839]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257771520ULL,786432UL))return 2001838;
stats[1840]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220407552ULL),((void*)545257771520ULL),((void*)545216833536ULL),((void*)548072660992ULL));
stats[1841]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216833536ULL),((void*)545220407552ULL));
stats[1842]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545216311296ULL)(((void*)545217640448ULL),((void*)545216854016ULL),((void*)545220407552ULL),((void*)545216833536ULL),((void*)545216827392ULL));
stats[1843]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545216837376ULL),((void*)545217640448ULL));
stats[1844]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545220407552ULL),((void*)545216837376ULL),((void*)545216824320ULL));
stats[1845]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216833536ULL));
stats[1846]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001845;}
stats[1847]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001846;}
{struct Submit submit={5,6000,0,6,0,0,18446743526431827968ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001846;stats[0]++;stats[1]+=6;}
stats[1848]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001847;}
{struct Submit submit={5,6000,0,6,0,0,18446743526431830016ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001847;stats[0]++;stats[1]+=6;}
stats[1849]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,6291456UL))return 2001848;
stats[1850]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545263997440ULL,6291456UL))return 2001849;
stats[1851]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545270288896ULL),((void*)545257705984ULL),((void*)545263997440ULL),((void*)545216833536ULL),((void*)548110860288ULL),((void*)545216821248ULL),((void*)545216821760ULL));
stats[1852]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001851;}
stats[1853]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545216821248ULL),((void*)545216821760ULL));
stats[1854]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545216833536ULL),((void*)545216821760ULL));
stats[1855]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545216833792ULL),((void*)545216821760ULL));
stats[1856]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545216823296ULL),((void*)545216821760ULL));
stats[1857]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545216823552ULL),((void*)545216821760ULL));
stats[1858]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270288896ULL)[r];unsigned b=((const unsigned*)545270288896ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001857;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431832064ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001857;stats[0]++;stats[1]+=3;}
stats[1859]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270551296ULL)[r];unsigned b=((const unsigned*)545270551296ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001858;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431834112ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001858;stats[0]++;stats[1]+=3;}
stats[1860]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270813696ULL)[r];unsigned b=((const unsigned*)545270813696ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001859;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431836160ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001859;stats[0]++;stats[1]+=3;}
stats[1861]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271076096ULL)[r];unsigned b=((const unsigned*)545271076096ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001860;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431838208ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001860;stats[0]++;stats[1]+=3;}
stats[1862]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271338496ULL)[r];unsigned b=((const unsigned*)545271338496ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001861;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431840256ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001861;stats[0]++;stats[1]+=3;}
stats[1863]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271600896ULL)[r];unsigned b=((const unsigned*)545271600896ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001862;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431842304ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001862;stats[0]++;stats[1]+=3;}
stats[1864]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257508864ULL,393216UL))return 2001863;
stats[1865]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257902080ULL,393216UL))return 2001864;
stats[1866]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258295296ULL,393216UL))return 2001865;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239539712ULL),((void*)545258295296ULL),393216UL);
stats[1867]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258688512ULL,393216UL))return 2001866;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239932928ULL),((void*)545258688512ULL),393216UL);
stats[1868]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545259081728ULL,393216UL))return 2001867;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545240326144ULL),((void*)545259081728ULL),393216UL);
stats[1869]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545259474944ULL,393216UL))return 2001868;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545240719360ULL),((void*)545259474944ULL),393216UL);
stats[1870]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545216837376ULL),((void*)545257508864ULL),((void*)545257902080ULL),((void*)545216821760ULL),((void*)545216821248ULL),((void*)548072693760ULL));
stats[1871]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545220407552ULL),((void*)545239539712ULL),((void*)545239932928ULL),((void*)545216833536ULL),((void*)545216833792ULL),((void*)548072685568ULL));
stats[1872]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545218426880ULL),((void*)545240326144ULL),((void*)545240719360ULL),((void*)545216823296ULL),((void*)545216823552ULL),((void*)548072677376ULL));
stats[1873]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545216286720ULL)(((void*)545216833536ULL),((void*)545216837376ULL),((void*)545220407552ULL),((void*)545218426880ULL));
stats[1874]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545216278528ULL)(((void*)545219213312ULL),((void*)545217640448ULL),((void*)545216837376ULL),((void*)545220407552ULL),((void*)545218426880ULL),((void*)545216833536ULL),((void*)545216830464ULL));
stats[1875]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545220407552ULL),((void*)545219213312ULL));
stats[1876]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545220407552ULL),((void*)545216821760ULL));
stats[1877]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001876;}
stats[1878]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001877;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431844352ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001877;stats[0]++;stats[1]+=3;}
stats[1879]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,131072UL))return 2001878;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545257705984ULL),131072UL);
stats[1880]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545216421888ULL),((void*)545238753280ULL),((void*)545216821760ULL),((void*)548072656896ULL));
stats[1881]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545219999744ULL),((void*)545216421888ULL),((void*)545220276480ULL),((void*)545216821504ULL));
stats[1882]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545257508864ULL),((void*)545219999744ULL),((void*)545216821248ULL));
stats[1883]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001882;}
stats[1884]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001883;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431846400ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001883;stats[0]++;stats[1]+=3;}
stats[1885]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257574912ULL,786432UL))return 2001884;
stats[1886]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545219999744ULL),((void*)545257574912ULL),((void*)545216821248ULL),((void*)548072648704ULL));
stats[1887]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216821248ULL),((void*)545219999744ULL));
stats[1888]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216299008ULL)(((void*)545216837376ULL),((void*)545219213312ULL),((void*)545219999744ULL),((void*)545216821248ULL),((void*)545216834304ULL),((void*)545216834048ULL));
stats[1889]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545217623808ULL),((void*)545216837376ULL),((void*)545216805120ULL));
stats[1890]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216805120ULL));
stats[1891]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216805376ULL));
stats[1892]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545217623808ULL),((void*)545216805632ULL));
stats[1893]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001892;}
stats[1894]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001893;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431848448ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001893;stats[0]++;stats[1]+=3;}
stats[1895]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,1048576UL))return 2001894;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238950400ULL),((void*)545257705984ULL),1048576UL);
stats[1896]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545217623808ULL),((void*)545238950400ULL),((void*)545216805632ULL),((void*)548072615936ULL));
stats[1897]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216290816ULL)(((void*)545216821248ULL),((void*)545217623808ULL));
stats[1898]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545232748544ULL)(((void*)545218672384ULL),((void*)545217623808ULL),((void*)545216821248ULL),((void*)545216817408ULL),((void*)545930379264ULL));
stats[1899]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233960960ULL)(((void*)545217623808ULL),((void*)545218672384ULL),((void*)545963409408ULL));
stats[1900]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233956864ULL)(((void*)545218672384ULL),((void*)545217623808ULL));
stats[1901]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545257508864ULL),((void*)545218672384ULL),((void*)545216817408ULL));
stats[1902]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001901;}
stats[1903]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001902;}
{struct Submit submit={5,6000,0,3,0,0,18446743524724998144ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001902;stats[0]++;stats[1]+=3;}
stats[1904]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257771520ULL,786432UL))return 2001903;
stats[1905]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545217623808ULL),((void*)545257771520ULL),((void*)545216817408ULL),((void*)548072607744ULL));
stats[1906]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216817408ULL),((void*)545217623808ULL));
stats[1907]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545216311296ULL)(((void*)545218410240ULL),((void*)545216837376ULL),((void*)545217623808ULL),((void*)545216817408ULL),((void*)545216811264ULL));
stats[1908]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545216821248ULL),((void*)545218410240ULL));
stats[1909]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545217607680ULL),((void*)545216821248ULL),((void*)545216808192ULL));
stats[1910]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545257508864ULL),((void*)545217607680ULL),((void*)545216817408ULL));
stats[1911]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001910;}
stats[1912]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001911;}
{struct Submit submit={5,6000,0,6,0,0,18446743524725000192ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001911;stats[0]++;stats[1]+=6;}
stats[1913]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001912;}
{struct Submit submit={5,6000,0,6,0,0,18446743524725002240ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001912;stats[0]++;stats[1]+=6;}
stats[1914]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,6291456UL))return 2001913;
stats[1915]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545263997440ULL,6291456UL))return 2001914;
stats[1916]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545270288896ULL),((void*)545257705984ULL),((void*)545263997440ULL),((void*)545216817408ULL),((void*)548110761984ULL),((void*)545216805120ULL),((void*)545216805632ULL));
stats[1917]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001916;}
stats[1918]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545216805120ULL),((void*)545216805632ULL));
stats[1919]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545216817408ULL),((void*)545216805632ULL));
stats[1920]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545216817664ULL),((void*)545216805632ULL));
stats[1921]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545216807168ULL),((void*)545216805632ULL));
stats[1922]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545216807424ULL),((void*)545216805632ULL));
stats[1923]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270288896ULL)[r];unsigned b=((const unsigned*)545270288896ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001922;}
{struct Submit submit={5,6000,0,3,0,0,18446743524725004288ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001922;stats[0]++;stats[1]+=3;}
stats[1924]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270551296ULL)[r];unsigned b=((const unsigned*)545270551296ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001923;}
{struct Submit submit={5,6000,0,3,0,0,18446743524725006336ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001923;stats[0]++;stats[1]+=3;}
stats[1925]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270813696ULL)[r];unsigned b=((const unsigned*)545270813696ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001924;}
{struct Submit submit={5,6000,0,3,0,0,18446743524725008384ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001924;stats[0]++;stats[1]+=3;}
stats[1926]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271076096ULL)[r];unsigned b=((const unsigned*)545271076096ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001925;}
{struct Submit submit={5,6000,0,3,0,0,18446743524725010432ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001925;stats[0]++;stats[1]+=3;}
stats[1927]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271338496ULL)[r];unsigned b=((const unsigned*)545271338496ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001926;}
{struct Submit submit={5,6000,0,3,0,0,18446743524725012480ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001926;stats[0]++;stats[1]+=3;}
stats[1928]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271600896ULL)[r];unsigned b=((const unsigned*)545271600896ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001927;}
{struct Submit submit={5,6000,0,3,0,0,18446743524725014528ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001927;stats[0]++;stats[1]+=3;}
stats[1929]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257508864ULL,393216UL))return 2001928;
stats[1930]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257902080ULL,393216UL))return 2001929;
stats[1931]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258295296ULL,393216UL))return 2001930;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239539712ULL),((void*)545258295296ULL),393216UL);
stats[1932]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258688512ULL,393216UL))return 2001931;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239932928ULL),((void*)545258688512ULL),393216UL);
stats[1933]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545259081728ULL,393216UL))return 2001932;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545240326144ULL),((void*)545259081728ULL),393216UL);
stats[1934]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545259474944ULL,393216UL))return 2001933;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545240719360ULL),((void*)545259474944ULL),393216UL);
stats[1935]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545216821248ULL),((void*)545257508864ULL),((void*)545257902080ULL),((void*)545216805632ULL),((void*)545216805120ULL),((void*)548072640512ULL));
stats[1936]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545217607680ULL),((void*)545239539712ULL),((void*)545239932928ULL),((void*)545216817408ULL),((void*)545216817664ULL),((void*)548072632320ULL));
stats[1937]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545219196672ULL),((void*)545240326144ULL),((void*)545240719360ULL),((void*)545216807168ULL),((void*)545216807424ULL),((void*)548072624128ULL));
stats[1938]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545216286720ULL)(((void*)545216817408ULL),((void*)545216821248ULL),((void*)545217607680ULL),((void*)545219196672ULL));
stats[1939]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545216278528ULL)(((void*)545219983104ULL),((void*)545218410240ULL),((void*)545216821248ULL),((void*)545217607680ULL),((void*)545219196672ULL),((void*)545216817408ULL),((void*)545216814336ULL));
stats[1940]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545216821248ULL),((void*)545219983104ULL));
stats[1941]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545216821248ULL),((void*)545216805632ULL));
stats[1942]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001941;}
stats[1943]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001942;}
{struct Submit submit={5,6000,0,3,0,0,18446743524725016576ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001942;stats[0]++;stats[1]+=3;}
stats[1944]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,131072UL))return 2001943;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545257705984ULL),131072UL);
stats[1945]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545216421888ULL),((void*)545238753280ULL),((void*)545216805632ULL),((void*)548072603648ULL));
stats[1946]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545220769536ULL),((void*)545216421888ULL),((void*)545221259520ULL),((void*)545216805376ULL));
stats[1947]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545257508864ULL),((void*)545220769536ULL),((void*)545216805120ULL));
stats[1948]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001947;}
stats[1949]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001948;}
{struct Submit submit={5,6000,0,3,0,0,18446743524725018624ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001948;stats[0]++;stats[1]+=3;}
stats[1950]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257574912ULL,786432UL))return 2001949;
stats[1951]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545216821248ULL),((void*)545257574912ULL),((void*)545216805120ULL),((void*)548072595456ULL));
stats[1952]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216805120ULL),((void*)545216821248ULL));
stats[1953]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216299008ULL)(((void*)545217607680ULL),((void*)545219983104ULL),((void*)545216821248ULL),((void*)545216805120ULL),((void*)545216818176ULL),((void*)545216817920ULL));
stats[1954]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545216805120ULL),((void*)545217607680ULL),((void*)545216788992ULL));
stats[1955]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216788992ULL));
stats[1956]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216789248ULL));
stats[1957]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545216805120ULL),((void*)545216789504ULL));
stats[1958]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001957;}
stats[1959]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001958;}
{struct Submit submit={5,6000,0,3,0,0,18446743524725020672ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001958;stats[0]++;stats[1]+=3;}
stats[1960]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,1048576UL))return 2001959;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238950400ULL),((void*)545257705984ULL),1048576UL);
stats[1961]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545218394112ULL),((void*)545238950400ULL),((void*)545216789504ULL),((void*)548072562688ULL));
stats[1962]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216290816ULL)(((void*)545216421888ULL),((void*)545218394112ULL));
stats[1963]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545232748544ULL)(((void*)545219442688ULL),((void*)545218394112ULL),((void*)545216421888ULL),((void*)545216801280ULL),((void*)545930379264ULL));
stats[1964]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233960960ULL)(((void*)545218394112ULL),((void*)545219442688ULL),((void*)545963409408ULL));
stats[1965]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233956864ULL)(((void*)545219442688ULL),((void*)545218394112ULL));
stats[1966]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545257508864ULL),((void*)545219442688ULL),((void*)545216801280ULL));
stats[1967]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001966;}
stats[1968]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001967;}
{struct Submit submit={5,6000,0,3,0,0,18446743524725022720ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001967;stats[0]++;stats[1]+=3;}
stats[1969]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257771520ULL,786432UL))return 2001968;
stats[1970]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545216805120ULL),((void*)545257771520ULL),((void*)545216801280ULL),((void*)548072554496ULL));
stats[1971]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216801280ULL),((void*)545216805120ULL));
stats[1972]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545216311296ULL)(((void*)545218394112ULL),((void*)545217607680ULL),((void*)545216805120ULL),((void*)545216801280ULL),((void*)545216795136ULL));
stats[1973]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545216805120ULL),((void*)545218394112ULL));
stats[1974]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545217591552ULL),((void*)545216805120ULL),((void*)545216792064ULL));
stats[1975]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545257508864ULL),((void*)545217591552ULL),((void*)545216801280ULL));
stats[1976]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001975;}
stats[1977]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001976;}
{struct Submit submit={5,6000,0,6,0,0,18446743524725024768ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001976;stats[0]++;stats[1]+=6;}
stats[1978]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001977;}
{struct Submit submit={5,6000,0,6,0,0,18446743524725026816ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001977;stats[0]++;stats[1]+=6;}
stats[1979]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,6291456UL))return 2001978;
stats[1980]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545263997440ULL,6291456UL))return 2001979;
stats[1981]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545270288896ULL),((void*)545257705984ULL),((void*)545263997440ULL),((void*)545216801280ULL),((void*)548074745856ULL),((void*)545216788992ULL),((void*)545216789504ULL));
stats[1982]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001981;}
stats[1983]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545216788992ULL),((void*)545216789504ULL));
stats[1984]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545216801280ULL),((void*)545216789504ULL));
stats[1985]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545216801536ULL),((void*)545216789504ULL));
stats[1986]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545216791040ULL),((void*)545216789504ULL));
stats[1987]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545216791296ULL),((void*)545216789504ULL));
stats[1988]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270288896ULL)[r];unsigned b=((const unsigned*)545270288896ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001987;}
{struct Submit submit={5,6000,0,3,0,0,18446743524725028864ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001987;stats[0]++;stats[1]+=3;}
stats[1989]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270551296ULL)[r];unsigned b=((const unsigned*)545270551296ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001988;}
{struct Submit submit={5,6000,0,3,0,0,18446743525657968640ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001988;stats[0]++;stats[1]+=3;}
stats[1990]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270813696ULL)[r];unsigned b=((const unsigned*)545270813696ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001989;}
{struct Submit submit={5,6000,0,3,0,0,18446743525657970688ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001989;stats[0]++;stats[1]+=3;}
stats[1991]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271076096ULL)[r];unsigned b=((const unsigned*)545271076096ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001990;}
{struct Submit submit={5,6000,0,3,0,0,18446743525657972736ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001990;stats[0]++;stats[1]+=3;}
stats[1992]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271338496ULL)[r];unsigned b=((const unsigned*)545271338496ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001991;}
{struct Submit submit={5,6000,0,3,0,0,18446743525657974784ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001991;stats[0]++;stats[1]+=3;}
stats[1993]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271600896ULL)[r];unsigned b=((const unsigned*)545271600896ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001992;}
{struct Submit submit={5,6000,0,3,0,0,18446743525657976832ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001992;stats[0]++;stats[1]+=3;}
stats[1994]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257508864ULL,393216UL))return 2001993;
stats[1995]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257902080ULL,393216UL))return 2001994;
stats[1996]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258295296ULL,393216UL))return 2001995;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239539712ULL),((void*)545258295296ULL),393216UL);
stats[1997]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258688512ULL,393216UL))return 2001996;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239932928ULL),((void*)545258688512ULL),393216UL);
stats[1998]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545259081728ULL,393216UL))return 2001997;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545240326144ULL),((void*)545259081728ULL),393216UL);
stats[1999]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545259474944ULL,393216UL))return 2001998;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545240719360ULL),((void*)545259474944ULL),393216UL);
stats[2000]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545216805120ULL),((void*)545257508864ULL),((void*)545257902080ULL),((void*)545216789504ULL),((void*)545216788992ULL),((void*)548072587264ULL));
stats[2001]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545217591552ULL),((void*)545239539712ULL),((void*)545239932928ULL),((void*)545216801280ULL),((void*)545216801536ULL),((void*)548072579072ULL));
stats[2002]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545219180544ULL),((void*)545240326144ULL),((void*)545240719360ULL),((void*)545216791040ULL),((void*)545216791296ULL),((void*)548072570880ULL));
stats[2003]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545216286720ULL)(((void*)545216801280ULL),((void*)545216805120ULL),((void*)545217591552ULL),((void*)545219180544ULL));
stats[2004]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545216278528ULL)(((void*)545219966976ULL),((void*)545218394112ULL),((void*)545216805120ULL),((void*)545217591552ULL),((void*)545219180544ULL),((void*)545216801280ULL),((void*)545216798208ULL));
stats[2005]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545216805120ULL),((void*)545219966976ULL));
stats[2006]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545216805120ULL),((void*)545216789504ULL));
stats[2007]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002006;}
stats[2008]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002007;}
{struct Submit submit={5,6000,0,3,0,0,18446743525657978880ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002007;stats[0]++;stats[1]+=3;}
stats[2009]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,131072UL))return 2002008;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545257705984ULL),131072UL);
stats[2010]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545216421888ULL),((void*)545238753280ULL),((void*)545216789504ULL),((void*)548072550400ULL));
stats[2011]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545220753408ULL),((void*)545216421888ULL),((void*)545221390592ULL),((void*)545216789248ULL));
stats[2012]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545257508864ULL),((void*)545220753408ULL),((void*)545216788992ULL));
stats[2013]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002012;}
stats[2014]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002013;}
{struct Submit submit={5,6000,0,3,0,0,18446743525657980928ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002013;stats[0]++;stats[1]+=3;}
stats[2015]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257574912ULL,786432UL))return 2002014;
stats[2016]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545216805120ULL),((void*)545257574912ULL),((void*)545216788992ULL),((void*)548072542208ULL));
stats[2017]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216788992ULL),((void*)545216805120ULL));
stats[2018]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216299008ULL)(((void*)545217591552ULL),((void*)545219966976ULL),((void*)545216805120ULL),((void*)545216788992ULL),((void*)545216802048ULL),((void*)545216801792ULL));
stats[2019]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545216788992ULL),((void*)545217591552ULL),((void*)545216772864ULL));
stats[2020]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216772864ULL));
stats[2021]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216773120ULL));
stats[2022]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545216788992ULL),((void*)545216773376ULL));
stats[2023]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002022;}
stats[2024]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002023;}
{struct Submit submit={5,6000,0,3,0,0,18446743525657982976ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002023;stats[0]++;stats[1]+=3;}
stats[2025]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,1048576UL))return 2002024;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238950400ULL),((void*)545257705984ULL),1048576UL);
stats[2026]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545218377984ULL),((void*)545238950400ULL),((void*)545216773376ULL),((void*)548072509440ULL));
stats[2027]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216290816ULL)(((void*)545216421888ULL),((void*)545218377984ULL));
stats[2028]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545232748544ULL)(((void*)545219426560ULL),((void*)545218377984ULL),((void*)545216421888ULL),((void*)545216785152ULL),((void*)545930379264ULL));
stats[2029]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233960960ULL)(((void*)545218377984ULL),((void*)545219426560ULL),((void*)545963409408ULL));
stats[2030]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233956864ULL)(((void*)545219426560ULL),((void*)545218377984ULL));
stats[2031]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545257508864ULL),((void*)545219426560ULL),((void*)545216785152ULL));
stats[2032]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002031;}
stats[2033]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002032;}
{struct Submit submit={5,6000,0,3,0,0,18446743525657985024ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002032;stats[0]++;stats[1]+=3;}
stats[2034]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257771520ULL,786432UL))return 2002033;
stats[2035]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545216788992ULL),((void*)545257771520ULL),((void*)545216785152ULL),((void*)548072501248ULL));
stats[2036]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216785152ULL),((void*)545216788992ULL));
stats[2037]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545216311296ULL)(((void*)545218377984ULL),((void*)545217591552ULL),((void*)545216788992ULL),((void*)545216785152ULL),((void*)545216779008ULL));
stats[2038]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545216788992ULL),((void*)545218377984ULL));
stats[2039]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545217575424ULL),((void*)545216788992ULL),((void*)545216775936ULL));
stats[2040]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545257508864ULL),((void*)545217575424ULL),((void*)545216785152ULL));
stats[2041]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002040;}
stats[2042]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002041;}
{struct Submit submit={5,6000,0,6,0,0,18446743525657987072ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002041;stats[0]++;stats[1]+=6;}
stats[2043]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002042;}
{struct Submit submit={5,6000,0,6,0,0,18446743525657989120ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002042;stats[0]++;stats[1]+=6;}
stats[2044]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,6291456UL))return 2002043;
stats[2045]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545263997440ULL,6291456UL))return 2002044;
stats[2046]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545270288896ULL),((void*)545257705984ULL),((void*)545263997440ULL),((void*)545216785152ULL),((void*)548074647552ULL),((void*)545216772864ULL),((void*)545216773376ULL));
stats[2047]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002046;}
stats[2048]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545216772864ULL),((void*)545216773376ULL));
stats[2049]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545216785152ULL),((void*)545216773376ULL));
stats[2050]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545216785408ULL),((void*)545216773376ULL));
stats[2051]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545216774912ULL),((void*)545216773376ULL));
stats[2052]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545216775168ULL),((void*)545216773376ULL));
stats[2053]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270288896ULL)[r];unsigned b=((const unsigned*)545270288896ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002052;}
{struct Submit submit={5,6000,0,3,0,0,18446743525657991168ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002052;stats[0]++;stats[1]+=3;}
stats[2054]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270551296ULL)[r];unsigned b=((const unsigned*)545270551296ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002053;}
{struct Submit submit={5,6000,0,3,0,0,18446743525657993216ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002053;stats[0]++;stats[1]+=3;}
stats[2055]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270813696ULL)[r];unsigned b=((const unsigned*)545270813696ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002054;}
{struct Submit submit={5,6000,0,3,0,0,18446743525657995264ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002054;stats[0]++;stats[1]+=3;}
stats[2056]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271076096ULL)[r];unsigned b=((const unsigned*)545271076096ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002055;}
{struct Submit submit={5,6000,0,3,0,0,18446743525657997312ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002055;stats[0]++;stats[1]+=3;}
stats[2057]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271338496ULL)[r];unsigned b=((const unsigned*)545271338496ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002056;}
{struct Submit submit={5,6000,0,3,0,0,18446743525657999360ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002056;stats[0]++;stats[1]+=3;}
stats[2058]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271600896ULL)[r];unsigned b=((const unsigned*)545271600896ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002057;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362663424ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002057;stats[0]++;stats[1]+=3;}
stats[2059]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257508864ULL,393216UL))return 2002058;
stats[2060]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257902080ULL,393216UL))return 2002059;
stats[2061]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258295296ULL,393216UL))return 2002060;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239539712ULL),((void*)545258295296ULL),393216UL);
stats[2062]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258688512ULL,393216UL))return 2002061;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239932928ULL),((void*)545258688512ULL),393216UL);
stats[2063]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545259081728ULL,393216UL))return 2002062;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545240326144ULL),((void*)545259081728ULL),393216UL);
stats[2064]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545259474944ULL,393216UL))return 2002063;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545240719360ULL),((void*)545259474944ULL),393216UL);
stats[2065]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545216788992ULL),((void*)545257508864ULL),((void*)545257902080ULL),((void*)545216773376ULL),((void*)545216772864ULL),((void*)548072534016ULL));
stats[2066]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545217575424ULL),((void*)545239539712ULL),((void*)545239932928ULL),((void*)545216785152ULL),((void*)545216785408ULL),((void*)548072525824ULL));
stats[2067]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545219164416ULL),((void*)545240326144ULL),((void*)545240719360ULL),((void*)545216774912ULL),((void*)545216775168ULL),((void*)548072517632ULL));
stats[2068]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545216286720ULL)(((void*)545216785152ULL),((void*)545216788992ULL),((void*)545217575424ULL),((void*)545219164416ULL));
stats[2069]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545216278528ULL)(((void*)545219950848ULL),((void*)545218377984ULL),((void*)545216788992ULL),((void*)545217575424ULL),((void*)545219164416ULL),((void*)545216785152ULL),((void*)545216782080ULL));
stats[2070]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545216788992ULL),((void*)545219950848ULL));
stats[2071]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545216788992ULL),((void*)545216773376ULL));
stats[2072]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002071;}
stats[2073]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002072;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362665472ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002072;stats[0]++;stats[1]+=3;}
stats[2074]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,131072UL))return 2002073;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545257705984ULL),131072UL);
stats[2075]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545216421888ULL),((void*)545238753280ULL),((void*)545216773376ULL),((void*)548072497152ULL));
stats[2076]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545220737280ULL),((void*)545216421888ULL),((void*)545221521664ULL),((void*)545216773120ULL));
stats[2077]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545257508864ULL),((void*)545220737280ULL),((void*)545216772864ULL));
stats[2078]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002077;}
stats[2079]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002078;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362667520ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002078;stats[0]++;stats[1]+=3;}
stats[2080]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257574912ULL,786432UL))return 2002079;
stats[2081]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220737280ULL),((void*)545257574912ULL),((void*)545216772864ULL),((void*)548072488960ULL));
stats[2082]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216772864ULL),((void*)545220737280ULL));
stats[2083]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216299008ULL)(((void*)545216788992ULL),((void*)545219950848ULL),((void*)545220737280ULL),((void*)545216772864ULL),((void*)545216785920ULL),((void*)545216785664ULL));
stats[2084]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545217575424ULL),((void*)545216788992ULL),((void*)545216756224ULL));
stats[2085]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216756224ULL));
stats[2086]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216756480ULL));
stats[2087]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545217575424ULL),((void*)545216756736ULL));
stats[2088]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002087;}
stats[2089]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002088;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362669568ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002088;stats[0]++;stats[1]+=3;}
stats[2090]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,2097152UL))return 2002089;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238950400ULL),((void*)545257705984ULL),2097152UL);
stats[2091]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232273408ULL)(((void*)545217575424ULL),((void*)545238950400ULL),((void*)545216756736ULL),((void*)548072435712ULL));
stats[2092]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216274432ULL)(((void*)545216772864ULL),((void*)545217575424ULL));
stats[2093]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545232265216ULL)(((void*)545222439168ULL),((void*)545217575424ULL),((void*)545216772864ULL),((void*)545216768512ULL),((void*)545546043392ULL));
stats[2094]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233563648ULL)(((void*)545217575424ULL),((void*)545222439168ULL),((void*)545962360832ULL));
stats[2095]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233559552ULL)(((void*)545219672576ULL),((void*)545217575424ULL));
stats[2096]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233555456ULL)(((void*)545222439168ULL),((void*)545217575424ULL));
stats[2097]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545257508864ULL),((void*)545219672576ULL),((void*)545216768512ULL));
stats[2098]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545257771264ULL),((void*)545222439168ULL),((void*)545216768768ULL));
stats[2099]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002098;}
stats[2100]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,262400ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002099;}
stats[2101]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002100;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362671616ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002100;stats[0]++;stats[1]+=3;}
stats[2102]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545257771264ULL)[r];unsigned b=((const unsigned*)545257771264ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002101;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362673664ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002101;stats[0]++;stats[1]+=3;}
stats[2103]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258033664ULL,393216UL))return 2002102;
stats[2104]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258426880ULL,393216UL))return 2002103;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545258426880ULL),393216UL);
stats[2105]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545217575424ULL),((void*)545258033664ULL),((void*)545238753280ULL),((void*)545216768512ULL),((void*)545216768768ULL),((void*)548072427520ULL));
stats[2106]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216768512ULL),((void*)545217575424ULL));
stats[2107]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545216311296ULL)(((void*)545218361856ULL),((void*)545216788992ULL),((void*)545217575424ULL),((void*)545216768512ULL),((void*)545216762368ULL));
stats[2108]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545216772864ULL),((void*)545218361856ULL));
stats[2109]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545217559296ULL),((void*)545216772864ULL),((void*)545216759296ULL));
stats[2110]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545257508864ULL),((void*)545217559296ULL),((void*)545216768512ULL));
stats[2111]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002110;}
stats[2112]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002111;}
{struct Submit submit={5,6000,0,6,0,0,18446743525362675712ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002111;stats[0]++;stats[1]+=6;}
stats[2113]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002112;}
{struct Submit submit={5,6000,0,6,0,0,18446743525362677760ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002112;stats[0]++;stats[1]+=6;}
stats[2114]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,6291456UL))return 2002113;
stats[2115]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545263997440ULL,6291456UL))return 2002114;
stats[2116]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545270288896ULL),((void*)545257705984ULL),((void*)545263997440ULL),((void*)545216768512ULL),((void*)548074549248ULL),((void*)545216756224ULL),((void*)545216756736ULL));
stats[2117]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002116;}
stats[2118]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545216756224ULL),((void*)545216756736ULL));
stats[2119]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545216768512ULL),((void*)545216756736ULL));
stats[2120]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545216768768ULL),((void*)545216756736ULL));
stats[2121]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545216769024ULL),((void*)545216756736ULL));
stats[2122]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545216769280ULL),((void*)545216756736ULL));
stats[2123]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270288896ULL)[r];unsigned b=((const unsigned*)545270288896ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002122;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362679808ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002122;stats[0]++;stats[1]+=3;}
stats[2124]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270551296ULL)[r];unsigned b=((const unsigned*)545270551296ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002123;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362681856ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002123;stats[0]++;stats[1]+=3;}
stats[2125]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270813696ULL)[r];unsigned b=((const unsigned*)545270813696ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002124;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362683904ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002124;stats[0]++;stats[1]+=3;}
stats[2126]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271076096ULL)[r];unsigned b=((const unsigned*)545271076096ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002125;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362685952ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002125;stats[0]++;stats[1]+=3;}
stats[2127]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271338496ULL)[r];unsigned b=((const unsigned*)545271338496ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002126;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362688000ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002126;stats[0]++;stats[1]+=3;}
stats[2128]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271600896ULL)[r];unsigned b=((const unsigned*)545271600896ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002127;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362690048ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002127;stats[0]++;stats[1]+=3;}
stats[2129]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257508864ULL,393216UL))return 2002128;
stats[2130]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257902080ULL,393216UL))return 2002129;
stats[2131]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258295296ULL,393216UL))return 2002130;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239539712ULL),((void*)545258295296ULL),393216UL);
stats[2132]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258688512ULL,393216UL))return 2002131;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239932928ULL),((void*)545258688512ULL),393216UL);
stats[2133]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545259081728ULL,393216UL))return 2002132;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545240326144ULL),((void*)545259081728ULL),393216UL);
stats[2134]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545259474944ULL,393216UL))return 2002133;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545240719360ULL),((void*)545259474944ULL),393216UL);
stats[2135]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545216772864ULL),((void*)545257508864ULL),((void*)545257902080ULL),((void*)545216756736ULL),((void*)545216756224ULL),((void*)548072480768ULL));
stats[2136]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545217559296ULL),((void*)545239539712ULL),((void*)545239932928ULL),((void*)545216768512ULL),((void*)545216768768ULL),((void*)548072472576ULL));
stats[2137]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545219148288ULL),((void*)545240326144ULL),((void*)545240719360ULL),((void*)545216769024ULL),((void*)545216769280ULL),((void*)548072452096ULL));
stats[2138]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545216286720ULL)(((void*)545216768512ULL),((void*)545216772864ULL),((void*)545217559296ULL),((void*)545219148288ULL));
stats[2139]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545216278528ULL)(((void*)545219934720ULL),((void*)545218361856ULL),((void*)545216772864ULL),((void*)545217559296ULL),((void*)545219148288ULL),((void*)545216768512ULL),((void*)545216765440ULL));
stats[2140]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545220721152ULL),((void*)545219934720ULL));
stats[2141]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545220721152ULL),((void*)545216756736ULL));
stats[2142]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002141;}
stats[2143]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002142;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362692096ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002142;stats[0]++;stats[1]+=3;}
stats[2144]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,131072UL))return 2002143;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545257705984ULL),131072UL);
stats[2145]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545216421888ULL),((void*)545238753280ULL),((void*)545216756736ULL),((void*)548072468480ULL));
stats[2146]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545220721152ULL),((void*)545216421888ULL),((void*)545221652736ULL),((void*)545216756480ULL));
stats[2147]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545257508864ULL),((void*)545220721152ULL),((void*)545216756224ULL));
stats[2148]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002147;}
stats[2149]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002148;}
{struct Submit submit={5,6000,0,3,0,0,18446743525362694144ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002148;stats[0]++;stats[1]+=3;}
stats[2150]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257574912ULL,786432UL))return 2002149;
stats[2151]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220721152ULL),((void*)545257574912ULL),((void*)545216756224ULL),((void*)548072419328ULL));
stats[2152]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216756224ULL),((void*)545220721152ULL));
stats[2153]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216299008ULL)(((void*)545216772864ULL),((void*)545219934720ULL),((void*)545220721152ULL),((void*)545216756224ULL),((void*)545216769792ULL),((void*)545216769536ULL));
stats[2154]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545217559296ULL),((void*)545216772864ULL),((void*)545216740096ULL));
stats[2155]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216740096ULL));
stats[2156]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216740352ULL));
stats[2157]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545217559296ULL),((void*)545216740608ULL));
stats[2158]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002157;}
stats[2159]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002158;}
{struct Submit submit={5,6000,0,3,0,0,18446743525985583104ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002158;stats[0]++;stats[1]+=3;}
stats[2160]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,1048576UL))return 2002159;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238950400ULL),((void*)545257705984ULL),1048576UL);
stats[2161]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545217559296ULL),((void*)545238950400ULL),((void*)545216740608ULL),((void*)548072386560ULL));
stats[2162]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216290816ULL)(((void*)545216756224ULL),((void*)545217559296ULL));
stats[2163]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545232748544ULL)(((void*)545218607872ULL),((void*)545217559296ULL),((void*)545216756224ULL),((void*)545216752384ULL),((void*)545930379264ULL));
stats[2164]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233960960ULL)(((void*)545217559296ULL),((void*)545218607872ULL),((void*)545963409408ULL));
stats[2165]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233956864ULL)(((void*)545218607872ULL),((void*)545217559296ULL));
stats[2166]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545257508864ULL),((void*)545218607872ULL),((void*)545216752384ULL));
stats[2167]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002166;}
stats[2168]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002167;}
{struct Submit submit={5,6000,0,3,0,0,18446743525985585152ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002167;stats[0]++;stats[1]+=3;}
stats[2169]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257771520ULL,786432UL))return 2002168;
stats[2170]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545217559296ULL),((void*)545257771520ULL),((void*)545216752384ULL),((void*)548072378368ULL));
stats[2171]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216752384ULL),((void*)545217559296ULL));
stats[2172]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545216311296ULL)(((void*)545218345728ULL),((void*)545216772864ULL),((void*)545217559296ULL),((void*)545216752384ULL),((void*)545216746240ULL));
stats[2173]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545216756224ULL),((void*)545218345728ULL));
stats[2174]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545217542656ULL),((void*)545216756224ULL),((void*)545216743168ULL));
stats[2175]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545257508864ULL),((void*)545217542656ULL),((void*)545216752384ULL));
stats[2176]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002175;}
stats[2177]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002176;}
{struct Submit submit={5,6000,0,6,0,0,18446743525985587200ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002176;stats[0]++;stats[1]+=6;}
stats[2178]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002177;}
{struct Submit submit={5,6000,0,6,0,0,18446743525985589248ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002177;stats[0]++;stats[1]+=6;}
stats[2179]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,6291456UL))return 2002178;
stats[2180]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545263997440ULL,6291456UL))return 2002179;
stats[2181]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545270288896ULL),((void*)545257705984ULL),((void*)545263997440ULL),((void*)545216752384ULL),((void*)548074450944ULL),((void*)545216740096ULL),((void*)545216740608ULL));
stats[2182]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002181;}
stats[2183]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545216740096ULL),((void*)545216740608ULL));
stats[2184]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545216752384ULL),((void*)545216740608ULL));
stats[2185]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545216752640ULL),((void*)545216740608ULL));
stats[2186]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545216742144ULL),((void*)545216740608ULL));
stats[2187]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545216742400ULL),((void*)545216740608ULL));
stats[2188]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270288896ULL)[r];unsigned b=((const unsigned*)545270288896ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002187;}
{struct Submit submit={5,6000,0,3,0,0,18446743525985591296ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002187;stats[0]++;stats[1]+=3;}
stats[2189]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270551296ULL)[r];unsigned b=((const unsigned*)545270551296ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002188;}
{struct Submit submit={5,6000,0,3,0,0,18446743525985593344ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002188;stats[0]++;stats[1]+=3;}
stats[2190]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270813696ULL)[r];unsigned b=((const unsigned*)545270813696ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002189;}
{struct Submit submit={5,6000,0,3,0,0,18446743525985595392ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002189;stats[0]++;stats[1]+=3;}
stats[2191]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271076096ULL)[r];unsigned b=((const unsigned*)545271076096ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002190;}
{struct Submit submit={5,6000,0,3,0,0,18446743525985597440ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002190;stats[0]++;stats[1]+=3;}
stats[2192]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271338496ULL)[r];unsigned b=((const unsigned*)545271338496ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002191;}
{struct Submit submit={5,6000,0,3,0,0,18446743525985599488ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002191;stats[0]++;stats[1]+=3;}
stats[2193]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271600896ULL)[r];unsigned b=((const unsigned*)545271600896ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002192;}
{struct Submit submit={5,6000,0,3,0,0,18446743525985601536ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002192;stats[0]++;stats[1]+=3;}
stats[2194]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257508864ULL,393216UL))return 2002193;
stats[2195]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257902080ULL,393216UL))return 2002194;
stats[2196]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258295296ULL,393216UL))return 2002195;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239539712ULL),((void*)545258295296ULL),393216UL);
stats[2197]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258688512ULL,393216UL))return 2002196;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239932928ULL),((void*)545258688512ULL),393216UL);
stats[2198]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545259081728ULL,393216UL))return 2002197;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545240326144ULL),((void*)545259081728ULL),393216UL);
stats[2199]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545259474944ULL,393216UL))return 2002198;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545240719360ULL),((void*)545259474944ULL),393216UL);
stats[2200]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545216756224ULL),((void*)545257508864ULL),((void*)545257902080ULL),((void*)545216740608ULL),((void*)545216740096ULL),((void*)548072411136ULL));
stats[2201]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545217542656ULL),((void*)545239539712ULL),((void*)545239932928ULL),((void*)545216752384ULL),((void*)545216752640ULL),((void*)548072402944ULL));
stats[2202]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545219132160ULL),((void*)545240326144ULL),((void*)545240719360ULL),((void*)545216742144ULL),((void*)545216742400ULL),((void*)548072394752ULL));
stats[2203]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545216286720ULL)(((void*)545216752384ULL),((void*)545216756224ULL),((void*)545217542656ULL),((void*)545219132160ULL));
stats[2204]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545216278528ULL)(((void*)545219918592ULL),((void*)545218345728ULL),((void*)545216756224ULL),((void*)545217542656ULL),((void*)545219132160ULL),((void*)545216752384ULL),((void*)545216749312ULL));
stats[2205]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545220705024ULL),((void*)545219918592ULL));
stats[2206]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545220705024ULL),((void*)545216740608ULL));
stats[2207]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002206;}
stats[2208]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002207;}
{struct Submit submit={5,6000,0,3,0,0,18446743525985603584ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002207;stats[0]++;stats[1]+=3;}
stats[2209]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,131072UL))return 2002208;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545257705984ULL),131072UL);
stats[2210]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545216421888ULL),((void*)545238753280ULL),((void*)545216740608ULL),((void*)548072374272ULL));
stats[2211]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545220705024ULL),((void*)545216421888ULL),((void*)545221783808ULL),((void*)545216740352ULL));
stats[2212]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545257508864ULL),((void*)545220705024ULL),((void*)545216740096ULL));
stats[2213]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002212;}
stats[2214]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002213;}
{struct Submit submit={5,6000,0,3,0,0,18446743525985605632ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002213;stats[0]++;stats[1]+=3;}
stats[2215]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257574912ULL,786432UL))return 2002214;
stats[2216]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220705024ULL),((void*)545257574912ULL),((void*)545216740096ULL),((void*)548072366080ULL));
stats[2217]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216740096ULL),((void*)545220705024ULL));
stats[2218]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216299008ULL)(((void*)545216756224ULL),((void*)545219918592ULL),((void*)545220705024ULL),((void*)545216740096ULL),((void*)545216753152ULL),((void*)545216752896ULL));
stats[2219]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545217542656ULL),((void*)545216756224ULL),((void*)545216723968ULL));
stats[2220]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216723968ULL));
stats[2221]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216724224ULL));
stats[2222]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545217542656ULL),((void*)545216724480ULL));
stats[2223]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002222;}
stats[2224]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002223;}
{struct Submit submit={5,6000,0,3,0,0,18446743525985607680ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002223;stats[0]++;stats[1]+=3;}
stats[2225]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,1048576UL))return 2002224;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238950400ULL),((void*)545257705984ULL),1048576UL);
stats[2226]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545217542656ULL),((void*)545238950400ULL),((void*)545216724480ULL),((void*)548072333312ULL));
stats[2227]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216290816ULL)(((void*)545216740096ULL),((void*)545217542656ULL));
stats[2228]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545232748544ULL)(((void*)545218591232ULL),((void*)545217542656ULL),((void*)545216740096ULL),((void*)545216736256ULL),((void*)545930379264ULL));
stats[2229]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233960960ULL)(((void*)545217542656ULL),((void*)545218591232ULL),((void*)545963409408ULL));
stats[2230]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233956864ULL)(((void*)545218591232ULL),((void*)545217542656ULL));
stats[2231]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545257508864ULL),((void*)545218591232ULL),((void*)545216736256ULL));
stats[2232]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002231;}
stats[2233]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002232;}
{struct Submit submit={5,6000,0,3,0,0,18446743525985609728ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002232;stats[0]++;stats[1]+=3;}
stats[2234]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257771520ULL,786432UL))return 2002233;
stats[2235]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545217542656ULL),((void*)545257771520ULL),((void*)545216736256ULL),((void*)548072325120ULL));
stats[2236]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216736256ULL),((void*)545217542656ULL));
stats[2237]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545216311296ULL)(((void*)545218329088ULL),((void*)545216756224ULL),((void*)545217542656ULL),((void*)545216736256ULL),((void*)545216730112ULL));
stats[2238]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545216740096ULL),((void*)545218329088ULL));
stats[2239]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545217526528ULL),((void*)545216740096ULL),((void*)545216727040ULL));
stats[2240]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545257508864ULL),((void*)545217526528ULL),((void*)545216736256ULL));
stats[2241]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002240;}
stats[2242]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002241;}
{struct Submit submit={5,6000,0,6,0,0,18446743525985611776ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002241;stats[0]++;stats[1]+=6;}
stats[2243]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002242;}
{struct Submit submit={5,6000,0,6,0,0,18446743525985613824ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002242;stats[0]++;stats[1]+=6;}
stats[2244]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,6291456UL))return 2002243;
stats[2245]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545263997440ULL,6291456UL))return 2002244;
stats[2246]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545270288896ULL),((void*)545257705984ULL),((void*)545263997440ULL),((void*)545216736256ULL),((void*)548074352640ULL),((void*)545216723968ULL),((void*)545216724480ULL));
stats[2247]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002246;}
stats[2248]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545216723968ULL),((void*)545216724480ULL));
stats[2249]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545216736256ULL),((void*)545216724480ULL));
stats[2250]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545216736512ULL),((void*)545216724480ULL));
stats[2251]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545216726016ULL),((void*)545216724480ULL));
stats[2252]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545216726272ULL),((void*)545216724480ULL));
stats[2253]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270288896ULL)[r];unsigned b=((const unsigned*)545270288896ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002252;}
{struct Submit submit={5,6000,0,3,0,0,18446743524133634048ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002252;stats[0]++;stats[1]+=3;}
stats[2254]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270551296ULL)[r];unsigned b=((const unsigned*)545270551296ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002253;}
{struct Submit submit={5,6000,0,3,0,0,18446743524133636096ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002253;stats[0]++;stats[1]+=3;}
stats[2255]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270813696ULL)[r];unsigned b=((const unsigned*)545270813696ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002254;}
{struct Submit submit={5,6000,0,3,0,0,18446743524133638144ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002254;stats[0]++;stats[1]+=3;}
stats[2256]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271076096ULL)[r];unsigned b=((const unsigned*)545271076096ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002255;}
{struct Submit submit={5,6000,0,3,0,0,18446743524133640192ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002255;stats[0]++;stats[1]+=3;}
stats[2257]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271338496ULL)[r];unsigned b=((const unsigned*)545271338496ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002256;}
{struct Submit submit={5,6000,0,3,0,0,18446743524133642240ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002256;stats[0]++;stats[1]+=3;}
stats[2258]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271600896ULL)[r];unsigned b=((const unsigned*)545271600896ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002257;}
{struct Submit submit={5,6000,0,3,0,0,18446743524133644288ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002257;stats[0]++;stats[1]+=3;}
stats[2259]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257508864ULL,393216UL))return 2002258;
stats[2260]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257902080ULL,393216UL))return 2002259;
stats[2261]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258295296ULL,393216UL))return 2002260;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239539712ULL),((void*)545258295296ULL),393216UL);
stats[2262]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258688512ULL,393216UL))return 2002261;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239932928ULL),((void*)545258688512ULL),393216UL);
stats[2263]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545259081728ULL,393216UL))return 2002262;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545240326144ULL),((void*)545259081728ULL),393216UL);
stats[2264]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545259474944ULL,393216UL))return 2002263;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545240719360ULL),((void*)545259474944ULL),393216UL);
stats[2265]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545216740096ULL),((void*)545257508864ULL),((void*)545257902080ULL),((void*)545216724480ULL),((void*)545216723968ULL),((void*)548072357888ULL));
stats[2266]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545217526528ULL),((void*)545239539712ULL),((void*)545239932928ULL),((void*)545216736256ULL),((void*)545216736512ULL),((void*)548072349696ULL));
stats[2267]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545219115520ULL),((void*)545240326144ULL),((void*)545240719360ULL),((void*)545216726016ULL),((void*)545216726272ULL),((void*)548072341504ULL));
stats[2268]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545216286720ULL)(((void*)545216736256ULL),((void*)545216740096ULL),((void*)545217526528ULL),((void*)545219115520ULL));
stats[2269]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545216278528ULL)(((void*)545219901952ULL),((void*)545218329088ULL),((void*)545216740096ULL),((void*)545217526528ULL),((void*)545219115520ULL),((void*)545216736256ULL),((void*)545216733184ULL));
stats[2270]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545220688384ULL),((void*)545219901952ULL));
stats[2271]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545220688384ULL),((void*)545216724480ULL));
stats[2272]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002271;}
stats[2273]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002272;}
{struct Submit submit={5,6000,0,3,0,0,18446743524133646336ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002272;stats[0]++;stats[1]+=3;}
stats[2274]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,131072UL))return 2002273;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545257705984ULL),131072UL);
stats[2275]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545216421888ULL),((void*)545238753280ULL),((void*)545216724480ULL),((void*)548072321024ULL));
stats[2276]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545220688384ULL),((void*)545216421888ULL),((void*)545221914880ULL),((void*)545216724224ULL));
stats[2277]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545257508864ULL),((void*)545220688384ULL),((void*)545216723968ULL));
stats[2278]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002277;}
stats[2279]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002278;}
{struct Submit submit={5,6000,0,3,0,0,18446743524133648384ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002278;stats[0]++;stats[1]+=3;}
stats[2280]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257574912ULL,786432UL))return 2002279;
stats[2281]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220688384ULL),((void*)545257574912ULL),((void*)545216723968ULL),((void*)548072312832ULL));
stats[2282]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216723968ULL),((void*)545220688384ULL));
stats[2283]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216299008ULL)(((void*)545216740096ULL),((void*)545219901952ULL),((void*)545220688384ULL),((void*)545216723968ULL),((void*)545216737024ULL),((void*)545216736768ULL));
stats[2284]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545217526528ULL),((void*)545216740096ULL),((void*)545216707840ULL));
stats[2285]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216707840ULL));
stats[2286]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216708096ULL));
stats[2287]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545217526528ULL),((void*)545216708352ULL));
stats[2288]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002287;}
stats[2289]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002288;}
{struct Submit submit={5,6000,0,3,0,0,18446743524133650432ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002288;stats[0]++;stats[1]+=3;}
stats[2290]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,1048576UL))return 2002289;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238950400ULL),((void*)545257705984ULL),1048576UL);
stats[2291]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545217526528ULL),((void*)545238950400ULL),((void*)545216708352ULL),((void*)548072280064ULL));
stats[2292]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216290816ULL)(((void*)545216723968ULL),((void*)545217526528ULL));
stats[2293]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545232748544ULL)(((void*)545218575104ULL),((void*)545217526528ULL),((void*)545216723968ULL),((void*)545216720128ULL),((void*)545930379264ULL));
stats[2294]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233960960ULL)(((void*)545217526528ULL),((void*)545218575104ULL),((void*)545963409408ULL));
stats[2295]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233956864ULL)(((void*)545218575104ULL),((void*)545217526528ULL));
stats[2296]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545257508864ULL),((void*)545218575104ULL),((void*)545216720128ULL));
stats[2297]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002296;}
stats[2298]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002297;}
{struct Submit submit={5,6000,0,3,0,0,18446743524133652480ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002297;stats[0]++;stats[1]+=3;}
stats[2299]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257771520ULL,786432UL))return 2002298;
stats[2300]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545217526528ULL),((void*)545257771520ULL),((void*)545216720128ULL),((void*)548072271872ULL));
stats[2301]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216720128ULL),((void*)545217526528ULL));
stats[2302]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545216311296ULL)(((void*)545218312960ULL),((void*)545216740096ULL),((void*)545217526528ULL),((void*)545216720128ULL),((void*)545216713984ULL));
stats[2303]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545216723968ULL),((void*)545218312960ULL));
stats[2304]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545217510400ULL),((void*)545216723968ULL),((void*)545216710912ULL));
stats[2305]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545257508864ULL),((void*)545217510400ULL),((void*)545216720128ULL));
stats[2306]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002305;}
stats[2307]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002306;}
{struct Submit submit={5,6000,0,6,0,0,18446743524133654528ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002306;stats[0]++;stats[1]+=6;}
stats[2308]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002307;}
{struct Submit submit={5,6000,0,6,0,0,18446743524133656576ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002307;stats[0]++;stats[1]+=6;}
stats[2309]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,6291456UL))return 2002308;
stats[2310]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545263997440ULL,6291456UL))return 2002309;
stats[2311]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545270288896ULL),((void*)545257705984ULL),((void*)545263997440ULL),((void*)545216720128ULL),((void*)548074254336ULL),((void*)545216707840ULL),((void*)545216708352ULL));
stats[2312]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002311;}
stats[2313]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545216707840ULL),((void*)545216708352ULL));
stats[2314]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545216720128ULL),((void*)545216708352ULL));
stats[2315]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545216720384ULL),((void*)545216708352ULL));
stats[2316]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545216709888ULL),((void*)545216708352ULL));
stats[2317]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545216710144ULL),((void*)545216708352ULL));
stats[2318]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270288896ULL)[r];unsigned b=((const unsigned*)545270288896ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002317;}
{struct Submit submit={5,6000,0,3,0,0,18446743524133658624ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002317;stats[0]++;stats[1]+=3;}
stats[2319]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270551296ULL)[r];unsigned b=((const unsigned*)545270551296ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002318;}
{struct Submit submit={5,6000,0,3,0,0,18446743524133660672ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002318;stats[0]++;stats[1]+=3;}
stats[2320]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270813696ULL)[r];unsigned b=((const unsigned*)545270813696ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002319;}
{struct Submit submit={5,6000,0,3,0,0,18446743524133662720ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002319;stats[0]++;stats[1]+=3;}
stats[2321]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271076096ULL)[r];unsigned b=((const unsigned*)545271076096ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002320;}
{struct Submit submit={5,6000,0,3,0,0,18446743524133664768ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002320;stats[0]++;stats[1]+=3;}
stats[2322]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271338496ULL)[r];unsigned b=((const unsigned*)545271338496ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002321;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204314624ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002321;stats[0]++;stats[1]+=3;}
stats[2323]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271600896ULL)[r];unsigned b=((const unsigned*)545271600896ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002322;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204316672ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002322;stats[0]++;stats[1]+=3;}
stats[2324]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257508864ULL,393216UL))return 2002323;
stats[2325]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257902080ULL,393216UL))return 2002324;
stats[2326]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258295296ULL,393216UL))return 2002325;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239539712ULL),((void*)545258295296ULL),393216UL);
stats[2327]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258688512ULL,393216UL))return 2002326;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239932928ULL),((void*)545258688512ULL),393216UL);
stats[2328]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545259081728ULL,393216UL))return 2002327;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545240326144ULL),((void*)545259081728ULL),393216UL);
stats[2329]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545259474944ULL,393216UL))return 2002328;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545240719360ULL),((void*)545259474944ULL),393216UL);
stats[2330]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545216723968ULL),((void*)545257508864ULL),((void*)545257902080ULL),((void*)545216708352ULL),((void*)545216707840ULL),((void*)548072304640ULL));
stats[2331]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545217510400ULL),((void*)545239539712ULL),((void*)545239932928ULL),((void*)545216720128ULL),((void*)545216720384ULL),((void*)548072296448ULL));
stats[2332]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545219099392ULL),((void*)545240326144ULL),((void*)545240719360ULL),((void*)545216709888ULL),((void*)545216710144ULL),((void*)548072288256ULL));
stats[2333]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545216286720ULL)(((void*)545216720128ULL),((void*)545216723968ULL),((void*)545217510400ULL),((void*)545219099392ULL));
stats[2334]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545216278528ULL)(((void*)545219885824ULL),((void*)545218312960ULL),((void*)545216723968ULL),((void*)545217510400ULL),((void*)545219099392ULL),((void*)545216720128ULL),((void*)545216717056ULL));
stats[2335]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545220672256ULL),((void*)545219885824ULL));
stats[2336]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545220672256ULL),((void*)545216708352ULL));
stats[2337]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002336;}
stats[2338]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002337;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204318720ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002337;stats[0]++;stats[1]+=3;}
stats[2339]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,131072UL))return 2002338;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545257705984ULL),131072UL);
stats[2340]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545216421888ULL),((void*)545238753280ULL),((void*)545216708352ULL),((void*)548072267776ULL));
stats[2341]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545220672256ULL),((void*)545216421888ULL),((void*)545222045952ULL),((void*)545216708096ULL));
stats[2342]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545257508864ULL),((void*)545220672256ULL),((void*)545216707840ULL));
stats[2343]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002342;}
stats[2344]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002343;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204320768ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002343;stats[0]++;stats[1]+=3;}
stats[2345]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257574912ULL,786432UL))return 2002344;
stats[2346]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220672256ULL),((void*)545257574912ULL),((void*)545216707840ULL),((void*)548072259584ULL));
stats[2347]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216707840ULL),((void*)545220672256ULL));
stats[2348]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216299008ULL)(((void*)545216723968ULL),((void*)545219885824ULL),((void*)545220672256ULL),((void*)545216707840ULL),((void*)545216720896ULL),((void*)545216720640ULL));
stats[2349]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545217510400ULL),((void*)545216723968ULL),((void*)545216691712ULL));
stats[2350]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216691712ULL));
stats[2351]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545216691968ULL));
stats[2352]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545217510400ULL),((void*)545216692224ULL));
stats[2353]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002352;}
stats[2354]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002353;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204322816ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002353;stats[0]++;stats[1]+=3;}
stats[2355]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,1048576UL))return 2002354;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238950400ULL),((void*)545257705984ULL),1048576UL);
stats[2356]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232756736ULL)(((void*)545217510400ULL),((void*)545238950400ULL),((void*)545216692224ULL),((void*)548072226816ULL));
stats[2357]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216290816ULL)(((void*)545216707840ULL),((void*)545217510400ULL));
stats[2358]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545232748544ULL)(((void*)545218558976ULL),((void*)545217510400ULL),((void*)545216707840ULL),((void*)545216704000ULL),((void*)545930379264ULL));
stats[2359]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233960960ULL)(((void*)545217510400ULL),((void*)545218558976ULL),((void*)545963409408ULL));
stats[2360]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233956864ULL)(((void*)545218558976ULL),((void*)545217510400ULL));
stats[2361]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233952768ULL)(((void*)545257508864ULL),((void*)545218558976ULL),((void*)545216704000ULL));
stats[2362]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,262656ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002361;}
stats[2363]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002362;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204324864ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002362;stats[0]++;stats[1]+=3;}
stats[2364]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257771520ULL,786432UL))return 2002363;
stats[2365]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545217510400ULL),((void*)545257771520ULL),((void*)545216704000ULL),((void*)548072218624ULL));
stats[2366]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216704000ULL),((void*)545217510400ULL));
stats[2367]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545216311296ULL)(((void*)545218296832ULL),((void*)545216723968ULL),((void*)545217510400ULL),((void*)545216704000ULL),((void*)545216697856ULL));
stats[2368]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545216707840ULL),((void*)545218296832ULL));
stats[2369]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545217494272ULL),((void*)545216707840ULL),((void*)545216694784ULL));
stats[2370]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545257508864ULL),((void*)545217494272ULL),((void*)545216704000ULL));
stats[2371]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002370;}
stats[2372]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002371;}
{struct Submit submit={5,6000,0,6,0,0,18446743524204326912ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002371;stats[0]++;stats[1]+=6;}
stats[2373]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002372;}
{struct Submit submit={5,6000,0,6,0,0,18446743524204328960ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002372;stats[0]++;stats[1]+=6;}
stats[2374]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,6291456UL))return 2002373;
stats[2375]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545263997440ULL,6291456UL))return 2002374;
stats[2376]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545270288896ULL),((void*)545257705984ULL),((void*)545263997440ULL),((void*)545216704000ULL),((void*)548074156032ULL),((void*)545216691712ULL),((void*)545216692224ULL));
stats[2377]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002376;}
stats[2378]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545216691712ULL),((void*)545216692224ULL));
stats[2379]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545216704000ULL),((void*)545216692224ULL));
stats[2380]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545216704256ULL),((void*)545216692224ULL));
stats[2381]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545216693760ULL),((void*)545216692224ULL));
stats[2382]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545216694016ULL),((void*)545216692224ULL));
stats[2383]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270288896ULL)[r];unsigned b=((const unsigned*)545270288896ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002382;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204331008ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002382;stats[0]++;stats[1]+=3;}
stats[2384]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270551296ULL)[r];unsigned b=((const unsigned*)545270551296ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002383;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204333056ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002383;stats[0]++;stats[1]+=3;}
stats[2385]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270813696ULL)[r];unsigned b=((const unsigned*)545270813696ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002384;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204335104ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002384;stats[0]++;stats[1]+=3;}
stats[2386]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271076096ULL)[r];unsigned b=((const unsigned*)545271076096ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002385;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204337152ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002385;stats[0]++;stats[1]+=3;}
stats[2387]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271338496ULL)[r];unsigned b=((const unsigned*)545271338496ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002386;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204339200ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002386;stats[0]++;stats[1]+=3;}
stats[2388]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271600896ULL)[r];unsigned b=((const unsigned*)545271600896ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002387;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204341248ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002387;stats[0]++;stats[1]+=3;}
stats[2389]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257508864ULL,393216UL))return 2002388;
stats[2390]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257902080ULL,393216UL))return 2002389;
stats[2391]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258295296ULL,393216UL))return 2002390;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239539712ULL),((void*)545258295296ULL),393216UL);
stats[2392]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258688512ULL,393216UL))return 2002391;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239932928ULL),((void*)545258688512ULL),393216UL);
stats[2393]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545259081728ULL,393216UL))return 2002392;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545240326144ULL),((void*)545259081728ULL),393216UL);
stats[2394]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545259474944ULL,393216UL))return 2002393;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545240719360ULL),((void*)545259474944ULL),393216UL);
stats[2395]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545216707840ULL),((void*)545257508864ULL),((void*)545257902080ULL),((void*)545216692224ULL),((void*)545216691712ULL),((void*)548072251392ULL));
stats[2396]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545217494272ULL),((void*)545239539712ULL),((void*)545239932928ULL),((void*)545216704000ULL),((void*)545216704256ULL),((void*)548072243200ULL));
stats[2397]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545219083264ULL),((void*)545240326144ULL),((void*)545240719360ULL),((void*)545216693760ULL),((void*)545216694016ULL),((void*)548072235008ULL));
stats[2398]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545216286720ULL)(((void*)545216704000ULL),((void*)545216707840ULL),((void*)545217494272ULL),((void*)545219083264ULL));
stats[2399]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545216278528ULL)(((void*)545219869696ULL),((void*)545218296832ULL),((void*)545216707840ULL),((void*)545217494272ULL),((void*)545219083264ULL),((void*)545216704000ULL),((void*)545216700928ULL));
stats[2400]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545220656128ULL),((void*)545219869696ULL));
stats[2401]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545220656128ULL),((void*)545216692224ULL));
stats[2402]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002401;}
stats[2403]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002402;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204343296ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002402;stats[0]++;stats[1]+=3;}
stats[2404]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,131072UL))return 2002403;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545257705984ULL),131072UL);
stats[2405]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545216421888ULL),((void*)545238753280ULL),((void*)545216692224ULL),((void*)548072214528ULL));
stats[2406]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545220656128ULL),((void*)545216421888ULL),((void*)545222177024ULL),((void*)545216691968ULL));
stats[2407]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545257508864ULL),((void*)545220656128ULL),((void*)545216691712ULL));
stats[2408]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002407;}
stats[2409]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002408;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204345344ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002408;stats[0]++;stats[1]+=3;}
stats[2410]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257574912ULL,786432UL))return 2002409;
stats[2411]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545220656128ULL),((void*)545257574912ULL),((void*)545216691712ULL),((void*)548072206336ULL));
stats[2412]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216691712ULL),((void*)545220656128ULL));
stats[2413]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216299008ULL)(((void*)545221442560ULL),((void*)545219869696ULL),((void*)545220656128ULL),((void*)545216691712ULL),((void*)545216704768ULL),((void*)545216704512ULL));
stats[2414]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545216691712ULL),((void*)545221442560ULL),((void*)545216675072ULL));
stats[2415]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545222228992ULL));
stats[2416]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545287409664ULL)(((void*)545222229248ULL));
stats[2417]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545216691712ULL),((void*)545222229504ULL));
stats[2418]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002417;}
stats[2419]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002418;}
{struct Submit submit={5,6000,0,3,0,0,18446743524130619392ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002418;stats[0]++;stats[1]+=3;}
stats[2420]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,2097152UL))return 2002419;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238950400ULL),((void*)545257705984ULL),2097152UL);
stats[2421]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545232273408ULL)(((void*)545216691712ULL),((void*)545238950400ULL),((void*)545222229504ULL),((void*)548072165376ULL));
stats[2422]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216274432ULL)(((void*)545222229504ULL),((void*)545216691712ULL));
stats[2423]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545232265216ULL)(((void*)545218788864ULL),((void*)545216691712ULL),((void*)545222229504ULL),((void*)545216687360ULL),((void*)545546043392ULL));
stats[2424]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233563648ULL)(((void*)545216691712ULL),((void*)545218788864ULL),((void*)545962360832ULL));
stats[2425]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233559552ULL)(((void*)545218788864ULL),((void*)545216691712ULL));
stats[2426]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233555456ULL)(((void*)545219837440ULL),((void*)545216691712ULL));
stats[2427]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545257508864ULL),((void*)545218788864ULL),((void*)545216687360ULL));
stats[2428]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233551360ULL)(((void*)545257771264ULL),((void*)545219837440ULL),((void*)545216687616ULL));
stats[2429]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002428;}
stats[2430]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,262400ULL,262400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002429;}
stats[2431]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002430;}
{struct Submit submit={5,6000,0,3,0,0,18446743524130621440ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002430;stats[0]++;stats[1]+=3;}
stats[2432]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545257771264ULL)[r];unsigned b=((const unsigned*)545257771264ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002431;}
{struct Submit submit={5,6000,0,3,0,0,18446743524130623488ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002431;stats[0]++;stats[1]+=3;}
stats[2433]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258033664ULL,393216UL))return 2002432;
stats[2434]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258426880ULL,393216UL))return 2002433;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545258426880ULL),393216UL);
stats[2435]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545216691712ULL),((void*)545258033664ULL),((void*)545238753280ULL),((void*)545216687360ULL),((void*)545216687616ULL),((void*)548072157184ULL));
stats[2436]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216687360ULL),((void*)545216691712ULL));
stats[2437]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545216311296ULL)(((void*)545217478144ULL),((void*)545221442560ULL),((void*)545216691712ULL),((void*)545216687360ULL),((void*)545216681216ULL));
stats[2438]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545216691712ULL),((void*)545217478144ULL));
stats[2439]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545234006016ULL)(((void*)545218264576ULL),((void*)545216691712ULL),((void*)545216678144ULL));
stats[2440]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233924096ULL)(((void*)545257508864ULL),((void*)545218264576ULL),((void*)545216687360ULL));
stats[2441]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002440;}
stats[2442]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002441;}
{struct Submit submit={5,6000,0,6,0,0,18446743524130625536ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002441;stats[0]++;stats[1]+=6;}
stats[2443]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002442;}
{struct Submit submit={5,6000,0,6,0,0,18446743524130627584ULL,0,0,0,7,-1,{0,0,0,0,0,2,2,2,4,2}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002442;stats[0]++;stats[1]+=6;}
stats[2444]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,6291456UL))return 2002443;
stats[2445]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545263997440ULL,6291456UL))return 2002444;
stats[2446]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545232699392ULL)(((void*)545270288896ULL),((void*)545257705984ULL),((void*)545263997440ULL),((void*)545216687360ULL),((void*)548074057728ULL),((void*)545222228992ULL),((void*)545222229504ULL));
stats[2447]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,12780032ULL,1574400ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002446;}
stats[2448]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232695296ULL)(((void*)545216687360ULL),((void*)545222229504ULL));
stats[2449]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232691200ULL)(((void*)545216687616ULL),((void*)545222229504ULL));
stats[2450]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232687104ULL)(((void*)545216687872ULL),((void*)545222229504ULL));
stats[2451]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232683008ULL)(((void*)545216688128ULL),((void*)545222229504ULL));
stats[2452]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545232678912ULL)(((void*)545222231040ULL),((void*)545222229504ULL));
stats[2453]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270288896ULL)[r];unsigned b=((const unsigned*)545270288896ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002452;}
{struct Submit submit={5,6000,0,3,0,0,18446743524130629632ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002452;stats[0]++;stats[1]+=3;}
stats[2454]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270551296ULL)[r];unsigned b=((const unsigned*)545270551296ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002453;}
{struct Submit submit={5,6000,0,3,0,0,18446743524130631680ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002453;stats[0]++;stats[1]+=3;}
stats[2455]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545270813696ULL)[r];unsigned b=((const unsigned*)545270813696ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002454;}
{struct Submit submit={5,6000,0,3,0,0,18446743524130633728ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002454;stats[0]++;stats[1]+=3;}
stats[2456]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271076096ULL)[r];unsigned b=((const unsigned*)545271076096ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002455;}
{struct Submit submit={5,6000,0,3,0,0,18446743524130635776ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002455;stats[0]++;stats[1]+=3;}
stats[2457]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271338496ULL)[r];unsigned b=((const unsigned*)545271338496ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002456;}
{struct Submit submit={5,6000,0,3,0,0,18446743524130637824ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002456;stats[0]++;stats[1]+=3;}
stats[2458]=now()-begin;}
{U64 begin=now();
for(int r=0;r<64;r++){float s=((const float*)545271600896ULL)[r];unsigned b=((const unsigned*)545271600896ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002457;}
{struct Submit submit={5,6000,0,3,0,0,18446743524130639872ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002457;stats[0]++;stats[1]+=3;}
stats[2459]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257508864ULL,393216UL))return 2002458;
stats[2460]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257902080ULL,393216UL))return 2002459;
stats[2461]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258295296ULL,393216UL))return 2002460;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239539712ULL),((void*)545258295296ULL),393216UL);
stats[2462]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258688512ULL,393216UL))return 2002461;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239932928ULL),((void*)545258688512ULL),393216UL);
stats[2463]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545259081728ULL,393216UL))return 2002462;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545240326144ULL),((void*)545259081728ULL),393216UL);
stats[2464]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545259474944ULL,393216UL))return 2002463;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545240719360ULL),((void*)545259474944ULL),393216UL);
stats[2465]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545216691712ULL),((void*)545257508864ULL),((void*)545257902080ULL),((void*)545222229504ULL),((void*)545216687360ULL),((void*)548072198144ULL));
stats[2466]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545218264576ULL),((void*)545239539712ULL),((void*)545239932928ULL),((void*)545216687616ULL),((void*)545216687872ULL),((void*)548072189952ULL));
stats[2467]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545233858560ULL)(((void*)545219051008ULL),((void*)545240326144ULL),((void*)545240719360ULL),((void*)545216688128ULL),((void*)545222231040ULL),((void*)548072181760ULL));
stats[2468]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545216286720ULL)(((void*)545216687360ULL),((void*)545216691712ULL),((void*)545218264576ULL),((void*)545219051008ULL));
stats[2469]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))545216278528ULL)(((void*)545219837440ULL),((void*)545217478144ULL),((void*)545216691712ULL),((void*)545218264576ULL),((void*)545219051008ULL),((void*)545216687360ULL),((void*)545216684288ULL));
stats[2470]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545233928192ULL)(((void*)545220623872ULL),((void*)545219837440ULL));
stats[2471]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545271865344ULL)(((void*)545257508864ULL),((void*)545220623872ULL),((void*)545222229504ULL));
stats[2472]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,197120ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002471;}
stats[2473]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002472;}
{struct Submit submit={5,6000,0,3,0,0,18446743524130641920ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002472;stats[0]++;stats[1]+=3;}
stats[2474]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257705984ULL,131072UL))return 2002473;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238753280ULL),((void*)545257705984ULL),131072UL);
stats[2475]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233838080ULL)(((void*)545216421888ULL),((void*)545238753280ULL),((void*)545222229504ULL),((void*)548072153088ULL));
stats[2476]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233833984ULL)(((void*)545216552960ULL),((void*)545216421888ULL),((void*)545222308096ULL),((void*)545222229248ULL));
stats[2477]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545233829888ULL)(((void*)545257508864ULL),((void*)545216552960ULL),((void*)545216684032ULL));
stats[2478]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,66048ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002477;}
stats[2479]=now()-begin;}
{U64 begin=now();
for(int r=0;r<128;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002478;}
{struct Submit submit={5,6000,0,3,0,0,18446743524130643968ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002478;stats[0]++;stats[1]+=3;}
stats[2480]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257574912ULL,786432UL))return 2002479;
stats[2481]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545233940480ULL)(((void*)545216691712ULL),((void*)545257574912ULL),((void*)545216684032ULL),((void*)548072144896ULL));
stats[2482]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545216315392ULL)(((void*)545216421888ULL),((void*)545216691712ULL));
stats[2483]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))545216299008ULL)(((void*)545217478144ULL),((void*)545219837440ULL),((void*)545216691712ULL),((void*)545216421888ULL),((void*)545216688640ULL),((void*)545216688384ULL));
stats[2484]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545230532608ULL)(((void*)545216421888ULL),((void*)545217478144ULL));
stats[2485]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545230528512ULL)(((void*)545216422144ULL),((void*)545217478144ULL),((void*)545216421888ULL),((void*)538041762176ULL));
stats[2486]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545257508864ULL),((void*)545216422144ULL),((void*)545216421888ULL));
stats[2487]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545257510656ULL),((void*)545216422144ULL),((void*)545216428288ULL));
stats[2488]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545257512448ULL),((void*)545216422144ULL),((void*)545216428544ULL));
stats[2489]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545257514240ULL),((void*)545216422144ULL),((void*)545216428800ULL));
stats[2490]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545257516032ULL),((void*)545216422144ULL),((void*)545216429056ULL));
stats[2491]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545257517824ULL),((void*)545216422144ULL),((void*)545216429312ULL));
stats[2492]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545257519616ULL),((void*)545216422144ULL),((void*)545216429568ULL));
stats[2493]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545257521408ULL),((void*)545216422144ULL),((void*)545216429824ULL));
stats[2494]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545257523200ULL),((void*)545216422144ULL),((void*)545216430080ULL));
stats[2495]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545257524992ULL),((void*)545216422144ULL),((void*)545216430336ULL));
stats[2496]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545257526784ULL),((void*)545216422144ULL),((void*)545216430592ULL));
stats[2497]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002496;}
stats[2498]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,1792ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002497;}
stats[2499]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,3584ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002498;}
stats[2500]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,5376ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002499;}
stats[2501]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,7168ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002500;}
stats[2502]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,8960ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002501;}
stats[2503]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,10752ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002502;}
stats[2504]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,12544ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002503;}
stats[2505]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,14336ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002504;}
stats[2506]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,16128ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002505;}
stats[2507]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524328888320ULL,17920ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002506;}
stats[2508]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545257508864ULL)[r];unsigned b=((const unsigned*)545257508864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002507;}
{struct Submit submit={5,6000,0,3,0,0,18446743525656645632ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002507;stats[0]++;stats[1]+=3;}
stats[2509]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545257510656ULL)[r];unsigned b=((const unsigned*)545257510656ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002508;}
{struct Submit submit={5,6000,0,3,0,0,18446743525656647680ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002508;stats[0]++;stats[1]+=3;}
stats[2510]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545257512448ULL)[r];unsigned b=((const unsigned*)545257512448ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002509;}
{struct Submit submit={5,6000,0,3,0,0,18446743525656649728ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002509;stats[0]++;stats[1]+=3;}
stats[2511]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545257514240ULL)[r];unsigned b=((const unsigned*)545257514240ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002510;}
{struct Submit submit={5,6000,0,3,0,0,18446743525656651776ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002510;stats[0]++;stats[1]+=3;}
stats[2512]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545257516032ULL)[r];unsigned b=((const unsigned*)545257516032ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002511;}
{struct Submit submit={5,6000,0,3,0,0,18446743525656653824ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002511;stats[0]++;stats[1]+=3;}
stats[2513]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545257517824ULL)[r];unsigned b=((const unsigned*)545257517824ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002512;}
{struct Submit submit={5,6000,0,3,0,0,18446743525656655872ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002512;stats[0]++;stats[1]+=3;}
stats[2514]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545257519616ULL)[r];unsigned b=((const unsigned*)545257519616ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002513;}
{struct Submit submit={5,6000,0,3,0,0,18446743525656640512ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002513;stats[0]++;stats[1]+=3;}
stats[2515]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545257521408ULL)[r];unsigned b=((const unsigned*)545257521408ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002514;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344473088ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002514;stats[0]++;stats[1]+=3;}
stats[2516]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545257523200ULL)[r];unsigned b=((const unsigned*)545257523200ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002515;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344475136ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002515;stats[0]++;stats[1]+=3;}
stats[2517]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545257524992ULL)[r];unsigned b=((const unsigned*)545257524992ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002516;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344477184ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002516;stats[0]++;stats[1]+=3;}
stats[2518]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545257526784ULL)[r];unsigned b=((const unsigned*)545257526784ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002517;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344479232ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002517;stats[0]++;stats[1]+=3;}
stats[2519]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257528576ULL,98304UL))return 2002518;
stats[2520]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257626880ULL,98304UL))return 2002519;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238871296ULL),((void*)545257626880ULL),98304UL);
stats[2521]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257725184ULL,98304UL))return 2002520;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545238969600ULL),((void*)545257725184ULL),98304UL);
stats[2522]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257823488ULL,98304UL))return 2002521;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239067904ULL),((void*)545257823488ULL),98304UL);
stats[2523]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545257921792ULL,98304UL))return 2002522;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239166208ULL),((void*)545257921792ULL),98304UL);
stats[2524]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258020096ULL,98304UL))return 2002523;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239264512ULL),((void*)545258020096ULL),98304UL);
stats[2525]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258118400ULL,98304UL))return 2002524;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239362816ULL),((void*)545258118400ULL),98304UL);
stats[2526]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258216704ULL,98304UL))return 2002525;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239461120ULL),((void*)545258216704ULL),98304UL);
stats[2527]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258315008ULL,98304UL))return 2002526;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239559424ULL),((void*)545258315008ULL),98304UL);
stats[2528]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258413312ULL,98304UL))return 2002527;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239657728ULL),((void*)545258413312ULL),98304UL);
stats[2529]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545258511616ULL,65536UL))return 2002528;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545239756032ULL),((void*)545258511616ULL),65536UL);
stats[2530]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545216430848ULL),((void*)545257528576ULL),((void*)545216421888ULL),((void*)548071968768ULL));
stats[2531]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545216529152ULL),((void*)545238871296ULL),((void*)545216428288ULL),((void*)548071870464ULL));
stats[2532]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545216627456ULL),((void*)545238969600ULL),((void*)545216428544ULL),((void*)548071772160ULL));
stats[2533]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545216725760ULL),((void*)545239067904ULL),((void*)545216428800ULL),((void*)548069228544ULL));
stats[2534]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545216824064ULL),((void*)545239166208ULL),((void*)545216429056ULL),((void*)548069130240ULL));
stats[2535]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545216922368ULL),((void*)545239264512ULL),((void*)545216429312ULL),((void*)548069031936ULL));
stats[2536]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545217020672ULL),((void*)545239362816ULL),((void*)545216429568ULL),((void*)548068933632ULL));
stats[2537]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545217118976ULL),((void*)545239461120ULL),((void*)545216429824ULL),((void*)548065673216ULL));
stats[2538]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545217217280ULL),((void*)545239559424ULL),((void*)545216430080ULL),((void*)548065574912ULL));
stats[2539]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545217315584ULL),((void*)545239657728ULL),((void*)545216430336ULL),((void*)548065476608ULL));
stats[2540]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))546423812096ULL)(((void*)545217413888ULL),((void*)545239756032ULL),((void*)545216430592ULL),((void*)548071706624ULL));
stats[2541]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*,void*,void*,void*,void*,void*))546423808000ULL)(((void*)545217479424ULL),((void*)545216430848ULL),((void*)545216529152ULL),((void*)545216627456ULL),((void*)545216725760ULL),((void*)545216824064ULL),((void*)545216922368ULL),((void*)545217020672ULL),((void*)545217118976ULL),((void*)545217217280ULL),((void*)545217315584ULL),((void*)545217413888ULL));
stats[2542]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545535815680ULL)(((void*)545216421888ULL),((void*)545217479424ULL));
stats[2543]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))546093142016ULL)(((void*)546498527232ULL),((void*)545216421888ULL));
stats[2544]=now()-begin;}
return 0;}