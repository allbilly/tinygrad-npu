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
}static inline U64 now(void){long ts[2];((int(*)(int,void*))548221634704ULL)(1,ts);return (U64)ts[0]*1000000000ULL+ts[1];}int replay(long long value0,long long value1,unsigned long long *stats) { stats[0]=stats[1]=0;
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545533706240ULL));
stats[2]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545533706496ULL));
stats[3]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545992798208ULL)(((void*)545533706752ULL),value1);
stats[4]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533707008ULL),((void*)541508294432ULL));
stats[5]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533710080ULL),((void*)541535458080ULL));
stats[6]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533713152ULL),((void*)541545909056ULL));
stats[7]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533716224ULL),((void*)541545915200ULL));
stats[8]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545533719296ULL),((void*)541514985248ULL));
stats[9]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545533719808ULL),((void*)541508293408ULL));
stats[10]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545533720320ULL),((void*)541545909024ULL));
stats[11]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533720576ULL),((void*)541545921344ULL));
stats[12]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533723648ULL),((void*)541469824768ULL));
stats[13]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533726720ULL),((void*)541496988416ULL));
stats[14]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533729792ULL),((void*)541507439392ULL));
stats[15]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533732864ULL),((void*)541507445536ULL));
stats[16]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545533735936ULL),((void*)541476515584ULL));
stats[17]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545533736448ULL),((void*)541469823744ULL));
stats[18]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545533736960ULL),((void*)541507439360ULL));
stats[19]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533737216ULL),((void*)541507451680ULL));
stats[20]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533740288ULL),((void*)541431355104ULL));
stats[21]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533743360ULL),((void*)541458518752ULL));
stats[22]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533746432ULL),((void*)541468969728ULL));
stats[23]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533749504ULL),((void*)541468975872ULL));
stats[24]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545533752576ULL),((void*)541438045920ULL));
stats[25]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545533753088ULL),((void*)541431354080ULL));
stats[26]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545533753600ULL),((void*)541468969696ULL));
stats[27]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533753856ULL),((void*)541468982016ULL));
stats[28]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533756928ULL),((void*)541392885440ULL));
stats[29]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533760000ULL),((void*)541420049088ULL));
stats[30]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533763072ULL),((void*)541430500064ULL));
stats[31]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533766144ULL),((void*)541430506208ULL));
stats[32]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545533769216ULL),((void*)541399576256ULL));
stats[33]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545533769728ULL),((void*)541392884416ULL));
stats[34]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545533770240ULL),((void*)541430500032ULL));
stats[35]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533770496ULL),((void*)541430512352ULL));
stats[36]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533773568ULL),((void*)541347312288ULL));
stats[37]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533776640ULL),((void*)541381579424ULL));
stats[38]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533779712ULL),((void*)541392030400ULL));
stats[39]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533782784ULL),((void*)541392036544ULL));
stats[40]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545533785856ULL),((void*)541360687776ULL));
stats[41]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545533786880ULL),((void*)541347310240ULL));
stats[42]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545533787904ULL),((void*)541392030368ULL));
stats[43]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533788160ULL),((void*)541392042688ULL));
stats[44]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533791232ULL),((void*)541308423808ULL));
stats[45]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533794304ULL),((void*)541335587456ULL));
stats[46]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533797376ULL),((void*)541346038432ULL));
stats[47]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533800448ULL),((void*)541346044576ULL));
stats[48]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545533803520ULL),((void*)541315114624ULL));
stats[49]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545533804032ULL),((void*)541308422784ULL));
stats[50]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545533804544ULL),((void*)541346038400ULL));
stats[51]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533804800ULL),((void*)541346050720ULL));
stats[52]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533807872ULL),((void*)541269954144ULL));
stats[53]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533810944ULL),((void*)541297117792ULL));
stats[54]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533814016ULL),((void*)541307568768ULL));
stats[55]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533817088ULL),((void*)541307574912ULL));
stats[56]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545533820160ULL),((void*)541276644960ULL));
stats[57]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545533820672ULL),((void*)541269953120ULL));
stats[58]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545533821184ULL),((void*)541307568736ULL));
stats[59]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533821440ULL),((void*)541307581056ULL));
stats[60]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533824512ULL),((void*)541231484480ULL));
stats[61]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533827584ULL),((void*)541258648128ULL));
stats[62]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533830656ULL),((void*)541269099104ULL));
stats[63]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533833728ULL),((void*)541269105248ULL));
stats[64]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545533836800ULL),((void*)541238175296ULL));
stats[65]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545533837312ULL),((void*)541231483456ULL));
stats[66]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545533837824ULL),((void*)541269099072ULL));
stats[67]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533838080ULL),((void*)541269111392ULL));
stats[68]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533841152ULL),((void*)541193014816ULL));
stats[69]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533844224ULL),((void*)541220178464ULL));
stats[70]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533847296ULL),((void*)541230629440ULL));
stats[71]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533850368ULL),((void*)541230635584ULL));
stats[72]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545533853440ULL),((void*)541199705632ULL));
stats[73]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545533853952ULL),((void*)541193013792ULL));
stats[74]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545533854464ULL),((void*)541230629408ULL));
stats[75]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533854720ULL),((void*)541230641728ULL));
stats[76]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533857792ULL),((void*)541147441664ULL));
stats[77]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533860864ULL),((void*)541181708800ULL));
stats[78]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533863936ULL),((void*)541192159776ULL));
stats[79]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533867008ULL),((void*)541192165920ULL));
stats[80]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545533870080ULL),((void*)541160817152ULL));
stats[81]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545533871104ULL),((void*)541147439616ULL));
stats[82]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545533872128ULL),((void*)541192159744ULL));
stats[83]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533872384ULL),((void*)541192172064ULL));
stats[84]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533875456ULL),((void*)541108553184ULL));
stats[85]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533878528ULL),((void*)541135716832ULL));
stats[86]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533881600ULL),((void*)541146167808ULL));
stats[87]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533884672ULL),((void*)541146173952ULL));
stats[88]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545533887744ULL),((void*)541115244000ULL));
stats[89]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545533888256ULL),((void*)541108552160ULL));
stats[90]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545533888768ULL),((void*)541146167776ULL));
stats[91]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533889024ULL),((void*)541146180096ULL));
stats[92]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533892096ULL),((void*)541070083520ULL));
stats[93]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533895168ULL),((void*)541097247168ULL));
stats[94]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533898240ULL),((void*)541107698144ULL));
stats[95]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533901312ULL),((void*)541107704288ULL));
stats[96]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545533904384ULL),((void*)541076774336ULL));
stats[97]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545533904896ULL),((void*)541070082496ULL));
stats[98]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545533905408ULL),((void*)541107698112ULL));
stats[99]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533905664ULL),((void*)541107710432ULL));
stats[100]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533908736ULL),((void*)541031613856ULL));
stats[101]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533911808ULL),((void*)541058777504ULL));
stats[102]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533914880ULL),((void*)541069228480ULL));
stats[103]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533917952ULL),((void*)541069234624ULL));
stats[104]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545533921024ULL),((void*)541038304672ULL));
stats[105]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545533921536ULL),((void*)541031612832ULL));
stats[106]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545533922048ULL),((void*)541069228448ULL));
stats[107]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533922304ULL),((void*)541069240768ULL));
stats[108]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533925376ULL),((void*)540993144192ULL));
stats[109]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533928448ULL),((void*)541020307840ULL));
stats[110]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533931520ULL),((void*)541030758816ULL));
stats[111]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533934592ULL),((void*)541030764960ULL));
stats[112]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545533937664ULL),((void*)540999835008ULL));
stats[113]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545533938176ULL),((void*)540993143168ULL));
stats[114]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545533938688ULL),((void*)541030758784ULL));
stats[115]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533938944ULL),((void*)541030771104ULL));
stats[116]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533942016ULL),((void*)541547182912ULL));
stats[117]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533945088ULL),((void*)541581450048ULL));
stats[118]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533948160ULL),((void*)541591901024ULL));
stats[119]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533951232ULL),((void*)541591907168ULL));
stats[120]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545533954304ULL),((void*)541560558400ULL));
stats[121]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545533955328ULL),((void*)541547180864ULL));
stats[122]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545533956352ULL),((void*)541591900992ULL));
stats[123]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533956608ULL),((void*)541591913312ULL));
stats[124]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533959680ULL),((void*)542918204864ULL));
stats[125]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533962752ULL),((void*)542972526016ULL));
stats[126]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533965824ULL),((void*)542993004000ULL));
stats[127]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533968896ULL),((void*)542993010144ULL));
stats[128]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545533971968ULL),((void*)542931580352ULL));
stats[129]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545533972992ULL),((void*)542993003968ULL));
stats[130]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533973248ULL),((void*)542993016288ULL));
stats[131]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533976320ULL),((void*)542849235360ULL));
stats[132]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533979392ULL),((void*)542896453024ULL));
stats[133]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533982464ULL),((void*)542916931008ULL));
stats[134]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533985536ULL),((void*)542916937152ULL));
stats[135]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545533988608ULL),((void*)542855926176ULL));
stats[136]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545533989120ULL),((void*)542916930976ULL));
stats[137]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533989376ULL),((void*)542916943296ULL));
stats[138]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533992448ULL),((void*)542780684672ULL));
stats[139]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533995520ULL),((void*)542827902336ULL));
stats[140]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545533998592ULL),((void*)542848380320ULL));
stats[141]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534001664ULL),((void*)542848386464ULL));
stats[142]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545534004736ULL),((void*)542787375488ULL));
stats[143]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545534005248ULL),((void*)542848380288ULL));
stats[144]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534005504ULL),((void*)542848392608ULL));
stats[145]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534008576ULL),((void*)542712133984ULL));
stats[146]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534011648ULL),((void*)542759351648ULL));
stats[147]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534014720ULL),((void*)542779829632ULL));
stats[148]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534017792ULL),((void*)542779835776ULL));
stats[149]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545534020864ULL),((void*)542718824800ULL));
stats[150]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545534021376ULL),((void*)542779829600ULL));
stats[151]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534021632ULL),((void*)542779841920ULL));
stats[152]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534024704ULL),((void*)542643583296ULL));
stats[153]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534027776ULL),((void*)542690800960ULL));
stats[154]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534030848ULL),((void*)542711278944ULL));
stats[155]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534033920ULL),((void*)542711285088ULL));
stats[156]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545534036992ULL),((void*)542650274112ULL));
stats[157]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545534037504ULL),((void*)542711278912ULL));
stats[158]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534037760ULL),((void*)542711291232ULL));
stats[159]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534040832ULL),((void*)542567929120ULL));
stats[160]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534043904ULL),((void*)542622250272ULL));
stats[161]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534046976ULL),((void*)542642728256ULL));
stats[162]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534050048ULL),((void*)542642734400ULL));
stats[163]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545534053120ULL),((void*)542581304608ULL));
stats[164]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545534054144ULL),((void*)542642728224ULL));
stats[165]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534054400ULL),((void*)542642740544ULL));
stats[166]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534057472ULL),((void*)542498959616ULL));
stats[167]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534060544ULL),((void*)542546177280ULL));
stats[168]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534063616ULL),((void*)542566655264ULL));
stats[169]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534066688ULL),((void*)542566661408ULL));
stats[170]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545534069760ULL),((void*)542505650432ULL));
stats[171]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545534070272ULL),((void*)542566655232ULL));
stats[172]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534070528ULL),((void*)542566667552ULL));
stats[173]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534073600ULL),((void*)542430408928ULL));
stats[174]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534076672ULL),((void*)542477626592ULL));
stats[175]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534079744ULL),((void*)542498104576ULL));
stats[176]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534082816ULL),((void*)542498110720ULL));
stats[177]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545534085888ULL),((void*)542437099744ULL));
stats[178]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545534086400ULL),((void*)542498104544ULL));
stats[179]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534086656ULL),((void*)542498116864ULL));
stats[180]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534089728ULL),((void*)542361858240ULL));
stats[181]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534092800ULL),((void*)542409075904ULL));
stats[182]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534095872ULL),((void*)542429553888ULL));
stats[183]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534098944ULL),((void*)542429560032ULL));
stats[184]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545534102016ULL),((void*)542368549056ULL));
stats[185]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545534102528ULL),((void*)542429553856ULL));
stats[186]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534102784ULL),((void*)542429566176ULL));
stats[187]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534105856ULL),((void*)542293307552ULL));
stats[188]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534108928ULL),((void*)542340525216ULL));
stats[189]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534112000ULL),((void*)542361003200ULL));
stats[190]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534115072ULL),((void*)542361009344ULL));
stats[191]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545534118144ULL),((void*)542299998368ULL));
stats[192]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545534118656ULL),((void*)542361003168ULL));
stats[193]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534118912ULL),((void*)542361015488ULL));
stats[194]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534121984ULL),((void*)542217653376ULL));
stats[195]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534125056ULL),((void*)542271974528ULL));
stats[196]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534128128ULL),((void*)542292452512ULL));
stats[197]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534131200ULL),((void*)542292458656ULL));
stats[198]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545534134272ULL),((void*)542231028864ULL));
stats[199]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545534135296ULL),((void*)542292452480ULL));
stats[200]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534135552ULL),((void*)542292464800ULL));
stats[201]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534138624ULL),((void*)542148683872ULL));
stats[202]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534141696ULL),((void*)542195901536ULL));
stats[203]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534144768ULL),((void*)542216379520ULL));
stats[204]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534147840ULL),((void*)542216385664ULL));
stats[205]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545534150912ULL),((void*)542155374688ULL));
stats[206]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545534151424ULL),((void*)542216379488ULL));
stats[207]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534151680ULL),((void*)542216391808ULL));
stats[208]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534154752ULL),((void*)542080133184ULL));
stats[209]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534157824ULL),((void*)542127350848ULL));
stats[210]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534160896ULL),((void*)542147828832ULL));
stats[211]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534163968ULL),((void*)542147834976ULL));
stats[212]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545534167040ULL),((void*)542086824000ULL));
stats[213]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545534167552ULL),((void*)542147828800ULL));
stats[214]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534167808ULL),((void*)542147841120ULL));
stats[215]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534170880ULL),((void*)542011582496ULL));
stats[216]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534173952ULL),((void*)542058800160ULL));
stats[217]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534177024ULL),((void*)542079278144ULL));
stats[218]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534180096ULL),((void*)542079284288ULL));
stats[219]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545534183168ULL),((void*)542018273312ULL));
stats[220]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545534183680ULL),((void*)542079278112ULL));
stats[221]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534183936ULL),((void*)542079290432ULL));
stats[222]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534187008ULL),((void*)541943031808ULL));
stats[223]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534190080ULL),((void*)541990249472ULL));
stats[224]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534193152ULL),((void*)542010727456ULL));
stats[225]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534196224ULL),((void*)542010733600ULL));
stats[226]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545534199296ULL),((void*)541949722624ULL));
stats[227]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545534199808ULL),((void*)542010727424ULL));
stats[228]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534200064ULL),((void*)542010739744ULL));
stats[229]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534203136ULL),((void*)541867377632ULL));
stats[230]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534206208ULL),((void*)541921698784ULL));
stats[231]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534209280ULL),((void*)541942176768ULL));
stats[232]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534212352ULL),((void*)541942182912ULL));
stats[233]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545534215424ULL),((void*)541880753120ULL));
stats[234]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545534216448ULL),((void*)541942176736ULL));
stats[235]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534216704ULL),((void*)541942189056ULL));
stats[236]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534219776ULL),((void*)541798408128ULL));
stats[237]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534222848ULL),((void*)541845625792ULL));
stats[238]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534225920ULL),((void*)541866103776ULL));
stats[239]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534228992ULL),((void*)541866109920ULL));
stats[240]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545534232064ULL),((void*)541805098944ULL));
stats[241]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545534232576ULL),((void*)541866103744ULL));
stats[242]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534232832ULL),((void*)541866116064ULL));
stats[243]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534235904ULL),((void*)541729857440ULL));
stats[244]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534238976ULL),((void*)541777075104ULL));
stats[245]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534242048ULL),((void*)541797553088ULL));
stats[246]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534245120ULL),((void*)541797559232ULL));
stats[247]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545534248192ULL),((void*)541736548256ULL));
stats[248]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545534248704ULL),((void*)541797553056ULL));
stats[249]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534248960ULL),((void*)541797565376ULL));
stats[250]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534252032ULL),((void*)541661306752ULL));
stats[251]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534255104ULL),((void*)541708524416ULL));
stats[252]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534258176ULL),((void*)541729002400ULL));
stats[253]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534261248ULL),((void*)541729008544ULL));
stats[254]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545534264320ULL),((void*)541667997568ULL));
stats[255]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545534264832ULL),((void*)541729002368ULL));
stats[256]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534265088ULL),((void*)541729014688ULL));
stats[257]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534268160ULL),((void*)541592756064ULL));
stats[258]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534271232ULL),((void*)541639973728ULL));
stats[259]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534274304ULL),((void*)541660451712ULL));
stats[260]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534277376ULL),((void*)541660457856ULL));
stats[261]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545534280448ULL),((void*)541599446880ULL));
stats[262]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545534280960ULL),((void*)541660451680ULL));
stats[263]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545534281216ULL),((void*)541660464000ULL));
stats[264]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))548064219136ULL)(((void*)545534284288ULL),((void*)530611818880ULL),((void*)545533706752ULL),((void*)545533706240ULL));
stats[265]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))548064194560ULL)(((void*)545534287360ULL),((void*)523148709248ULL),((void*)545533706752ULL),((void*)545533706496ULL));
stats[266]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061827072ULL)(((void*)545534305280ULL),((void*)545534284288ULL));
stats[267]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061827072ULL)(((void*)545534311424ULL),((void*)545534284288ULL));
stats[268]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534305280ULL),((void*)545533706240ULL));
stats[269]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000268;}
stats[270]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000269;}
{struct Submit submit={5,6000,0,3,0,0,18446743524132751360ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000269;stats[0]++;stats[1]+=3;}
stats[271]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,35840UL))return 2000270;
stats[272]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))548061622272ULL)(((void*)545534317568ULL),((void*)545531569920ULL),((void*)545533706240ULL),((void*)548065439744ULL));
stats[273]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061618176ULL)(((void*)545533706240ULL),((void*)545534317568ULL));
stats[274]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))548061614080ULL)(((void*)545534353408ULL),((void*)545534317568ULL),((void*)545533706240ULL),((void*)538069293440ULL),((void*)545534287360ULL));
stats[275]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061609984ULL)(((void*)545534284288ULL),((void*)545534353408ULL));
stats[276]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061605888ULL)(((void*)545534285312ULL),((void*)545534353408ULL));
stats[277]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061601792ULL)(((void*)545534286336ULL),((void*)545534353408ULL));
stats[278]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061597696ULL)(((void*)545534287360ULL),((void*)545534353408ULL));
stats[279]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061593600ULL)(((void*)545534288384ULL),((void*)545534353408ULL));
stats[280]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061589504ULL)(((void*)545534289408ULL),((void*)545534353408ULL));
stats[281]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061585408ULL)(((void*)545534290432ULL),((void*)545534353408ULL));
stats[282]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061581312ULL)(((void*)545534291456ULL),((void*)545534353408ULL));
stats[283]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061577216ULL)(((void*)545534292480ULL),((void*)545534353408ULL));
stats[284]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061573120ULL)(((void*)545534293504ULL),((void*)545534353408ULL));
stats[285]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061569024ULL)(((void*)545534294528ULL),((void*)545534353408ULL));
stats[286]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061564928ULL)(((void*)545534295552ULL),((void*)545534353408ULL));
stats[287]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061560832ULL)(((void*)545534296576ULL),((void*)545534353408ULL));
stats[288]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061556736ULL)(((void*)545534297600ULL),((void*)545534353408ULL));
stats[289]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061552640ULL)(((void*)545534298624ULL),((void*)545534353408ULL));
stats[290]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061548544ULL)(((void*)545534299648ULL),((void*)545534353408ULL));
stats[291]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061544448ULL)(((void*)545534300672ULL),((void*)545534353408ULL));
stats[292]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061540352ULL)(((void*)545534301696ULL),((void*)545534353408ULL));
stats[293]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061536256ULL)(((void*)545534302720ULL),((void*)545534353408ULL));
stats[294]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061532160ULL)(((void*)545534303744ULL),((void*)545534353408ULL));
stats[295]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061528064ULL)(((void*)545534304768ULL),((void*)545534353408ULL));
stats[296]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061523968ULL)(((void*)545534305792ULL),((void*)545534353408ULL));
stats[297]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061519872ULL)(((void*)545534306816ULL),((void*)545534353408ULL));
stats[298]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061515776ULL)(((void*)545534307840ULL),((void*)545534353408ULL));
stats[299]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061511680ULL)(((void*)545534308864ULL),((void*)545534353408ULL));
stats[300]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061507584ULL)(((void*)545534309888ULL),((void*)545534353408ULL));
stats[301]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061503488ULL)(((void*)545534317568ULL),((void*)545534353408ULL));
stats[302]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061499392ULL)(((void*)545534318592ULL),((void*)545534353408ULL));
stats[303]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061495296ULL)(((void*)545534319616ULL),((void*)545534353408ULL));
stats[304]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061491200ULL)(((void*)545534320640ULL),((void*)545534353408ULL));
stats[305]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061487104ULL)(((void*)545534321664ULL),((void*)545534353408ULL));
stats[306]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061483008ULL)(((void*)545534322688ULL),((void*)545534353408ULL));
stats[307]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061478912ULL)(((void*)545534323712ULL),((void*)545534353408ULL));
stats[308]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061474816ULL)(((void*)545534324736ULL),((void*)545534353408ULL));
stats[309]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061470720ULL)(((void*)545534325760ULL),((void*)545534353408ULL));
stats[310]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534310912ULL),((void*)545534311424ULL));
stats[311]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545992794112ULL)(((void*)545534311168ULL),value0);
stats[312]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545533706240ULL));
stats[313]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534326784ULL),((void*)545534311424ULL),((void*)545534310912ULL),((void*)545533925376ULL));
stats[314]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534326784ULL),((void*)545534310912ULL));
stats[315]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000314;}
stats[316]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000315;}
{struct Submit submit={5,6000,0,3,0,0,18446743524132753408ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000315;stats[0]++;stats[1]+=3;}
stats[317]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,10240UL))return 2000316;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),10240UL);
stats[318]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789144064ULL)(((void*)545534326784ULL),((void*)545532638976ULL),((void*)545534310912ULL),((void*)548223934464ULL));
stats[319]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789139968ULL)(((void*)545534310912ULL),((void*)545534326784ULL));
stats[320]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789135872ULL)(((void*)545533706496ULL),((void*)545534326784ULL));
stats[321]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789131776ULL)(((void*)545533706752ULL),((void*)545534326784ULL));
stats[322]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545992790016ULL)(((void*)545534337024ULL),((void*)545534326784ULL),((void*)545534310912ULL),((void*)545533937664ULL),((void*)545930379264ULL),value0);
stats[323]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545992785920ULL)(((void*)547496861696ULL),((void*)545534326784ULL),((void*)545533706496ULL),((void*)545533938176ULL),((void*)545930379264ULL),((void*)545533706752ULL),value0);
stats[324]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545534326784ULL),((void*)545534337024ULL),((void*)547496861696ULL),((void*)545534311168ULL));
stats[325]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545534334976ULL),((void*)545534326784ULL));
stats[326]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531568128ULL),((void*)545534334976ULL),((void*)545533706496ULL));
stats[327]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000326;}
stats[328]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000327;}
{struct Submit submit={5,6000,0,3,0,0,18446743524132755456ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000327;stats[0]++;stats[1]+=3;}
stats[329]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531570432ULL,6144UL))return 2000328;
stats[330]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534326784ULL),((void*)545531570432ULL),((void*)545533706496ULL),((void*)548208164864ULL));
stats[331]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534310912ULL),((void*)545534326784ULL));
stats[332]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545534332928ULL),((void*)545534311424ULL),((void*)545534326784ULL),((void*)545534310912ULL),((void*)545533931520ULL));
stats[333]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533706496ULL),((void*)545534332928ULL));
stats[334]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534326784ULL),((void*)545534332928ULL),((void*)545533706496ULL),((void*)545533928448ULL));
stats[335]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534326784ULL),((void*)545533706496ULL));
stats[336]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000335;}
stats[337]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000336;}
{struct Submit submit={5,6000,0,3,0,0,18446743524132757504ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000336;stats[0]++;stats[1]+=3;}
stats[338]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,49152UL))return 2000337;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),49152UL);
stats[339]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545534339072ULL),((void*)545532638976ULL),((void*)545533706496ULL),((void*)548223664128ULL));
stats[340]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545534388224ULL),((void*)545534339072ULL));
stats[341]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545534412800ULL),((void*)545534339072ULL));
stats[342]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545534339072ULL),((void*)545534388224ULL),((void*)545534412800ULL),((void*)545533706240ULL));
stats[343]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545534363648ULL),((void*)545534339072ULL));
stats[344]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545533925376ULL),((void*)545534339072ULL));
stats[345]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545534339072ULL),((void*)545534363648ULL));
stats[346]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545534355456ULL),((void*)545533925376ULL));
stats[347]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545534339072ULL),((void*)545533706240ULL));
stats[348]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531572480ULL),((void*)545534355456ULL),((void*)545533706496ULL));
stats[349]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000348;}
stats[350]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000349;}
stats[351]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000350;}
{struct Submit submit={5,6000,0,3,0,0,18446743524132759552ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000350;stats[0]++;stats[1]+=3;}
stats[352]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531572480ULL)[r];unsigned b=((const unsigned*)545531572480ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000351;}
{struct Submit submit={5,6000,0,3,0,0,18446743524132761600ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000351;stats[0]++;stats[1]+=3;}
stats[353]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531574784ULL,6144UL))return 2000352;
stats[354]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531580928ULL,6144UL))return 2000353;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637184ULL),((void*)545531580928ULL),6144UL);
stats[355]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534326784ULL),((void*)545531574784ULL),((void*)545533706240ULL),((void*)548208558080ULL));
stats[356]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534310912ULL),((void*)545532637184ULL),((void*)545533706496ULL),((void*)548208336896ULL));
stats[357]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545534317056ULL),((void*)545534326784ULL),((void*)545534310912ULL));
stats[358]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545533925376ULL),((void*)545534332928ULL),((void*)545534326784ULL),((void*)545534310912ULL),((void*)545534317056ULL),((void*)545533934592ULL));
stats[359]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545534310912ULL),((void*)545533925376ULL));
stats[360]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534310912ULL),((void*)545534317056ULL));
stats[361]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000360;}
stats[362]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000361;}
{struct Submit submit={5,6000,0,3,0,0,18446743524132763648ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000361;stats[0]++;stats[1]+=3;}
stats[363]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,1024UL))return 2000362;
stats[364]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545534310912ULL),((void*)545531569920ULL),((void*)545534317056ULL),((void*)548208156672ULL));
stats[365]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545534311936ULL),((void*)545534310912ULL),((void*)545534284288ULL));
stats[366]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545531568128ULL),((void*)545534311936ULL),((void*)545533706240ULL));
stats[367]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000366;}
stats[368]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000367;}
{struct Submit submit={5,6000,0,3,0,0,18446743524132765696ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000367;stats[0]++;stats[1]+=3;}
stats[369]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531568896ULL,6144UL))return 2000368;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637952ULL),((void*)545531568896ULL),6144UL);
stats[370]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534310912ULL),((void*)545532637952ULL),((void*)545533706240ULL),((void*)548113764352ULL));
stats[371]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534317056ULL),((void*)545534310912ULL));
stats[372]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545533931520ULL),((void*)545533925376ULL),((void*)545534310912ULL),((void*)545534317056ULL),((void*)545533938944ULL),((void*)545533938688ULL));
stats[373]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533706240ULL),((void*)545533931520ULL));
stats[374]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545992794112ULL)(((void*)545533706496ULL),value0);
stats[375]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545533706752ULL));
stats[376]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545533925376ULL),((void*)545533931520ULL),((void*)545533706240ULL),((void*)545533908736ULL));
stats[377]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545533925376ULL),((void*)545533706240ULL));
stats[378]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000377;}
stats[379]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000378;}
{struct Submit submit={5,6000,0,3,0,0,18446743524132767744ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000378;stats[0]++;stats[1]+=3;}
stats[380]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,10240UL))return 2000379;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),10240UL);
stats[381]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789144064ULL)(((void*)545534326784ULL),((void*)545532638976ULL),((void*)545533706240ULL),((void*)548223791104ULL));
stats[382]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789139968ULL)(((void*)545533706240ULL),((void*)545534326784ULL));
stats[383]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789135872ULL)(((void*)545534284288ULL),((void*)545534326784ULL));
stats[384]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789131776ULL)(((void*)545534284544ULL),((void*)545534326784ULL));
stats[385]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545992790016ULL)(((void*)545534337024ULL),((void*)545534326784ULL),((void*)545533706240ULL),((void*)545533921024ULL),((void*)545930379264ULL),value0);
stats[386]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545992785920ULL)(((void*)547400916992ULL),((void*)545534326784ULL),((void*)545534284288ULL),((void*)545533921536ULL),((void*)545930379264ULL),((void*)545534284544ULL),value0);
stats[387]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545534326784ULL),((void*)545534337024ULL),((void*)547400916992ULL),((void*)545533706496ULL));
stats[388]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545534334976ULL),((void*)545534326784ULL));
stats[389]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531568128ULL),((void*)545534334976ULL),((void*)545533706240ULL));
stats[390]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000389;}
stats[391]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000390;}
{struct Submit submit={5,6000,0,3,0,0,18446743524132769792ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000390;stats[0]++;stats[1]+=3;}
stats[392]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531570432ULL,6144UL))return 2000391;
stats[393]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533925376ULL),((void*)545531570432ULL),((void*)545533706240ULL),((void*)548112867328ULL));
stats[394]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533706240ULL),((void*)545533925376ULL));
stats[395]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545534310912ULL),((void*)545533931520ULL),((void*)545533925376ULL),((void*)545533706240ULL),((void*)545533914880ULL));
stats[396]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534317056ULL),((void*)545534310912ULL));
stats[397]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545533925376ULL),((void*)545534310912ULL),((void*)545534317056ULL),((void*)545533911808ULL));
stats[398]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545533925376ULL),((void*)545533706240ULL));
stats[399]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000398;}
stats[400]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000399;}
{struct Submit submit={5,6000,0,3,0,0,18446743524132771840ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000399;stats[0]++;stats[1]+=3;}
stats[401]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,49152UL))return 2000400;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),49152UL);
stats[402]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545534326784ULL),((void*)545532638976ULL),((void*)545533706240ULL),((void*)548223533056ULL));
stats[403]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545534375936ULL),((void*)545534326784ULL));
stats[404]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545534400512ULL),((void*)545534326784ULL));
stats[405]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545534326784ULL),((void*)545534375936ULL),((void*)545534400512ULL),((void*)545533706752ULL));
stats[406]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545533925376ULL),((void*)545534326784ULL));
stats[407]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545533908736ULL),((void*)545534326784ULL));
stats[408]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545534326784ULL),((void*)545533925376ULL));
stats[409]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545533925376ULL),((void*)545533908736ULL));
stats[410]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545534326784ULL),((void*)545534317056ULL));
stats[411]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531572480ULL),((void*)545533925376ULL),((void*)545534317312ULL));
stats[412]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000411;}
stats[413]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000412;}
stats[414]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000413;}
{struct Submit submit={5,6000,0,3,0,0,18446743524132773888ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000413;stats[0]++;stats[1]+=3;}
stats[415]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531572480ULL)[r];unsigned b=((const unsigned*)545531572480ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000414;}
{struct Submit submit={5,6000,0,3,0,0,18446743524132775936ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000414;stats[0]++;stats[1]+=3;}
stats[416]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531574784ULL,6144UL))return 2000415;
stats[417]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531580928ULL,6144UL))return 2000416;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637184ULL),((void*)545531580928ULL),6144UL);
stats[418]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533908736ULL),((void*)545531574784ULL),((void*)545534317056ULL),((void*)548112883712ULL));
stats[419]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533925376ULL),((void*)545532637184ULL),((void*)545534317312ULL),((void*)548112875520ULL));
stats[420]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545534317056ULL),((void*)545533908736ULL),((void*)545533925376ULL));
stats[421]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545533931520ULL),((void*)545534310912ULL),((void*)545533908736ULL),((void*)545533925376ULL),((void*)545534317056ULL),((void*)545533917952ULL));
stats[422]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545533925376ULL),((void*)545533931520ULL));
stats[423]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545533925376ULL),((void*)545533706240ULL));
stats[424]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000423;}
stats[425]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000424;}
{struct Submit submit={5,6000,0,3,0,0,18446743524132777984ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000424;stats[0]++;stats[1]+=3;}
stats[426]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,1024UL))return 2000425;
stats[427]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545534284288ULL),((void*)545531569920ULL),((void*)545533706240ULL),((void*)548112863232ULL));
stats[428]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545533937664ULL),((void*)545534284288ULL),((void*)545534285312ULL));
stats[429]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545531568128ULL),((void*)545533937664ULL),((void*)545533706240ULL));
stats[430]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000429;}
stats[431]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000430;}
{struct Submit submit={5,6000,0,3,0,0,18446743524132780032ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000430;stats[0]++;stats[1]+=3;}
stats[432]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531568896ULL,6144UL))return 2000431;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637952ULL),((void*)545531568896ULL),6144UL);
stats[433]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533925376ULL),((void*)545532637952ULL),((void*)545533706240ULL),((void*)548112855040ULL));
stats[434]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533706240ULL),((void*)545533925376ULL));
stats[435]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545534310912ULL),((void*)545533931520ULL),((void*)545533925376ULL),((void*)545533706240ULL),((void*)545533922304ULL),((void*)545533922048ULL));
stats[436]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534317056ULL),((void*)545534310912ULL));
stats[437]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545992794112ULL)(((void*)545534317312ULL),value0);
stats[438]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545533706240ULL));
stats[439]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545533908736ULL),((void*)545534310912ULL),((void*)545534317056ULL),((void*)545533892096ULL));
stats[440]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545533908736ULL),((void*)545534317056ULL));
stats[441]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000440;}
stats[442]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000441;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342964736ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000441;stats[0]++;stats[1]+=3;}
stats[443]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,10240UL))return 2000442;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),10240UL);
stats[444]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789144064ULL)(((void*)545533908736ULL),((void*)545532638976ULL),((void*)545534317056ULL),((void*)548223438848ULL));
stats[445]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789139968ULL)(((void*)545534317056ULL),((void*)545533908736ULL));
stats[446]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789135872ULL)(((void*)545533706496ULL),((void*)545533908736ULL));
stats[447]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789131776ULL)(((void*)545533706752ULL),((void*)545533908736ULL));
stats[448]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545992790016ULL)(((void*)545533918976ULL),((void*)545533908736ULL),((void*)545534317056ULL),((void*)545533904384ULL),((void*)545930379264ULL),value0);
stats[449]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545992785920ULL)(((void*)546498789376ULL),((void*)545533908736ULL),((void*)545533706496ULL),((void*)545533904896ULL),((void*)545930379264ULL),((void*)545533706752ULL),value0);
stats[450]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545533908736ULL),((void*)545533918976ULL),((void*)546498789376ULL),((void*)545534317312ULL));
stats[451]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545533916928ULL),((void*)545533908736ULL));
stats[452]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531568128ULL),((void*)545533916928ULL),((void*)545533706496ULL));
stats[453]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000452;}
stats[454]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000453;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342966784ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000453;stats[0]++;stats[1]+=3;}
stats[455]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531570432ULL,6144UL))return 2000454;
stats[456]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533908736ULL),((void*)545531570432ULL),((void*)545533706496ULL),((void*)548112830464ULL));
stats[457]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534317056ULL),((void*)545533908736ULL));
stats[458]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545533914880ULL),((void*)545534310912ULL),((void*)545533908736ULL),((void*)545534317056ULL),((void*)545533898240ULL));
stats[459]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533706496ULL),((void*)545533914880ULL));
stats[460]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545533908736ULL),((void*)545533914880ULL),((void*)545533706496ULL),((void*)545533895168ULL));
stats[461]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545533908736ULL),((void*)545533706496ULL));
stats[462]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000461;}
stats[463]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000462;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342968832ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000462;stats[0]++;stats[1]+=3;}
stats[464]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,49152UL))return 2000463;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),49152UL);
stats[465]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545534326784ULL),((void*)545532638976ULL),((void*)545533706496ULL),((void*)548214247424ULL));
stats[466]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545534375936ULL),((void*)545534326784ULL));
stats[467]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545534400512ULL),((void*)545534326784ULL));
stats[468]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545534326784ULL),((void*)545534375936ULL),((void*)545534400512ULL),((void*)545533706240ULL));
stats[469]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545533921024ULL),((void*)545534326784ULL));
stats[470]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545533892096ULL),((void*)545534326784ULL));
stats[471]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545534326784ULL),((void*)545533921024ULL));
stats[472]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545533921024ULL),((void*)545533892096ULL));
stats[473]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545534326784ULL),((void*)545533706240ULL));
stats[474]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531572480ULL),((void*)545533921024ULL),((void*)545533706496ULL));
stats[475]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000474;}
stats[476]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000475;}
stats[477]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000476;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342970880ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000476;stats[0]++;stats[1]+=3;}
stats[478]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531572480ULL)[r];unsigned b=((const unsigned*)545531572480ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000477;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342972928ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000477;stats[0]++;stats[1]+=3;}
stats[479]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531574784ULL,6144UL))return 2000478;
stats[480]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531580928ULL,6144UL))return 2000479;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637184ULL),((void*)545531580928ULL),6144UL);
stats[481]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533908736ULL),((void*)545531574784ULL),((void*)545533706240ULL),((void*)548112846848ULL));
stats[482]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534310912ULL),((void*)545532637184ULL),((void*)545533706496ULL),((void*)548112838656ULL));
stats[483]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545534317056ULL),((void*)545533908736ULL),((void*)545534310912ULL));
stats[484]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545533892096ULL),((void*)545533914880ULL),((void*)545533908736ULL),((void*)545534310912ULL),((void*)545534317056ULL),((void*)545533901312ULL));
stats[485]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545534310912ULL),((void*)545533892096ULL));
stats[486]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534310912ULL),((void*)545534317056ULL));
stats[487]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000486;}
stats[488]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000487;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342974976ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000487;stats[0]++;stats[1]+=3;}
stats[489]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,1024UL))return 2000488;
stats[490]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545534284288ULL),((void*)545531569920ULL),((void*)545534317056ULL),((void*)548112826368ULL));
stats[491]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545534285312ULL),((void*)545534284288ULL),((void*)545534286336ULL));
stats[492]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545531568128ULL),((void*)545534285312ULL),((void*)545533706240ULL));
stats[493]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000492;}
stats[494]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000493;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342977024ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000493;stats[0]++;stats[1]+=3;}
stats[495]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531568896ULL,6144UL))return 2000494;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637952ULL),((void*)545531568896ULL),6144UL);
stats[496]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534310912ULL),((void*)545532637952ULL),((void*)545533706240ULL),((void*)548112818176ULL));
stats[497]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534317056ULL),((void*)545534310912ULL));
stats[498]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545533898240ULL),((void*)545533892096ULL),((void*)545534310912ULL),((void*)545534317056ULL),((void*)545533905664ULL),((void*)545533905408ULL));
stats[499]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533706240ULL),((void*)545533898240ULL));
stats[500]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545992794112ULL)(((void*)545533706496ULL),value0);
stats[501]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545533706752ULL));
stats[502]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545533892096ULL),((void*)545533898240ULL),((void*)545533706240ULL),((void*)545533875456ULL));
stats[503]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545533892096ULL),((void*)545533706240ULL));
stats[504]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000503;}
stats[505]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000504;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342979072ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000504;stats[0]++;stats[1]+=3;}
stats[506]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,10240UL))return 2000505;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),10240UL);
stats[507]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789144064ULL)(((void*)545533904384ULL),((void*)545532638976ULL),((void*)545533706240ULL),((void*)548223426560ULL));
stats[508]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789139968ULL)(((void*)545533706240ULL),((void*)545533904384ULL));
stats[509]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789135872ULL)(((void*)545534284288ULL),((void*)545533904384ULL));
stats[510]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789131776ULL)(((void*)545534284544ULL),((void*)545533904384ULL));
stats[511]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545992790016ULL)(((void*)545533914624ULL),((void*)545533904384ULL),((void*)545533706240ULL),((void*)545533887744ULL),((void*)545930379264ULL),value0);
stats[512]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545992785920ULL)(((void*)546486992896ULL),((void*)545533904384ULL),((void*)545534284288ULL),((void*)545533888256ULL),((void*)545930379264ULL),((void*)545534284544ULL),value0);
stats[513]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545533904384ULL),((void*)545533914624ULL),((void*)546486992896ULL),((void*)545533706496ULL));
stats[514]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545533912576ULL),((void*)545533904384ULL));
stats[515]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531568128ULL),((void*)545533912576ULL),((void*)545533706240ULL));
stats[516]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000515;}
stats[517]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000516;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342981120ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000516;stats[0]++;stats[1]+=3;}
stats[518]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531570432ULL,6144UL))return 2000517;
stats[519]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533892096ULL),((void*)545531570432ULL),((void*)545533706240ULL),((void*)548111745024ULL));
stats[520]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533706240ULL),((void*)545533892096ULL));
stats[521]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545534310912ULL),((void*)545533898240ULL),((void*)545533892096ULL),((void*)545533706240ULL),((void*)545533881600ULL));
stats[522]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534317056ULL),((void*)545534310912ULL));
stats[523]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545533892096ULL),((void*)545534310912ULL),((void*)545534317056ULL),((void*)545533878528ULL));
stats[524]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545533892096ULL),((void*)545533706240ULL));
stats[525]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000524;}
stats[526]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000525;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342983168ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000525;stats[0]++;stats[1]+=3;}
stats[527]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,49152UL))return 2000526;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),49152UL);
stats[528]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545533892096ULL),((void*)545532638976ULL),((void*)545533706240ULL),((void*)548214198272ULL));
stats[529]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545534326784ULL),((void*)545533892096ULL));
stats[530]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545534351360ULL),((void*)545533892096ULL));
stats[531]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545533892096ULL),((void*)545534326784ULL),((void*)545534351360ULL),((void*)545533706752ULL));
stats[532]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545533916672ULL),((void*)545533892096ULL));
stats[533]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545533933056ULL),((void*)545533892096ULL));
stats[534]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533892096ULL),((void*)545533916672ULL));
stats[535]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545533875456ULL),((void*)545533933056ULL));
stats[536]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545533892096ULL),((void*)545534317056ULL));
stats[537]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531572480ULL),((void*)545533875456ULL),((void*)545534317312ULL));
stats[538]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000537;}
stats[539]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000538;}
stats[540]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000539;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342985216ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000539;stats[0]++;stats[1]+=3;}
stats[541]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531572480ULL)[r];unsigned b=((const unsigned*)545531572480ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000540;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342987264ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000540;stats[0]++;stats[1]+=3;}
stats[542]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531574784ULL,6144UL))return 2000541;
stats[543]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531580928ULL,6144UL))return 2000542;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637184ULL),((void*)545531580928ULL),6144UL);
stats[544]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533875456ULL),((void*)545531574784ULL),((void*)545534317056ULL),((void*)548112809984ULL));
stats[545]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533892096ULL),((void*)545532637184ULL),((void*)545534317312ULL),((void*)548111753216ULL));
stats[546]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545534317056ULL),((void*)545533875456ULL),((void*)545533892096ULL));
stats[547]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545533898240ULL),((void*)545534310912ULL),((void*)545533875456ULL),((void*)545533892096ULL),((void*)545534317056ULL),((void*)545533884672ULL));
stats[548]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545533892096ULL),((void*)545533898240ULL));
stats[549]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545533892096ULL),((void*)545533706240ULL));
stats[550]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000549;}
stats[551]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000550;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342989312ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000550;stats[0]++;stats[1]+=3;}
stats[552]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,1024UL))return 2000551;
stats[553]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545534284288ULL),((void*)545531569920ULL),((void*)545533706240ULL),((void*)548111740928ULL));
stats[554]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545534285312ULL),((void*)545534284288ULL),((void*)545534287360ULL));
stats[555]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545531568128ULL),((void*)545534285312ULL),((void*)545533706240ULL));
stats[556]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000555;}
stats[557]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000556;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342991360ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000556;stats[0]++;stats[1]+=3;}
stats[558]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531568896ULL,6144UL))return 2000557;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637952ULL),((void*)545531568896ULL),6144UL);
stats[559]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533892096ULL),((void*)545532637952ULL),((void*)545533706240ULL),((void*)548111732736ULL));
stats[560]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533706240ULL),((void*)545533892096ULL));
stats[561]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545534310912ULL),((void*)545533898240ULL),((void*)545533892096ULL),((void*)545533706240ULL),((void*)545533889024ULL),((void*)545533888768ULL));
stats[562]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534317056ULL),((void*)545534310912ULL));
stats[563]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545992794112ULL)(((void*)545534317312ULL),value0);
stats[564]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545533706240ULL));
stats[565]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545533875456ULL),((void*)545534310912ULL),((void*)545534317056ULL),((void*)545533857792ULL));
stats[566]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545533875456ULL),((void*)545534317056ULL));
stats[567]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000566;}
stats[568]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000567;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342993408ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000567;stats[0]++;stats[1]+=3;}
stats[569]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,20480UL))return 2000568;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),20480UL);
stats[570]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547788808192ULL)(((void*)545533875456ULL),((void*)545532638976ULL),((void*)545534317056ULL),((void*)548223406080ULL));
stats[571]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547788804096ULL)(((void*)545534317056ULL),((void*)545533875456ULL));
stats[572]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547788800000ULL)(((void*)545533706496ULL),((void*)545533875456ULL));
stats[573]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547788795904ULL)(((void*)545533706752ULL),((void*)545533875456ULL));
stats[574]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545992781824ULL)(((void*)545533895936ULL),((void*)545533875456ULL),((void*)545534317056ULL),((void*)545533870080ULL),((void*)545546043392ULL),value0);
stats[575]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545992777728ULL)(((void*)545997291520ULL),((void*)545533875456ULL),((void*)545533706496ULL),((void*)545533871104ULL),((void*)545546043392ULL),((void*)545533706752ULL),value0);
stats[576]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547788783616ULL)(((void*)545533875456ULL),((void*)545533895936ULL),((void*)545997291520ULL),((void*)545534317312ULL));
stats[577]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533891840ULL),((void*)545533875456ULL));
stats[578]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545533891840ULL),((void*)545533706496ULL));
stats[579]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000578;}
stats[580]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000579;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342995456ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000579;stats[0]++;stats[1]+=3;}
stats[581]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531572480ULL,6144UL))return 2000580;
stats[582]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533875456ULL),((void*)545531572480ULL),((void*)545533706496ULL),((void*)548074041344ULL));
stats[583]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534317056ULL),((void*)545533875456ULL));
stats[584]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545533881600ULL),((void*)545534310912ULL),((void*)545533875456ULL),((void*)545534317056ULL),((void*)545533863936ULL));
stats[585]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533706496ULL),((void*)545533881600ULL));
stats[586]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545533875456ULL),((void*)545533881600ULL),((void*)545533706496ULL),((void*)545533860864ULL));
stats[587]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545533875456ULL),((void*)545533706496ULL));
stats[588]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000587;}
stats[589]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000588;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373673472ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000588;stats[0]++;stats[1]+=3;}
stats[590]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,49152UL))return 2000589;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),49152UL);
stats[591]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545533887744ULL),((void*)545532638976ULL),((void*)545533706496ULL),((void*)548212785152ULL));
stats[592]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545534326784ULL),((void*)545533887744ULL));
stats[593]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545534351360ULL),((void*)545533887744ULL));
stats[594]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545533887744ULL),((void*)545534326784ULL),((void*)545534351360ULL),((void*)545533706240ULL));
stats[595]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545533912320ULL),((void*)545533887744ULL));
stats[596]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545533857792ULL),((void*)545533887744ULL));
stats[597]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533887744ULL),((void*)545533912320ULL));
stats[598]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545533904128ULL),((void*)545533857792ULL));
stats[599]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545533887744ULL),((void*)545533706240ULL));
stats[600]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531572480ULL),((void*)545533904128ULL),((void*)545533706496ULL));
stats[601]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000600;}
stats[602]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000601;}
stats[603]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000602;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373675520ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000602;stats[0]++;stats[1]+=3;}
stats[604]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531572480ULL)[r];unsigned b=((const unsigned*)545531572480ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000603;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373677568ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000603;stats[0]++;stats[1]+=3;}
stats[605]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531574784ULL,6144UL))return 2000604;
stats[606]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531580928ULL,6144UL))return 2000605;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637184ULL),((void*)545531580928ULL),6144UL);
stats[607]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533875456ULL),((void*)545531574784ULL),((void*)545533706240ULL),((void*)548111724544ULL));
stats[608]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534310912ULL),((void*)545532637184ULL),((void*)545533706496ULL),((void*)548074049536ULL));
stats[609]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545534317056ULL),((void*)545533875456ULL),((void*)545534310912ULL));
stats[610]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545533857792ULL),((void*)545533881600ULL),((void*)545533875456ULL),((void*)545534310912ULL),((void*)545534317056ULL),((void*)545533867008ULL));
stats[611]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545534310912ULL),((void*)545533857792ULL));
stats[612]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534310912ULL),((void*)545534317056ULL));
stats[613]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000612;}
stats[614]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000613;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373679616ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000613;stats[0]++;stats[1]+=3;}
stats[615]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,1024UL))return 2000614;
stats[616]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545534284288ULL),((void*)545531569920ULL),((void*)545534317056ULL),((void*)548072067072ULL));
stats[617]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545534285312ULL),((void*)545534284288ULL),((void*)545534288384ULL));
stats[618]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545531568128ULL),((void*)545534285312ULL),((void*)545533706240ULL));
stats[619]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000618;}
stats[620]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000619;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373681664ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000619;stats[0]++;stats[1]+=3;}
stats[621]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531568896ULL,6144UL))return 2000620;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637952ULL),((void*)545531568896ULL),6144UL);
stats[622]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534310912ULL),((void*)545532637952ULL),((void*)545533706240ULL),((void*)548072460288ULL));
stats[623]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534317056ULL),((void*)545534310912ULL));
stats[624]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545533863936ULL),((void*)545533857792ULL),((void*)545534310912ULL),((void*)545534317056ULL),((void*)545533872384ULL),((void*)545533872128ULL));
stats[625]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533706240ULL),((void*)545533863936ULL));
stats[626]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545992794112ULL)(((void*)545533706496ULL),value0);
stats[627]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545533706752ULL));
stats[628]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545533857792ULL),((void*)545533863936ULL),((void*)545533706240ULL),((void*)545533841152ULL));
stats[629]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545533857792ULL),((void*)545533706240ULL));
stats[630]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000629;}
stats[631]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000630;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373683712ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000630;stats[0]++;stats[1]+=3;}
stats[632]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,10240UL))return 2000631;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),10240UL);
stats[633]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789144064ULL)(((void*)545533870080ULL),((void*)545532638976ULL),((void*)545533706240ULL),((void*)548223393792ULL));
stats[634]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789139968ULL)(((void*)545533706240ULL),((void*)545533870080ULL));
stats[635]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789135872ULL)(((void*)545533841152ULL),((void*)545533870080ULL));
stats[636]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789131776ULL)(((void*)545533841408ULL),((void*)545533870080ULL));
stats[637]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545992790016ULL)(((void*)545533880320ULL),((void*)545533870080ULL),((void*)545533706240ULL),((void*)545533853440ULL),((void*)545930379264ULL),value0);
stats[638]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545992785920ULL)(((void*)545996767232ULL),((void*)545533870080ULL),((void*)545533841152ULL),((void*)545533853952ULL),((void*)545930379264ULL),((void*)545533841408ULL),value0);
stats[639]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545533870080ULL),((void*)545533880320ULL),((void*)545996767232ULL),((void*)545533706496ULL));
stats[640]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545533878272ULL),((void*)545533870080ULL));
stats[641]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531568128ULL),((void*)545533878272ULL),((void*)545533706240ULL));
stats[642]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000641;}
stats[643]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000642;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373685760ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000642;stats[0]++;stats[1]+=3;}
stats[644]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531570432ULL,6144UL))return 2000643;
stats[645]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533857792ULL),((void*)545531570432ULL),((void*)545533706240ULL),((void*)548074016768ULL));
stats[646]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533706240ULL),((void*)545533857792ULL));
stats[647]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545534310912ULL),((void*)545533863936ULL),((void*)545533857792ULL),((void*)545533706240ULL),((void*)545533847296ULL));
stats[648]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534317056ULL),((void*)545534310912ULL));
stats[649]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545533857792ULL),((void*)545534310912ULL),((void*)545534317056ULL),((void*)545533844224ULL));
stats[650]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545533857792ULL),((void*)545533706240ULL));
stats[651]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000650;}
stats[652]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000651;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373687808ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000651;stats[0]++;stats[1]+=3;}
stats[653]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,49152UL))return 2000652;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),49152UL);
stats[654]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545533857792ULL),((void*)545532638976ULL),((void*)545533706240ULL),((void*)548113629184ULL));
stats[655]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545533906944ULL),((void*)545533857792ULL));
stats[656]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545534326784ULL),((void*)545533857792ULL));
stats[657]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545533857792ULL),((void*)545533906944ULL),((void*)545534326784ULL),((void*)545533706752ULL));
stats[658]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545533882368ULL),((void*)545533857792ULL));
stats[659]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545533841152ULL),((void*)545533857792ULL));
stats[660]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533857792ULL),((void*)545533882368ULL));
stats[661]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545533874176ULL),((void*)545533841152ULL));
stats[662]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545533857792ULL),((void*)545534317056ULL));
stats[663]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531572480ULL),((void*)545533874176ULL),((void*)545534317312ULL));
stats[664]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000663;}
stats[665]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000664;}
stats[666]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000665;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373689856ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000665;stats[0]++;stats[1]+=3;}
stats[667]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531572480ULL)[r];unsigned b=((const unsigned*)545531572480ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000666;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373691904ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000666;stats[0]++;stats[1]+=3;}
stats[668]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531574784ULL,6144UL))return 2000667;
stats[669]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531580928ULL,6144UL))return 2000668;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637184ULL),((void*)545531580928ULL),6144UL);
stats[670]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533841152ULL),((void*)545531574784ULL),((void*)545534317056ULL),((void*)548074033152ULL));
stats[671]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533857792ULL),((void*)545532637184ULL),((void*)545534317312ULL),((void*)548074024960ULL));
stats[672]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545534317056ULL),((void*)545533841152ULL),((void*)545533857792ULL));
stats[673]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545533863936ULL),((void*)545534310912ULL),((void*)545533841152ULL),((void*)545533857792ULL),((void*)545534317056ULL),((void*)545533850368ULL));
stats[674]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545533857792ULL),((void*)545533863936ULL));
stats[675]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545533857792ULL),((void*)545533706240ULL));
stats[676]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000675;}
stats[677]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000676;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373693952ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000676;stats[0]++;stats[1]+=3;}
stats[678]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,1024UL))return 2000677;
stats[679]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545534284288ULL),((void*)545531569920ULL),((void*)545533706240ULL),((void*)548073615360ULL));
stats[680]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545534285312ULL),((void*)545534284288ULL),((void*)545534289408ULL));
stats[681]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545531568128ULL),((void*)545534285312ULL),((void*)545533706240ULL));
stats[682]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000681;}
stats[683]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000682;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373696000ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000682;stats[0]++;stats[1]+=3;}
stats[684]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531568896ULL,6144UL))return 2000683;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637952ULL),((void*)545531568896ULL),6144UL);
stats[685]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533857792ULL),((void*)545532637952ULL),((void*)545533706240ULL),((void*)548074008576ULL));
stats[686]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533706240ULL),((void*)545533857792ULL));
stats[687]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545534284288ULL),((void*)545533863936ULL),((void*)545533857792ULL),((void*)545533706240ULL),((void*)545533854720ULL),((void*)545533854464ULL));
stats[688]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533706240ULL),((void*)545534284288ULL));
stats[689]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545992794112ULL)(((void*)545533706496ULL),value0);
stats[690]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545533706752ULL));
stats[691]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534310912ULL),((void*)545534284288ULL),((void*)545533706240ULL),((void*)545533824512ULL));
stats[692]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534310912ULL),((void*)545533706240ULL));
stats[693]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000692;}
stats[694]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000693;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373698048ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000693;stats[0]++;stats[1]+=3;}
stats[695]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,10240UL))return 2000694;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),10240UL);
stats[696]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789144064ULL)(((void*)545533841152ULL),((void*)545532638976ULL),((void*)545533706240ULL),((void*)548223307776ULL));
stats[697]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789139968ULL)(((void*)545533706240ULL),((void*)545533841152ULL));
stats[698]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789135872ULL)(((void*)545533824512ULL),((void*)545533841152ULL));
stats[699]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789131776ULL)(((void*)545533824768ULL),((void*)545533841152ULL));
stats[700]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545992790016ULL)(((void*)545533851392ULL),((void*)545533841152ULL),((void*)545533706240ULL),((void*)545533836800ULL),((void*)545930379264ULL),value0);
stats[701]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545992785920ULL)(((void*)545995194368ULL),((void*)545533841152ULL),((void*)545533824512ULL),((void*)545533837312ULL),((void*)545930379264ULL),((void*)545533824768ULL),value0);
stats[702]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545533841152ULL),((void*)545533851392ULL),((void*)545995194368ULL),((void*)545533706496ULL));
stats[703]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545533849344ULL),((void*)545533841152ULL));
stats[704]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531568128ULL),((void*)545533849344ULL),((void*)545533706240ULL));
stats[705]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000704;}
stats[706]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000705;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373700096ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000705;stats[0]++;stats[1]+=3;}
stats[707]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531570432ULL,6144UL))return 2000706;
stats[708]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534310912ULL),((void*)545531570432ULL),((void*)545533706240ULL),((void*)548073984000ULL));
stats[709]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534317056ULL),((void*)545534310912ULL));
stats[710]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545533841152ULL),((void*)545534284288ULL),((void*)545534310912ULL),((void*)545534317056ULL),((void*)545533830656ULL));
stats[711]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533706240ULL),((void*)545533841152ULL));
stats[712]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534284288ULL),((void*)545533841152ULL),((void*)545533706240ULL),((void*)545533827584ULL));
stats[713]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534284288ULL),((void*)545533706240ULL));
stats[714]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000713;}
stats[715]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000714;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373702144ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000714;stats[0]++;stats[1]+=3;}
stats[716]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,49152UL))return 2000715;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),49152UL);
stats[717]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545533847296ULL),((void*)545532638976ULL),((void*)545533706240ULL),((void*)548113580032ULL));
stats[718]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545533896448ULL),((void*)545533847296ULL));
stats[719]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545534326784ULL),((void*)545533847296ULL));
stats[720]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545533847296ULL),((void*)545533896448ULL),((void*)545534326784ULL),((void*)545533706752ULL));
stats[721]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545533871872ULL),((void*)545533847296ULL));
stats[722]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545533824512ULL),((void*)545533847296ULL));
stats[723]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533847296ULL),((void*)545533871872ULL));
stats[724]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545533863680ULL),((void*)545533824512ULL));
stats[725]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545533847296ULL),((void*)545533706240ULL));
stats[726]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531572480ULL),((void*)545533863680ULL),((void*)545533706496ULL));
stats[727]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000726;}
stats[728]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000727;}
stats[729]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000728;}
{struct Submit submit={5,6000,0,3,0,0,18446743525373704192ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000728;stats[0]++;stats[1]+=3;}
stats[730]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531572480ULL)[r];unsigned b=((const unsigned*)545531572480ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000729;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035535360ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000729;stats[0]++;stats[1]+=3;}
stats[731]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531574784ULL,6144UL))return 2000730;
stats[732]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531580928ULL,6144UL))return 2000731;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637184ULL),((void*)545531580928ULL),6144UL);
stats[733]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534284288ULL),((void*)545531574784ULL),((void*)545533706240ULL),((void*)548074000384ULL));
stats[734]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534310912ULL),((void*)545532637184ULL),((void*)545533706496ULL),((void*)548073992192ULL));
stats[735]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545534317056ULL),((void*)545534284288ULL),((void*)545534310912ULL));
stats[736]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545533824512ULL),((void*)545533841152ULL),((void*)545534284288ULL),((void*)545534310912ULL),((void*)545534317056ULL),((void*)545533833728ULL));
stats[737]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545534284288ULL),((void*)545533824512ULL));
stats[738]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534284288ULL),((void*)545533706240ULL));
stats[739]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000738;}
stats[740]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000739;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035537408ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000739;stats[0]++;stats[1]+=3;}
stats[741]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,1024UL))return 2000740;
stats[742]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545534284288ULL),((void*)545531569920ULL),((void*)545533706240ULL),((void*)548073979904ULL));
stats[743]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545534285312ULL),((void*)545534284288ULL),((void*)545534290432ULL));
stats[744]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545531568128ULL),((void*)545534285312ULL),((void*)545533706240ULL));
stats[745]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000744;}
stats[746]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000745;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035539456ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000745;stats[0]++;stats[1]+=3;}
stats[747]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531568896ULL,6144UL))return 2000746;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637952ULL),((void*)545531568896ULL),6144UL);
stats[748]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534310912ULL),((void*)545532637952ULL),((void*)545533706240ULL),((void*)548073971712ULL));
stats[749]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534317056ULL),((void*)545534310912ULL));
stats[750]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545533830656ULL),((void*)545533824512ULL),((void*)545534310912ULL),((void*)545534317056ULL),((void*)545533838080ULL),((void*)545533837824ULL));
stats[751]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533706240ULL),((void*)545533830656ULL));
stats[752]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545992794112ULL)(((void*)545533706496ULL),value0);
stats[753]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545533706752ULL));
stats[754]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545533824512ULL),((void*)545533830656ULL),((void*)545533706240ULL),((void*)545533807872ULL));
stats[755]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545533824512ULL),((void*)545533706240ULL));
stats[756]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000755;}
stats[757]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000756;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035541504ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000756;stats[0]++;stats[1]+=3;}
stats[758]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,10240UL))return 2000757;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),10240UL);
stats[759]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789144064ULL)(((void*)545533836800ULL),((void*)545532638976ULL),((void*)545533706240ULL),((void*)548223295488ULL));
stats[760]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789139968ULL)(((void*)545533706240ULL),((void*)545533836800ULL));
stats[761]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789135872ULL)(((void*)545533807872ULL),((void*)545533836800ULL));
stats[762]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789131776ULL)(((void*)545533808128ULL),((void*)545533836800ULL));
stats[763]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545992790016ULL)(((void*)545533847040ULL),((void*)545533836800ULL),((void*)545533706240ULL),((void*)545533820160ULL),((void*)545930379264ULL),value0);
stats[764]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545992785920ULL)(((void*)545994670080ULL),((void*)545533836800ULL),((void*)545533807872ULL),((void*)545533820672ULL),((void*)545930379264ULL),((void*)545533808128ULL),value0);
stats[765]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545533836800ULL),((void*)545533847040ULL),((void*)545994670080ULL),((void*)545533706496ULL));
stats[766]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545533844992ULL),((void*)545533836800ULL));
stats[767]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531568128ULL),((void*)545533844992ULL),((void*)545533706240ULL));
stats[768]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000767;}
stats[769]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000768;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035543552ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000768;stats[0]++;stats[1]+=3;}
stats[770]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531570432ULL,6144UL))return 2000769;
stats[771]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533824512ULL),((void*)545531570432ULL),((void*)545533706240ULL),((void*)548073947136ULL));
stats[772]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533706240ULL),((void*)545533824512ULL));
stats[773]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545534310912ULL),((void*)545533830656ULL),((void*)545533824512ULL),((void*)545533706240ULL),((void*)545533814016ULL));
stats[774]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534317056ULL),((void*)545534310912ULL));
stats[775]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534284288ULL),((void*)545534310912ULL),((void*)545534317056ULL),((void*)545533810944ULL));
stats[776]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534284288ULL),((void*)545533706240ULL));
stats[777]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000776;}
stats[778]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000777;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035545600ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000777;stats[0]++;stats[1]+=3;}
stats[779]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,49152UL))return 2000778;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),49152UL);
stats[780]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545533824512ULL),((void*)545532638976ULL),((void*)545533706240ULL),((void*)548113530880ULL));
stats[781]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545533873664ULL),((void*)545533824512ULL));
stats[782]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545533898240ULL),((void*)545533824512ULL));
stats[783]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545533824512ULL),((void*)545533873664ULL),((void*)545533898240ULL),((void*)545533706752ULL));
stats[784]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545533849088ULL),((void*)545533824512ULL));
stats[785]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545533807872ULL),((void*)545533824512ULL));
stats[786]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533824512ULL),((void*)545533849088ULL));
stats[787]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545533840896ULL),((void*)545533807872ULL));
stats[788]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545533824512ULL),((void*)545534317056ULL));
stats[789]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531572480ULL),((void*)545533840896ULL),((void*)545534317312ULL));
stats[790]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000789;}
stats[791]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000790;}
stats[792]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000791;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035547648ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000791;stats[0]++;stats[1]+=3;}
stats[793]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531572480ULL)[r];unsigned b=((const unsigned*)545531572480ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000792;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035549696ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000792;stats[0]++;stats[1]+=3;}
stats[794]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531574784ULL,6144UL))return 2000793;
stats[795]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531580928ULL,6144UL))return 2000794;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637184ULL),((void*)545531580928ULL),6144UL);
stats[796]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534284288ULL),((void*)545531574784ULL),((void*)545534317056ULL),((void*)548073963520ULL));
stats[797]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533807872ULL),((void*)545532637184ULL),((void*)545534317312ULL),((void*)548073955328ULL));
stats[798]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545534317056ULL),((void*)545534284288ULL),((void*)545533807872ULL));
stats[799]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545533824512ULL),((void*)545534310912ULL),((void*)545534284288ULL),((void*)545533807872ULL),((void*)545534317056ULL),((void*)545533817088ULL));
stats[800]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545534310912ULL),((void*)545533824512ULL));
stats[801]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534310912ULL),((void*)545534317056ULL));
stats[802]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000801;}
stats[803]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000802;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035551744ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000802;stats[0]++;stats[1]+=3;}
stats[804]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,1024UL))return 2000803;
stats[805]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545534310912ULL),((void*)545531569920ULL),((void*)545534317056ULL),((void*)548073943040ULL));
stats[806]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545534311936ULL),((void*)545534310912ULL),((void*)545534291456ULL));
stats[807]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545531568128ULL),((void*)545534311936ULL),((void*)545533706240ULL));
stats[808]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000807;}
stats[809]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000808;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035553792ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000808;stats[0]++;stats[1]+=3;}
stats[810]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531568896ULL,6144UL))return 2000809;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637952ULL),((void*)545531568896ULL),6144UL);
stats[811]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534310912ULL),((void*)545532637952ULL),((void*)545533706240ULL),((void*)548073934848ULL));
stats[812]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534317056ULL),((void*)545534310912ULL));
stats[813]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545534284288ULL),((void*)545533824512ULL),((void*)545534310912ULL),((void*)545534317056ULL),((void*)545533821440ULL),((void*)545533821184ULL));
stats[814]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533706240ULL),((void*)545534284288ULL));
stats[815]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545992794112ULL)(((void*)545533706496ULL),value0);
stats[816]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545533706752ULL));
stats[817]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534310912ULL),((void*)545534284288ULL),((void*)545533706240ULL),((void*)545533791232ULL));
stats[818]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534310912ULL),((void*)545533706240ULL));
stats[819]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000818;}
stats[820]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000819;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035555840ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000819;stats[0]++;stats[1]+=3;}
stats[821]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,10240UL))return 2000820;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),10240UL);
stats[822]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789144064ULL)(((void*)545533807872ULL),((void*)545532638976ULL),((void*)545533706240ULL),((void*)548223283200ULL));
stats[823]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789139968ULL)(((void*)545533706240ULL),((void*)545533807872ULL));
stats[824]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789135872ULL)(((void*)545534290432ULL),((void*)545533807872ULL));
stats[825]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789131776ULL)(((void*)545534290688ULL),((void*)545533807872ULL));
stats[826]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545992790016ULL)(((void*)545533818112ULL),((void*)545533807872ULL),((void*)545533706240ULL),((void*)545533803520ULL),((void*)545930379264ULL),value0);
stats[827]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545992785920ULL)(((void*)545994145792ULL),((void*)545533807872ULL),((void*)545534290432ULL),((void*)545533804032ULL),((void*)545930379264ULL),((void*)545534290688ULL),value0);
stats[828]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545533807872ULL),((void*)545533818112ULL),((void*)545994145792ULL),((void*)545533706496ULL));
stats[829]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545533816064ULL),((void*)545533807872ULL));
stats[830]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531568128ULL),((void*)545533816064ULL),((void*)545533706240ULL));
stats[831]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000830;}
stats[832]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000831;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035557888ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000831;stats[0]++;stats[1]+=3;}
stats[833]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531570432ULL,6144UL))return 2000832;
stats[834]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534310912ULL),((void*)545531570432ULL),((void*)545533706240ULL),((void*)548073910272ULL));
stats[835]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534317056ULL),((void*)545534310912ULL));
stats[836]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545533807872ULL),((void*)545534284288ULL),((void*)545534310912ULL),((void*)545534317056ULL),((void*)545533797376ULL));
stats[837]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533706240ULL),((void*)545533807872ULL));
stats[838]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534310912ULL),((void*)545533807872ULL),((void*)545533706240ULL),((void*)545533794304ULL));
stats[839]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534310912ULL),((void*)545534317056ULL));
stats[840]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000839;}
stats[841]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000840;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035559936ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000840;stats[0]++;stats[1]+=3;}
stats[842]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,49152UL))return 2000841;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),49152UL);
stats[843]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545533814016ULL),((void*)545532638976ULL),((void*)545534317056ULL),((void*)548113481728ULL));
stats[844]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545533863168ULL),((void*)545533814016ULL));
stats[845]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545533887744ULL),((void*)545533814016ULL));
stats[846]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545533912320ULL),((void*)545533863168ULL),((void*)545533887744ULL),((void*)545533706752ULL));
stats[847]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545533814016ULL),((void*)545533912320ULL));
stats[848]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545534284288ULL),((void*)545533912320ULL));
stats[849]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533830400ULL),((void*)545533814016ULL));
stats[850]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545533791232ULL),((void*)545534284288ULL));
stats[851]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545533830400ULL),((void*)545533706240ULL));
stats[852]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531572480ULL),((void*)545533791232ULL),((void*)545533706496ULL));
stats[853]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000852;}
stats[854]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000853;}
stats[855]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000854;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035561984ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000854;stats[0]++;stats[1]+=3;}
stats[856]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531572480ULL)[r];unsigned b=((const unsigned*)545531572480ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000855;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035564032ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000855;stats[0]++;stats[1]+=3;}
stats[857]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531574784ULL,6144UL))return 2000856;
stats[858]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531580928ULL,6144UL))return 2000857;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637184ULL),((void*)545531580928ULL),6144UL);
stats[859]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534310912ULL),((void*)545531574784ULL),((void*)545533706240ULL),((void*)548073926656ULL));
stats[860]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534284288ULL),((void*)545532637184ULL),((void*)545533706496ULL),((void*)548073918464ULL));
stats[861]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545534317056ULL),((void*)545534310912ULL),((void*)545534284288ULL));
stats[862]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545533791232ULL),((void*)545533807872ULL),((void*)545534310912ULL),((void*)545534284288ULL),((void*)545534317056ULL),((void*)545533800448ULL));
stats[863]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545534310912ULL),((void*)545533791232ULL));
stats[864]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534310912ULL),((void*)545534317056ULL));
stats[865]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000864;}
stats[866]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000865;}
{struct Submit submit={5,6000,0,3,0,0,18446743527035566080ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000865;stats[0]++;stats[1]+=3;}
stats[867]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,1024UL))return 2000866;
stats[868]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545534310912ULL),((void*)545531569920ULL),((void*)545534317056ULL),((void*)548073906176ULL));
stats[869]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545534311936ULL),((void*)545534310912ULL),((void*)545534292480ULL));
stats[870]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545531568128ULL),((void*)545534311936ULL),((void*)545533706240ULL));
stats[871]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000870;}
stats[872]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000871;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225463808ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000871;stats[0]++;stats[1]+=3;}
stats[873]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531568896ULL,6144UL))return 2000872;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637952ULL),((void*)545531568896ULL),6144UL);
stats[874]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534310912ULL),((void*)545532637952ULL),((void*)545533706240ULL),((void*)548073897984ULL));
stats[875]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534317056ULL),((void*)545534310912ULL));
stats[876]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545533797376ULL),((void*)545533791232ULL),((void*)545534310912ULL),((void*)545534317056ULL),((void*)545533804800ULL),((void*)545533804544ULL));
stats[877]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533706240ULL),((void*)545533797376ULL));
stats[878]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545992794112ULL)(((void*)545533706496ULL),value0);
stats[879]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545533706752ULL));
stats[880]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545533791232ULL),((void*)545533797376ULL),((void*)545533706240ULL),((void*)545533773568ULL));
stats[881]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545533791232ULL),((void*)545533706240ULL));
stats[882]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000881;}
stats[883]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000882;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225465856ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000882;stats[0]++;stats[1]+=3;}
stats[884]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,20480UL))return 2000883;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),20480UL);
stats[885]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547788808192ULL)(((void*)545533803520ULL),((void*)545532638976ULL),((void*)545533706240ULL),((void*)548214177792ULL));
stats[886]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547788804096ULL)(((void*)545533706240ULL),((void*)545533803520ULL));
stats[887]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547788800000ULL)(((void*)545533773568ULL),((void*)545533803520ULL));
stats[888]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547788795904ULL)(((void*)545533773824ULL),((void*)545533803520ULL));
stats[889]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545992781824ULL)(((void*)545533824000ULL),((void*)545533803520ULL),((void*)545533706240ULL),((void*)545533785856ULL),((void*)545546043392ULL),value0);
stats[890]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545992777728ULL)(((void*)545966555136ULL),((void*)545533803520ULL),((void*)545533773568ULL),((void*)545533786880ULL),((void*)545546043392ULL),((void*)545533773824ULL),value0);
stats[891]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547788783616ULL)(((void*)545533803520ULL),((void*)545533824000ULL),((void*)545966555136ULL),((void*)545533706496ULL));
stats[892]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533819904ULL),((void*)545533803520ULL));
stats[893]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545533819904ULL),((void*)545533706240ULL));
stats[894]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000893;}
stats[895]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000894;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225467904ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000894;stats[0]++;stats[1]+=3;}
stats[896]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531572480ULL,6144UL))return 2000895;
stats[897]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533791232ULL),((void*)545531572480ULL),((void*)545533706240ULL),((void*)548073873408ULL));
stats[898]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533706240ULL),((void*)545533791232ULL));
stats[899]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545534310912ULL),((void*)545533797376ULL),((void*)545533791232ULL),((void*)545533706240ULL),((void*)545533779712ULL));
stats[900]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534317056ULL),((void*)545534310912ULL));
stats[901]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534284288ULL),((void*)545534310912ULL),((void*)545534317056ULL),((void*)545533776640ULL));
stats[902]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534284288ULL),((void*)545533706240ULL));
stats[903]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000902;}
stats[904]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000903;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225469952ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000903;stats[0]++;stats[1]+=3;}
stats[905]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,49152UL))return 2000904;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),49152UL);
stats[906]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545533791232ULL),((void*)545532638976ULL),((void*)545533706240ULL),((void*)548113432576ULL));
stats[907]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545533840384ULL),((void*)545533791232ULL));
stats[908]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545533864960ULL),((void*)545533791232ULL));
stats[909]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545533791232ULL),((void*)545533840384ULL),((void*)545533864960ULL),((void*)545533706752ULL));
stats[910]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545533815808ULL),((void*)545533791232ULL));
stats[911]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545533773568ULL),((void*)545533791232ULL));
stats[912]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533791232ULL),((void*)545533815808ULL));
stats[913]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545534284288ULL),((void*)545533773568ULL));
stats[914]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545533791232ULL),((void*)545534317056ULL));
stats[915]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531572480ULL),((void*)545534284288ULL),((void*)545534317312ULL));
stats[916]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000915;}
stats[917]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000916;}
stats[918]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000917;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225472000ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000917;stats[0]++;stats[1]+=3;}
stats[919]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531572480ULL)[r];unsigned b=((const unsigned*)545531572480ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000918;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225474048ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000918;stats[0]++;stats[1]+=3;}
stats[920]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531574784ULL,6144UL))return 2000919;
stats[921]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531580928ULL,6144UL))return 2000920;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637184ULL),((void*)545531580928ULL),6144UL);
stats[922]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533773568ULL),((void*)545531574784ULL),((void*)545534317056ULL),((void*)548073889792ULL));
stats[923]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534284288ULL),((void*)545532637184ULL),((void*)545534317312ULL),((void*)548073881600ULL));
stats[924]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545534317056ULL),((void*)545533773568ULL),((void*)545534284288ULL));
stats[925]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545533791232ULL),((void*)545534310912ULL),((void*)545533773568ULL),((void*)545534284288ULL),((void*)545534317056ULL),((void*)545533782784ULL));
stats[926]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545534310912ULL),((void*)545533791232ULL));
stats[927]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534310912ULL),((void*)545534317056ULL));
stats[928]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000927;}
stats[929]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000928;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225476096ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000928;stats[0]++;stats[1]+=3;}
stats[930]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,1024UL))return 2000929;
stats[931]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545534310912ULL),((void*)545531569920ULL),((void*)545534317056ULL),((void*)548073869312ULL));
stats[932]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545534311936ULL),((void*)545534310912ULL),((void*)545534293504ULL));
stats[933]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545531568128ULL),((void*)545534311936ULL),((void*)545533706240ULL));
stats[934]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000933;}
stats[935]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000934;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225478144ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000934;stats[0]++;stats[1]+=3;}
stats[936]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531568896ULL,6144UL))return 2000935;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637952ULL),((void*)545531568896ULL),6144UL);
stats[937]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534310912ULL),((void*)545532637952ULL),((void*)545533706240ULL),((void*)548073861120ULL));
stats[938]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534317056ULL),((void*)545534310912ULL));
stats[939]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545534284288ULL),((void*)545533791232ULL),((void*)545534310912ULL),((void*)545534317056ULL),((void*)545533788160ULL),((void*)545533787904ULL));
stats[940]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533706240ULL),((void*)545534284288ULL));
stats[941]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545992794112ULL)(((void*)545533706496ULL),value0);
stats[942]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545533706752ULL));
stats[943]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534310912ULL),((void*)545534284288ULL),((void*)545533706240ULL),((void*)545533756928ULL));
stats[944]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534310912ULL),((void*)545533706240ULL));
stats[945]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000944;}
stats[946]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000945;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225480192ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000945;stats[0]++;stats[1]+=3;}
stats[947]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,10240UL))return 2000946;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),10240UL);
stats[948]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789144064ULL)(((void*)545533773568ULL),((void*)545532638976ULL),((void*)545533706240ULL),((void*)548214165504ULL));
stats[949]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789139968ULL)(((void*)545533706240ULL),((void*)545533773568ULL));
stats[950]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789135872ULL)(((void*)545533756928ULL),((void*)545533773568ULL));
stats[951]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789131776ULL)(((void*)545533757184ULL),((void*)545533773568ULL));
stats[952]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545992790016ULL)(((void*)545533783808ULL),((void*)545533773568ULL),((void*)545533706240ULL),((void*)545533769216ULL),((void*)545930379264ULL),value0);
stats[953]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545992785920ULL)(((void*)545966030848ULL),((void*)545533773568ULL),((void*)545533756928ULL),((void*)545533769728ULL),((void*)545930379264ULL),((void*)545533757184ULL),value0);
stats[954]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545533773568ULL),((void*)545533783808ULL),((void*)545966030848ULL),((void*)545533706496ULL));
stats[955]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545533781760ULL),((void*)545533773568ULL));
stats[956]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531568128ULL),((void*)545533781760ULL),((void*)545533706240ULL));
stats[957]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000956;}
stats[958]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000957;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225482240ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000957;stats[0]++;stats[1]+=3;}
stats[959]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531570432ULL,6144UL))return 2000958;
stats[960]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534310912ULL),((void*)545531570432ULL),((void*)545533706240ULL),((void*)548073836544ULL));
stats[961]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534317056ULL),((void*)545534310912ULL));
stats[962]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545533773568ULL),((void*)545534284288ULL),((void*)545534310912ULL),((void*)545534317056ULL),((void*)545533763072ULL));
stats[963]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533706240ULL),((void*)545533773568ULL));
stats[964]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534310912ULL),((void*)545533773568ULL),((void*)545533706240ULL),((void*)545533760000ULL));
stats[965]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534310912ULL),((void*)545534317056ULL));
stats[966]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000965;}
stats[967]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000966;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225484288ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000966;stats[0]++;stats[1]+=3;}
stats[968]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,49152UL))return 2000967;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),49152UL);
stats[969]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545533779712ULL),((void*)545532638976ULL),((void*)545534317056ULL),((void*)548113383424ULL));
stats[970]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545533828864ULL),((void*)545533779712ULL));
stats[971]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545533853440ULL),((void*)545533779712ULL));
stats[972]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545533779712ULL),((void*)545533828864ULL),((void*)545533853440ULL),((void*)545533706752ULL));
stats[973]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545533804288ULL),((void*)545533779712ULL));
stats[974]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545533756928ULL),((void*)545533779712ULL));
stats[975]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533779712ULL),((void*)545533804288ULL));
stats[976]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545534284288ULL),((void*)545533756928ULL));
stats[977]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545533779712ULL),((void*)545533706240ULL));
stats[978]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531572480ULL),((void*)545534284288ULL),((void*)545533706496ULL));
stats[979]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000978;}
stats[980]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000979;}
stats[981]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000980;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225486336ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000980;stats[0]++;stats[1]+=3;}
stats[982]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531572480ULL)[r];unsigned b=((const unsigned*)545531572480ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000981;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225488384ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000981;stats[0]++;stats[1]+=3;}
stats[983]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531574784ULL,6144UL))return 2000982;
stats[984]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531580928ULL,6144UL))return 2000983;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637184ULL),((void*)545531580928ULL),6144UL);
stats[985]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534310912ULL),((void*)545531574784ULL),((void*)545533706240ULL),((void*)548073852928ULL));
stats[986]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533756928ULL),((void*)545532637184ULL),((void*)545533706496ULL),((void*)548073844736ULL));
stats[987]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545534317056ULL),((void*)545534310912ULL),((void*)545533756928ULL));
stats[988]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545534284288ULL),((void*)545533773568ULL),((void*)545534310912ULL),((void*)545533756928ULL),((void*)545534317056ULL),((void*)545533766144ULL));
stats[989]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545534310912ULL),((void*)545534284288ULL));
stats[990]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534310912ULL),((void*)545534317056ULL));
stats[991]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000990;}
stats[992]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000991;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225490432ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000991;stats[0]++;stats[1]+=3;}
stats[993]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,1024UL))return 2000992;
stats[994]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545534290432ULL),((void*)545531569920ULL),((void*)545534317056ULL),((void*)548073832448ULL));
stats[995]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545534291456ULL),((void*)545534290432ULL),((void*)545534294528ULL));
stats[996]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545531568128ULL),((void*)545534291456ULL),((void*)545533706240ULL));
stats[997]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000996;}
stats[998]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000997;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225492480ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000997;stats[0]++;stats[1]+=3;}
stats[999]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531568896ULL,6144UL))return 2000998;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637952ULL),((void*)545531568896ULL),6144UL);
stats[1000]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534310912ULL),((void*)545532637952ULL),((void*)545533706240ULL),((void*)548073824256ULL));
stats[1001]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534317056ULL),((void*)545534310912ULL));
stats[1002]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545533756928ULL),((void*)545534284288ULL),((void*)545534310912ULL),((void*)545534317056ULL),((void*)545533770496ULL),((void*)545533770240ULL));
stats[1003]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533706240ULL),((void*)545533756928ULL));
stats[1004]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545992794112ULL)(((void*)545533706496ULL),value0);
stats[1005]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545533706752ULL));
stats[1006]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534310912ULL),((void*)545533756928ULL),((void*)545533706240ULL),((void*)545533740288ULL));
stats[1007]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534310912ULL),((void*)545533706240ULL));
stats[1008]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001007;}
stats[1009]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001008;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225494528ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001008;stats[0]++;stats[1]+=3;}
stats[1010]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,10240UL))return 2001009;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),10240UL);
stats[1011]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789144064ULL)(((void*)545534284288ULL),((void*)545532638976ULL),((void*)545533706240ULL),((void*)548213100544ULL));
stats[1012]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789139968ULL)(((void*)545533706240ULL),((void*)545534284288ULL));
stats[1013]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789135872ULL)(((void*)545534294528ULL),((void*)545534284288ULL));
stats[1014]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789131776ULL)(((void*)545534294784ULL),((void*)545534284288ULL));
stats[1015]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545992790016ULL)(((void*)545533763072ULL),((void*)545534284288ULL),((void*)545533706240ULL),((void*)545533752576ULL),((void*)545930379264ULL),value0);
stats[1016]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545992785920ULL)(((void*)545965506560ULL),((void*)545534284288ULL),((void*)545534294528ULL),((void*)545533753088ULL),((void*)545930379264ULL),((void*)545534294784ULL),value0);
stats[1017]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545534284288ULL),((void*)545533763072ULL),((void*)545965506560ULL),((void*)545533706496ULL));
stats[1018]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545533763072ULL),((void*)545534284288ULL));
stats[1019]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531568128ULL),((void*)545533763072ULL),((void*)545533706240ULL));
stats[1020]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001019;}
stats[1021]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001020;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225955328ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001020;stats[0]++;stats[1]+=3;}
stats[1022]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531570432ULL,6144UL))return 2001021;
stats[1023]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534310912ULL),((void*)545531570432ULL),((void*)545533706240ULL),((void*)548073799680ULL));
stats[1024]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534317056ULL),((void*)545534310912ULL));
stats[1025]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545534284288ULL),((void*)545533756928ULL),((void*)545534310912ULL),((void*)545534317056ULL),((void*)545533746432ULL));
stats[1026]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533706240ULL),((void*)545534284288ULL));
stats[1027]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534310912ULL),((void*)545534284288ULL),((void*)545533706240ULL),((void*)545533743360ULL));
stats[1028]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534310912ULL),((void*)545534317056ULL));
stats[1029]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001028;}
stats[1030]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001029;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225957376ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001029;stats[0]++;stats[1]+=3;}
stats[1031]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,49152UL))return 2001030;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),49152UL);
stats[1032]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545533756928ULL),((void*)545532638976ULL),((void*)545534317056ULL),((void*)548113334272ULL));
stats[1033]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545533806080ULL),((void*)545533756928ULL));
stats[1034]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545533830656ULL),((void*)545533756928ULL));
stats[1035]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545533756928ULL),((void*)545533806080ULL),((void*)545533830656ULL),((void*)545533706752ULL));
stats[1036]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545533781504ULL),((void*)545533756928ULL));
stats[1037]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545533740288ULL),((void*)545533756928ULL));
stats[1038]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533756928ULL),((void*)545533781504ULL));
stats[1039]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545533773312ULL),((void*)545533740288ULL));
stats[1040]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545533756928ULL),((void*)545533706240ULL));
stats[1041]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531572480ULL),((void*)545533773312ULL),((void*)545533706496ULL));
stats[1042]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001041;}
stats[1043]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001042;}
stats[1044]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001043;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225959424ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001043;stats[0]++;stats[1]+=3;}
stats[1045]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531572480ULL)[r];unsigned b=((const unsigned*)545531572480ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001044;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225961472ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001044;stats[0]++;stats[1]+=3;}
stats[1046]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531574784ULL,6144UL))return 2001045;
stats[1047]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531580928ULL,6144UL))return 2001046;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637184ULL),((void*)545531580928ULL),6144UL);
stats[1048]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534310912ULL),((void*)545531574784ULL),((void*)545533706240ULL),((void*)548073816064ULL));
stats[1049]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533740288ULL),((void*)545532637184ULL),((void*)545533706496ULL),((void*)548073807872ULL));
stats[1050]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545534317056ULL),((void*)545534310912ULL),((void*)545533740288ULL));
stats[1051]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545533756928ULL),((void*)545534284288ULL),((void*)545534310912ULL),((void*)545533740288ULL),((void*)545534317056ULL),((void*)545533749504ULL));
stats[1052]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545534310912ULL),((void*)545533756928ULL));
stats[1053]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534310912ULL),((void*)545534317056ULL));
stats[1054]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001053;}
stats[1055]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001054;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225963520ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001054;stats[0]++;stats[1]+=3;}
stats[1056]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,1024UL))return 2001055;
stats[1057]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545534310912ULL),((void*)545531569920ULL),((void*)545534317056ULL),((void*)548073795584ULL));
stats[1058]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545534311936ULL),((void*)545534310912ULL),((void*)545534295552ULL));
stats[1059]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545531568128ULL),((void*)545534311936ULL),((void*)545533706240ULL));
stats[1060]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001059;}
stats[1061]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001060;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225965568ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001060;stats[0]++;stats[1]+=3;}
stats[1062]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531568896ULL,6144UL))return 2001061;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637952ULL),((void*)545531568896ULL),6144UL);
stats[1063]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534310912ULL),((void*)545532637952ULL),((void*)545533706240ULL),((void*)548073787392ULL));
stats[1064]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534317056ULL),((void*)545534310912ULL));
stats[1065]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545534284288ULL),((void*)545533756928ULL),((void*)545534310912ULL),((void*)545534317056ULL),((void*)545533753856ULL),((void*)545533753600ULL));
stats[1066]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533706240ULL),((void*)545534284288ULL));
stats[1067]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545992794112ULL)(((void*)545533706496ULL),value0);
stats[1068]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545533706752ULL));
stats[1069]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534290432ULL),((void*)545534284288ULL),((void*)545533706240ULL),((void*)545533723648ULL));
stats[1070]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534290432ULL),((void*)545533706240ULL));
stats[1071]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001070;}
stats[1072]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001071;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225967616ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001071;stats[0]++;stats[1]+=3;}
stats[1073]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,10240UL))return 2001072;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),10240UL);
stats[1074]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789144064ULL)(((void*)545533740288ULL),((void*)545532638976ULL),((void*)545533706240ULL),((void*)548212772864ULL));
stats[1075]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789139968ULL)(((void*)545533706240ULL),((void*)545533740288ULL));
stats[1076]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789135872ULL)(((void*)545533723648ULL),((void*)545533740288ULL));
stats[1077]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789131776ULL)(((void*)545533723904ULL),((void*)545533740288ULL));
stats[1078]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545992790016ULL)(((void*)545533750528ULL),((void*)545533740288ULL),((void*)545533706240ULL),((void*)545533735936ULL),((void*)545930379264ULL),value0);
stats[1079]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545992785920ULL)(((void*)545964982272ULL),((void*)545533740288ULL),((void*)545533723648ULL),((void*)545533736448ULL),((void*)545930379264ULL),((void*)545533723904ULL),value0);
stats[1080]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545533740288ULL),((void*)545533750528ULL),((void*)545964982272ULL),((void*)545533706496ULL));
stats[1081]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545533748480ULL),((void*)545533740288ULL));
stats[1082]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531568128ULL),((void*)545533748480ULL),((void*)545533706240ULL));
stats[1083]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001082;}
stats[1084]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001083;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225969664ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001083;stats[0]++;stats[1]+=3;}
stats[1085]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531570432ULL,6144UL))return 2001084;
stats[1086]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534290432ULL),((void*)545531570432ULL),((void*)545533706240ULL),((void*)548073762816ULL));
stats[1087]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533706240ULL),((void*)545534290432ULL));
stats[1088]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545534310912ULL),((void*)545534284288ULL),((void*)545534290432ULL),((void*)545533706240ULL),((void*)545533729792ULL));
stats[1089]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534317056ULL),((void*)545534310912ULL));
stats[1090]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534284288ULL),((void*)545534310912ULL),((void*)545534317056ULL),((void*)545533726720ULL));
stats[1091]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534284288ULL),((void*)545533706240ULL));
stats[1092]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001091;}
stats[1093]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001092;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225971712ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001092;stats[0]++;stats[1]+=3;}
stats[1094]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,49152UL))return 2001093;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),49152UL);
stats[1095]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545533740288ULL),((void*)545532638976ULL),((void*)545533706240ULL),((void*)548113285120ULL));
stats[1096]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545533789440ULL),((void*)545533740288ULL));
stats[1097]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545533814016ULL),((void*)545533740288ULL));
stats[1098]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545533740288ULL),((void*)545533789440ULL),((void*)545533814016ULL),((void*)545533706752ULL));
stats[1099]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545533764864ULL),((void*)545533740288ULL));
stats[1100]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545533723648ULL),((void*)545533740288ULL));
stats[1101]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533740288ULL),((void*)545533764864ULL));
stats[1102]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545534284288ULL),((void*)545533723648ULL));
stats[1103]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545533740288ULL),((void*)545534317056ULL));
stats[1104]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531572480ULL),((void*)545534284288ULL),((void*)545534317312ULL));
stats[1105]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001104;}
stats[1106]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001105;}
stats[1107]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001106;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225973760ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001106;stats[0]++;stats[1]+=3;}
stats[1108]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531572480ULL)[r];unsigned b=((const unsigned*)545531572480ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001107;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225975808ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001107;stats[0]++;stats[1]+=3;}
stats[1109]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531574784ULL,6144UL))return 2001108;
stats[1110]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531580928ULL,6144UL))return 2001109;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637184ULL),((void*)545531580928ULL),6144UL);
stats[1111]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533723648ULL),((void*)545531574784ULL),((void*)545534317056ULL),((void*)548073779200ULL));
stats[1112]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534284288ULL),((void*)545532637184ULL),((void*)545534317312ULL),((void*)548073771008ULL));
stats[1113]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545534317056ULL),((void*)545533723648ULL),((void*)545534284288ULL));
stats[1114]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545534290432ULL),((void*)545534310912ULL),((void*)545533723648ULL),((void*)545534284288ULL),((void*)545534317056ULL),((void*)545533732864ULL));
stats[1115]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545534284288ULL),((void*)545534290432ULL));
stats[1116]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534284288ULL),((void*)545533706240ULL));
stats[1117]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001116;}
stats[1118]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001117;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225977856ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001117;stats[0]++;stats[1]+=3;}
stats[1119]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,1024UL))return 2001118;
stats[1120]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545534284288ULL),((void*)545531569920ULL),((void*)545533706240ULL),((void*)548073758720ULL));
stats[1121]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545534285312ULL),((void*)545534284288ULL),((void*)545534296576ULL));
stats[1122]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545531568128ULL),((void*)545534285312ULL),((void*)545533706240ULL));
stats[1123]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001122;}
stats[1124]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001123;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225979904ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001123;stats[0]++;stats[1]+=3;}
stats[1125]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531568896ULL,6144UL))return 2001124;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637952ULL),((void*)545531568896ULL),6144UL);
stats[1126]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534284288ULL),((void*)545532637952ULL),((void*)545533706240ULL),((void*)548073750528ULL));
stats[1127]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533706240ULL),((void*)545534284288ULL));
stats[1128]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545534310912ULL),((void*)545534290432ULL),((void*)545534284288ULL),((void*)545533706240ULL),((void*)545533737216ULL),((void*)545533736960ULL));
stats[1129]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534317056ULL),((void*)545534310912ULL));
stats[1130]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545992794112ULL)(((void*)545534317312ULL),value0);
stats[1131]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545533706240ULL));
stats[1132]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534284288ULL),((void*)545534310912ULL),((void*)545534317056ULL),((void*)545533707008ULL));
stats[1133]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534284288ULL),((void*)545534317056ULL));
stats[1134]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001133;}
stats[1135]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001134;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225981952ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001134;stats[0]++;stats[1]+=3;}
stats[1136]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,10240UL))return 2001135;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),10240UL);
stats[1137]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789144064ULL)(((void*)545534284288ULL),((void*)545532638976ULL),((void*)545534317056ULL),((void*)548212760576ULL));
stats[1138]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789139968ULL)(((void*)545534317056ULL),((void*)545534284288ULL));
stats[1139]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789135872ULL)(((void*)545534294528ULL),((void*)545534284288ULL));
stats[1140]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789131776ULL)(((void*)545534294784ULL),((void*)545534284288ULL));
stats[1141]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545992790016ULL)(((void*)545533723648ULL),((void*)545534284288ULL),((void*)545534317056ULL),((void*)545533719296ULL),((void*)545930379264ULL),value0);
stats[1142]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545992785920ULL)(((void*)545963409408ULL),((void*)545534284288ULL),((void*)545534294528ULL),((void*)545533719808ULL),((void*)545930379264ULL),((void*)545534294784ULL),value0);
stats[1143]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545534284288ULL),((void*)545533723648ULL),((void*)545963409408ULL),((void*)545534317312ULL));
stats[1144]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545533723648ULL),((void*)545534284288ULL));
stats[1145]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531568128ULL),((void*)545533723648ULL),((void*)545534317056ULL));
stats[1146]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001145;}
stats[1147]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001146;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225984000ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001146;stats[0]++;stats[1]+=3;}
stats[1148]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531570432ULL,6144UL))return 2001147;
stats[1149]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534284288ULL),((void*)545531570432ULL),((void*)545534317056ULL),((void*)548073725952ULL));
stats[1150]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534317056ULL),((void*)545534284288ULL));
stats[1151]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545534290432ULL),((void*)545534310912ULL),((void*)545534284288ULL),((void*)545534317056ULL),((void*)545533713152ULL));
stats[1152]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533719296ULL),((void*)545534290432ULL));
stats[1153]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534284288ULL),((void*)545534290432ULL),((void*)545533719296ULL),((void*)545533710080ULL));
stats[1154]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534284288ULL),((void*)545534296576ULL));
stats[1155]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001154;}
stats[1156]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001155;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225986048ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001155;stats[0]++;stats[1]+=3;}
stats[1157]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,49152UL))return 2001156;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),49152UL);
stats[1158]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545533723648ULL),((void*)545532638976ULL),((void*)545534296576ULL),((void*)548113235968ULL));
stats[1159]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545533772800ULL),((void*)545533723648ULL));
stats[1160]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545533797376ULL),((void*)545533723648ULL));
stats[1161]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545533723648ULL),((void*)545533772800ULL),((void*)545533797376ULL),((void*)545533706240ULL));
stats[1162]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545533748224ULL),((void*)545533723648ULL));
stats[1163]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545533706240ULL),((void*)545533723648ULL));
stats[1164]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533723648ULL),((void*)545533748224ULL));
stats[1165]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545533740032ULL),((void*)545533706240ULL));
stats[1166]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545533723648ULL),((void*)545533719296ULL));
stats[1167]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531572480ULL),((void*)545533740032ULL),((void*)545533719552ULL));
stats[1168]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001167;}
stats[1169]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001168;}
stats[1170]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001169;}
{struct Submit submit={5,6000,0,3,0,0,18446743526662995968ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001169;stats[0]++;stats[1]+=3;}
stats[1171]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531572480ULL)[r];unsigned b=((const unsigned*)545531572480ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001170;}
{struct Submit submit={5,6000,0,3,0,0,18446743526662998016ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001170;stats[0]++;stats[1]+=3;}
stats[1172]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531574784ULL,6144UL))return 2001171;
stats[1173]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531580928ULL,6144UL))return 2001172;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637184ULL),((void*)545531580928ULL),6144UL);
stats[1174]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534284288ULL),((void*)545531574784ULL),((void*)545533719296ULL),((void*)548073742336ULL));
stats[1175]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534310912ULL),((void*)545532637184ULL),((void*)545533719552ULL),((void*)548073734144ULL));
stats[1176]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545534317056ULL),((void*)545534284288ULL),((void*)545534310912ULL));
stats[1177]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545533706240ULL),((void*)545534290432ULL),((void*)545534284288ULL),((void*)545534310912ULL),((void*)545534317056ULL),((void*)545533716224ULL));
stats[1178]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545534310912ULL),((void*)545533706240ULL));
stats[1179]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534310912ULL),((void*)545534317056ULL));
stats[1180]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001179;}
stats[1181]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001180;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663000064ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001180;stats[0]++;stats[1]+=3;}
stats[1182]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,1024UL))return 2001181;
stats[1183]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545534310912ULL),((void*)545531569920ULL),((void*)545534317056ULL),((void*)548073721856ULL));
stats[1184]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545534311936ULL),((void*)545534310912ULL),((void*)545534297600ULL));
stats[1185]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545531568128ULL),((void*)545534311936ULL),((void*)545534310912ULL));
stats[1186]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001185;}
stats[1187]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001186;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663002112ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001186;stats[0]++;stats[1]+=3;}
stats[1188]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531568896ULL,6144UL))return 2001187;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637952ULL),((void*)545531568896ULL),6144UL);
stats[1189]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534311168ULL),((void*)545532637952ULL),((void*)545534310912ULL),((void*)548073713664ULL));
stats[1190]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534317312ULL),((void*)545534311168ULL));
stats[1191]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545533712384ULL),((void*)545533706240ULL),((void*)545534311168ULL),((void*)545534317312ULL),((void*)545533720576ULL),((void*)545533720320ULL));
stats[1192]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533706240ULL),((void*)545533712384ULL));
stats[1193]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545992794112ULL)(((void*)545533706496ULL),value0);
stats[1194]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545533706752ULL));
stats[1195]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534310912ULL),((void*)545533712384ULL),((void*)545533706240ULL),((void*)545533942016ULL));
stats[1196]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534310912ULL),((void*)545533706240ULL));
stats[1197]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001196;}
stats[1198]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001197;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663004160ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001197;stats[0]++;stats[1]+=3;}
stats[1199]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,20480UL))return 2001198;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),20480UL);
stats[1200]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547788808192ULL)(((void*)545533718528ULL),((void*)545532638976ULL),((void*)545533706240ULL),((void*)548208357376ULL));
stats[1201]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547788804096ULL)(((void*)545533706240ULL),((void*)545533718528ULL));
stats[1202]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547788800000ULL)(((void*)545533707008ULL),((void*)545533718528ULL));
stats[1203]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547788795904ULL)(((void*)545533707264ULL),((void*)545533718528ULL));
stats[1204]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545992781824ULL)(((void*)545533739008ULL),((void*)545533718528ULL),((void*)545533706240ULL),((void*)545533954304ULL),((void*)545546043392ULL),value0);
stats[1205]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))545992777728ULL)(((void*)545962360832ULL),((void*)545533718528ULL),((void*)545533707008ULL),((void*)545533955328ULL),((void*)545546043392ULL),((void*)545533707264ULL),value0);
stats[1206]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547788783616ULL)(((void*)545533718528ULL),((void*)545533739008ULL),((void*)545962360832ULL),((void*)545533706496ULL));
stats[1207]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533734912ULL),((void*)545533718528ULL));
stats[1208]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545533734912ULL),((void*)545533706240ULL));
stats[1209]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001208;}
stats[1210]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001209;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663006208ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001209;stats[0]++;stats[1]+=3;}
stats[1211]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531572480ULL,6144UL))return 2001210;
stats[1212]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534310912ULL),((void*)545531572480ULL),((void*)545533706240ULL),((void*)548073689088ULL));
stats[1213]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534317056ULL),((void*)545534310912ULL));
stats[1214]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545534284288ULL),((void*)545533712384ULL),((void*)545534310912ULL),((void*)545534317056ULL),((void*)545533948160ULL));
stats[1215]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533706240ULL),((void*)545534284288ULL));
stats[1216]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534310912ULL),((void*)545534284288ULL),((void*)545533706240ULL),((void*)545533945088ULL));
stats[1217]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534310912ULL),((void*)545534317056ULL));
stats[1218]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001217;}
stats[1219]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001218;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663008256ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001218;stats[0]++;stats[1]+=3;}
stats[1220]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,49152UL))return 2001219;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),49152UL);
stats[1221]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545533707008ULL),((void*)545532638976ULL),((void*)545534317056ULL),((void*)548113186816ULL));
stats[1222]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545533756160ULL),((void*)545533707008ULL));
stats[1223]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545533780736ULL),((void*)545533707008ULL));
stats[1224]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545533707008ULL),((void*)545533756160ULL),((void*)545533780736ULL),((void*)545533706752ULL));
stats[1225]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545533731584ULL),((void*)545533707008ULL));
stats[1226]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545534290432ULL),((void*)545533707008ULL));
stats[1227]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533706240ULL),((void*)545533731584ULL));
stats[1228]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545533722624ULL),((void*)545534290432ULL));
stats[1229]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545533706240ULL),((void*)545533954304ULL));
stats[1230]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531572480ULL),((void*)545533722624ULL),((void*)545533954560ULL));
stats[1231]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001230;}
stats[1232]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001231;}
stats[1233]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001232;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663010304ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001232;stats[0]++;stats[1]+=3;}
stats[1234]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531572480ULL)[r];unsigned b=((const unsigned*)545531572480ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001233;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663012352ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001233;stats[0]++;stats[1]+=3;}
stats[1235]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531574784ULL,6144UL))return 2001234;
stats[1236]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531580928ULL,6144UL))return 2001235;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637184ULL),((void*)545531580928ULL),6144UL);
stats[1237]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534310912ULL),((void*)545531574784ULL),((void*)545533954304ULL),((void*)548073705472ULL));
stats[1238]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534290432ULL),((void*)545532637184ULL),((void*)545533954560ULL),((void*)548073697280ULL));
stats[1239]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545534317056ULL),((void*)545534310912ULL),((void*)545534290432ULL));
stats[1240]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545533706240ULL),((void*)545534284288ULL),((void*)545534310912ULL),((void*)545534290432ULL),((void*)545534317056ULL),((void*)545533951232ULL));
stats[1241]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545534310912ULL),((void*)545533706240ULL));
stats[1242]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534310912ULL),((void*)545534317056ULL));
stats[1243]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001242;}
stats[1244]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001243;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663014400ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001243;stats[0]++;stats[1]+=3;}
stats[1245]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,1024UL))return 2001244;
stats[1246]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545534310912ULL),((void*)545531569920ULL),((void*)545534317056ULL),((void*)548073684992ULL));
stats[1247]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545534311936ULL),((void*)545534310912ULL),((void*)545534298624ULL));
stats[1248]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545531568128ULL),((void*)545534311936ULL),((void*)545534310912ULL));
stats[1249]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001248;}
stats[1250]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001249;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663016448ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001249;stats[0]++;stats[1]+=3;}
stats[1251]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531568896ULL,6144UL))return 2001250;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637952ULL),((void*)545531568896ULL),6144UL);
stats[1252]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534311168ULL),((void*)545532637952ULL),((void*)545534310912ULL),((void*)548073676800ULL));
stats[1253]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534317312ULL),((void*)545534311168ULL));
stats[1254]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545534284288ULL),((void*)545533706240ULL),((void*)545534311168ULL),((void*)545534317312ULL),((void*)545533956608ULL),((void*)545533956352ULL));
stats[1255]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534310912ULL),((void*)545534284288ULL));
stats[1256]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545992794112ULL)(((void*)545534311168ULL),value0);
stats[1257]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545534311424ULL));
stats[1258]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534290432ULL),((void*)545534284288ULL),((void*)545534310912ULL),((void*)545534268160ULL));
stats[1259]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534290432ULL),((void*)545534310912ULL));
stats[1260]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001259;}
stats[1261]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001260;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663018496ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001260;stats[0]++;stats[1]+=3;}
stats[1262]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,8192UL))return 2001261;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),8192UL);
stats[1263]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545534290432ULL),((void*)545532638976ULL),((void*)545534310912ULL),((void*)548073631744ULL));
stats[1264]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545534310912ULL),((void*)545534290432ULL));
stats[1265]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545992773632ULL)(((void*)545533706240ULL),((void*)545534290432ULL),((void*)545534310912ULL),((void*)545534280448ULL),((void*)545930379264ULL),value0);
stats[1266]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545534290432ULL),((void*)545533706240ULL),((void*)545963409408ULL),((void*)545534311168ULL));
stats[1267]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545533706240ULL),((void*)545534290432ULL));
stats[1268]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531568128ULL),((void*)545533706240ULL),((void*)545534280448ULL));
stats[1269]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001268;}
stats[1270]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001269;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663020544ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001269;stats[0]++;stats[1]+=3;}
stats[1271]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531570432ULL,6144UL))return 2001270;
stats[1272]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534290432ULL),((void*)545531570432ULL),((void*)545534280448ULL),((void*)548073607168ULL));
stats[1273]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534310912ULL),((void*)545534290432ULL));
stats[1274]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545533706240ULL),((void*)545534284288ULL),((void*)545534290432ULL),((void*)545534310912ULL),((void*)545534274304ULL));
stats[1275]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534280448ULL),((void*)545533706240ULL));
stats[1276]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534284288ULL),((void*)545533706240ULL),((void*)545534280448ULL),((void*)545534271232ULL));
stats[1277]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534284288ULL),((void*)545534310912ULL));
stats[1278]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001277;}
stats[1279]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001278;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663022592ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001278;stats[0]++;stats[1]+=3;}
stats[1280]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,98304UL))return 2001279;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),98304UL);
stats[1281]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545533712384ULL),((void*)545532638976ULL),((void*)545534310912ULL),((void*)548113088512ULL));
stats[1282]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545533810688ULL),((void*)545533712384ULL));
stats[1283]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545533859840ULL),((void*)545533712384ULL));
stats[1284]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545533908992ULL),((void*)545533810688ULL),((void*)545533859840ULL),((void*)545534311424ULL));
stats[1285]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545533712384ULL),((void*)545533908992ULL));
stats[1286]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545533728768ULL),((void*)545533908992ULL));
stats[1287]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545533745152ULL),((void*)545533908992ULL));
stats[1288]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533761536ULL),((void*)545533712384ULL));
stats[1289]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533712384ULL),((void*)545533728768ULL));
stats[1290]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533728768ULL),((void*)545533745152ULL));
stats[1291]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545533761536ULL),((void*)545534280448ULL));
stats[1292]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531572480ULL),((void*)545533712384ULL),((void*)545534280704ULL));
stats[1293]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531576832ULL),((void*)545533728768ULL),((void*)545534310912ULL));
stats[1294]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001293;}
stats[1295]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001294;}
stats[1296]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001295;}
stats[1297]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001296;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663024640ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001296;stats[0]++;stats[1]+=3;}
stats[1298]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531572480ULL)[r];unsigned b=((const unsigned*)545531572480ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001297;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663026688ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001297;stats[0]++;stats[1]+=3;}
stats[1299]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531576832ULL)[r];unsigned b=((const unsigned*)545531576832ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001298;}
{struct Submit submit={5,6000,0,3,0,0,18446743525657411584ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001298;stats[0]++;stats[1]+=3;}
stats[1300]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531581184ULL,6144UL))return 2001299;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637184ULL),((void*)545531581184ULL),6144UL);
stats[1301]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531587328ULL,6144UL))return 2001300;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532643328ULL),((void*)545531587328ULL),6144UL);
stats[1302]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531593472ULL,6144UL))return 2001301;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532649472ULL),((void*)545531593472ULL),6144UL);
stats[1303]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534311168ULL),((void*)545532637184ULL),((void*)545534280448ULL),((void*)548073664512ULL));
stats[1304]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534268160ULL),((void*)545532643328ULL),((void*)545534280704ULL),((void*)548073652224ULL));
stats[1305]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534284288ULL),((void*)545532649472ULL),((void*)545534310912ULL),((void*)548073639936ULL));
stats[1306]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545534317312ULL),((void*)545534311168ULL),((void*)545534268160ULL),((void*)545534284288ULL));
stats[1307]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545534290432ULL),((void*)545533706240ULL),((void*)545534311168ULL),((void*)545534268160ULL),((void*)545534284288ULL),((void*)545534317312ULL),((void*)545534277376ULL));
stats[1308]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545534284288ULL),((void*)545534290432ULL));
stats[1309]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534284288ULL),((void*)545534296576ULL));
stats[1310]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001309;}
stats[1311]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001310;}
{struct Submit submit={5,6000,0,3,0,0,18446743525657413632ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001310;stats[0]++;stats[1]+=3;}
stats[1312]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,1024UL))return 2001311;
stats[1313]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545534296832ULL),((void*)545531569920ULL),((void*)545534296576ULL),((void*)548073619456ULL));
stats[1314]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545534297856ULL),((void*)545534296832ULL),((void*)545534299648ULL));
stats[1315]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545531568128ULL),((void*)545534297856ULL),((void*)545534296576ULL));
stats[1316]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001315;}
stats[1317]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001316;}
{struct Submit submit={5,6000,0,3,0,0,18446743525657415680ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001316;stats[0]++;stats[1]+=3;}
stats[1318]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531568896ULL,6144UL))return 2001317;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637952ULL),((void*)545531568896ULL),6144UL);
stats[1319]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534284288ULL),((void*)545532637952ULL),((void*)545534296576ULL),((void*)548073598976ULL));
stats[1320]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534296576ULL),((void*)545534284288ULL));
stats[1321]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545534310912ULL),((void*)545534290432ULL),((void*)545534284288ULL),((void*)545534296576ULL),((void*)545534281216ULL),((void*)545534280960ULL));
stats[1322]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534317056ULL),((void*)545534310912ULL));
stats[1323]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545992794112ULL)(((void*)545534317312ULL),value0);
stats[1324]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545534268160ULL));
stats[1325]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534268416ULL),((void*)545534310912ULL),((void*)545534317056ULL),((void*)545534252032ULL));
stats[1326]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534268416ULL),((void*)545534317056ULL));
stats[1327]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001326;}
stats[1328]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001327;}
{struct Submit submit={5,6000,0,3,0,0,18446743525657417728ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001327;stats[0]++;stats[1]+=3;}
stats[1329]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,8192UL))return 2001328;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),8192UL);
stats[1330]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545534268416ULL),((void*)545532638976ULL),((void*)545534317056ULL),((void*)548073566208ULL));
stats[1331]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545534317056ULL),((void*)545534268416ULL));
stats[1332]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545992773632ULL)(((void*)545534276608ULL),((void*)545534268416ULL),((void*)545534317056ULL),((void*)545534264320ULL),((void*)545930379264ULL),value0);
stats[1333]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545534268416ULL),((void*)545534276608ULL),((void*)545963409408ULL),((void*)545534317312ULL));
stats[1334]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545534276608ULL),((void*)545534268416ULL));
stats[1335]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531568128ULL),((void*)545534276608ULL),((void*)545534264320ULL));
stats[1336]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001335;}
stats[1337]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001336;}
{struct Submit submit={5,6000,0,3,0,0,18446743525657419776ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001336;stats[0]++;stats[1]+=3;}
stats[1338]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531570432ULL,6144UL))return 2001337;
stats[1339]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534268416ULL),((void*)545531570432ULL),((void*)545534264320ULL),((void*)548073558016ULL));
stats[1340]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534317056ULL),((void*)545534268416ULL));
stats[1341]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545534274560ULL),((void*)545534310912ULL),((void*)545534268416ULL),((void*)545534317056ULL),((void*)545534258176ULL));
stats[1342]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534264320ULL),((void*)545534274560ULL));
stats[1343]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534268416ULL),((void*)545534274560ULL),((void*)545534264320ULL),((void*)545534255104ULL));
stats[1344]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534268416ULL),((void*)545534264320ULL));
stats[1345]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001344;}
stats[1346]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001345;}
{struct Submit submit={5,6000,0,3,0,0,18446743525657421824ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001345;stats[0]++;stats[1]+=3;}
stats[1347]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,98304UL))return 2001346;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),98304UL);
stats[1348]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545533706240ULL),((void*)545532638976ULL),((void*)545534264320ULL),((void*)548112990208ULL));
stats[1349]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545533804544ULL),((void*)545533706240ULL));
stats[1350]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545533853696ULL),((void*)545533706240ULL));
stats[1351]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545533902848ULL),((void*)545533804544ULL),((void*)545533853696ULL),((void*)545534268160ULL));
stats[1352]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545534280704ULL),((void*)545533902848ULL));
stats[1353]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545533706240ULL),((void*)545533902848ULL));
stats[1354]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545533722624ULL),((void*)545533902848ULL));
stats[1355]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533739008ULL),((void*)545534280704ULL));
stats[1356]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545534280704ULL),((void*)545533706240ULL));
stats[1357]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533706240ULL),((void*)545533722624ULL));
stats[1358]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545533739008ULL),((void*)545534264320ULL));
stats[1359]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531572480ULL),((void*)545534280704ULL),((void*)545534264576ULL));
stats[1360]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531576832ULL),((void*)545533706240ULL),((void*)545534268160ULL));
stats[1361]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001360;}
stats[1362]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001361;}
stats[1363]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001362;}
stats[1364]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001363;}
{struct Submit submit={5,6000,0,3,0,0,18446743525657423872ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001363;stats[0]++;stats[1]+=3;}
stats[1365]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531572480ULL)[r];unsigned b=((const unsigned*)545531572480ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001364;}
{struct Submit submit={5,6000,0,3,0,0,18446743525657425920ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001364;stats[0]++;stats[1]+=3;}
stats[1366]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531576832ULL)[r];unsigned b=((const unsigned*)545531576832ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001365;}
{struct Submit submit={5,6000,0,3,0,0,18446743525657427968ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001365;stats[0]++;stats[1]+=3;}
stats[1367]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531581184ULL,6144UL))return 2001366;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637184ULL),((void*)545531581184ULL),6144UL);
stats[1368]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531587328ULL,6144UL))return 2001367;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532643328ULL),((void*)545531587328ULL),6144UL);
stats[1369]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531593472ULL,6144UL))return 2001368;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532649472ULL),((void*)545531593472ULL),6144UL);
stats[1370]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534268416ULL),((void*)545532637184ULL),((void*)545534264320ULL),((void*)548073590784ULL));
stats[1371]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534310912ULL),((void*)545532643328ULL),((void*)545534264576ULL),((void*)548073582592ULL));
stats[1372]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534252032ULL),((void*)545532649472ULL),((void*)545534268160ULL),((void*)548073574400ULL));
stats[1373]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545534268160ULL),((void*)545534268416ULL),((void*)545534310912ULL),((void*)545534252032ULL));
stats[1374]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545534280704ULL),((void*)545534274560ULL),((void*)545534268416ULL),((void*)545534310912ULL),((void*)545534252032ULL),((void*)545534268160ULL),((void*)545534261248ULL));
stats[1375]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545534310912ULL),((void*)545534280704ULL));
stats[1376]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534310912ULL),((void*)545534317056ULL));
stats[1377]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001376;}
stats[1378]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001377;}
{struct Submit submit={5,6000,0,3,0,0,18446743525657430016ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001377;stats[0]++;stats[1]+=3;}
stats[1379]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,1024UL))return 2001378;
stats[1380]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545534310912ULL),((void*)545531569920ULL),((void*)545534317056ULL),((void*)548073553920ULL));
stats[1381]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545534311936ULL),((void*)545534310912ULL),((void*)545534300672ULL));
stats[1382]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545531568128ULL),((void*)545534311936ULL),((void*)545534310912ULL));
stats[1383]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001382;}
stats[1384]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001383;}
{struct Submit submit={5,6000,0,3,0,0,18446743525657432064ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001383;stats[0]++;stats[1]+=3;}
stats[1385]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531568896ULL,6144UL))return 2001384;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637952ULL),((void*)545531568896ULL),6144UL);
stats[1386]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534311168ULL),((void*)545532637952ULL),((void*)545534310912ULL),((void*)548073545728ULL));
stats[1387]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534317312ULL),((void*)545534311168ULL));
stats[1388]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545534268160ULL),((void*)545534280704ULL),((void*)545534311168ULL),((void*)545534317312ULL),((void*)545534265088ULL),((void*)545534264832ULL));
stats[1389]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534310912ULL),((void*)545534268160ULL));
stats[1390]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545992794112ULL)(((void*)545534311168ULL),value0);
stats[1391]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545534311424ULL));
stats[1392]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534252032ULL),((void*)545534268160ULL),((void*)545534310912ULL),((void*)545534235904ULL));
stats[1393]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534252032ULL),((void*)545534310912ULL));
stats[1394]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001393;}
stats[1395]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001394;}
{struct Submit submit={5,6000,0,3,0,0,18446743525657434112ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001394;stats[0]++;stats[1]+=3;}
stats[1396]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,8192UL))return 2001395;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),8192UL);
stats[1397]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545534252032ULL),((void*)545532638976ULL),((void*)545534310912ULL),((void*)548073512960ULL));
stats[1398]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545534310912ULL),((void*)545534252032ULL));
stats[1399]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545992773632ULL)(((void*)545534274304ULL),((void*)545534252032ULL),((void*)545534310912ULL),((void*)545534248192ULL),((void*)545930379264ULL),value0);
stats[1400]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545534252032ULL),((void*)545534274304ULL),((void*)545963409408ULL),((void*)545534311168ULL));
stats[1401]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545534274304ULL),((void*)545534252032ULL));
stats[1402]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531568128ULL),((void*)545534274304ULL),((void*)545534248192ULL));
stats[1403]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001402;}
stats[1404]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001403;}
{struct Submit submit={5,6000,0,3,0,0,18446743525657436160ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001403;stats[0]++;stats[1]+=3;}
stats[1405]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531570432ULL,6144UL))return 2001404;
stats[1406]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534252032ULL),((void*)545531570432ULL),((void*)545534248192ULL),((void*)548073504768ULL));
stats[1407]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534310912ULL),((void*)545534252032ULL));
stats[1408]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545534258176ULL),((void*)545534268160ULL),((void*)545534252032ULL),((void*)545534310912ULL),((void*)545534242048ULL));
stats[1409]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534248192ULL),((void*)545534258176ULL));
stats[1410]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534252032ULL),((void*)545534258176ULL),((void*)545534248192ULL),((void*)545534238976ULL));
stats[1411]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534252032ULL),((void*)545534310912ULL));
stats[1412]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001411;}
stats[1413]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001412;}
{struct Submit submit={5,6000,0,3,0,0,18446743525657438208ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001412;stats[0]++;stats[1]+=3;}
stats[1414]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,98304UL))return 2001413;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),98304UL);
stats[1415]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545533706240ULL),((void*)545532638976ULL),((void*)545534310912ULL),((void*)548112891904ULL));
stats[1416]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545533804544ULL),((void*)545533706240ULL));
stats[1417]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545533853696ULL),((void*)545533706240ULL));
stats[1418]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545533902848ULL),((void*)545533804544ULL),((void*)545533853696ULL),((void*)545534311424ULL));
stats[1419]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545534264320ULL),((void*)545533902848ULL));
stats[1420]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545534280704ULL),((void*)545533902848ULL));
stats[1421]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545533706240ULL),((void*)545533902848ULL));
stats[1422]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533722624ULL),((void*)545534264320ULL));
stats[1423]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545534264320ULL),((void*)545534280704ULL));
stats[1424]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545534280704ULL),((void*)545533706240ULL));
stats[1425]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545533722624ULL),((void*)545534248192ULL));
stats[1426]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531572480ULL),((void*)545534264320ULL),((void*)545534248448ULL));
stats[1427]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531576832ULL),((void*)545534280704ULL),((void*)545534297088ULL));
stats[1428]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001427;}
stats[1429]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001428;}
stats[1430]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001429;}
stats[1431]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001430;}
{struct Submit submit={5,6000,0,3,0,0,18446743525657440256ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001430;stats[0]++;stats[1]+=3;}
stats[1432]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531572480ULL)[r];unsigned b=((const unsigned*)545531572480ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001431;}
{struct Submit submit={5,6000,0,3,0,0,18446743525657442304ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001431;stats[0]++;stats[1]+=3;}
stats[1433]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531576832ULL)[r];unsigned b=((const unsigned*)545531576832ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001432;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204609536ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001432;stats[0]++;stats[1]+=3;}
stats[1434]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531581184ULL,6144UL))return 2001433;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637184ULL),((void*)545531581184ULL),6144UL);
stats[1435]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531587328ULL,6144UL))return 2001434;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532643328ULL),((void*)545531587328ULL),6144UL);
stats[1436]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531593472ULL,6144UL))return 2001435;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532649472ULL),((void*)545531593472ULL),6144UL);
stats[1437]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534252032ULL),((void*)545532637184ULL),((void*)545534248192ULL),((void*)548073537536ULL));
stats[1438]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534310912ULL),((void*)545532643328ULL),((void*)545534248448ULL),((void*)548073529344ULL));
stats[1439]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534235904ULL),((void*)545532649472ULL),((void*)545534297088ULL),((void*)548073521152ULL));
stats[1440]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545534317056ULL),((void*)545534252032ULL),((void*)545534310912ULL),((void*)545534235904ULL));
stats[1441]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545534264320ULL),((void*)545534258176ULL),((void*)545534252032ULL),((void*)545534310912ULL),((void*)545534235904ULL),((void*)545534317056ULL),((void*)545534245120ULL));
stats[1442]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545534310912ULL),((void*)545534264320ULL));
stats[1443]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534310912ULL),((void*)545534317056ULL));
stats[1444]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001443;}
stats[1445]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001444;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204611584ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001444;stats[0]++;stats[1]+=3;}
stats[1446]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,1024UL))return 2001445;
stats[1447]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545534310912ULL),((void*)545531569920ULL),((void*)545534317056ULL),((void*)548073500672ULL));
stats[1448]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545534311936ULL),((void*)545534310912ULL),((void*)545534301696ULL));
stats[1449]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545531568128ULL),((void*)545534311936ULL),((void*)545534310912ULL));
stats[1450]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001449;}
stats[1451]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001450;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204613632ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001450;stats[0]++;stats[1]+=3;}
stats[1452]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531568896ULL,6144UL))return 2001451;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637952ULL),((void*)545531568896ULL),6144UL);
stats[1453]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534311168ULL),((void*)545532637952ULL),((void*)545534310912ULL),((void*)548073492480ULL));
stats[1454]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534317312ULL),((void*)545534311168ULL));
stats[1455]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545534252032ULL),((void*)545534264320ULL),((void*)545534311168ULL),((void*)545534317312ULL),((void*)545534248960ULL),((void*)545534248704ULL));
stats[1456]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534310912ULL),((void*)545534252032ULL));
stats[1457]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545992794112ULL)(((void*)545534311168ULL),value0);
stats[1458]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545534311424ULL));
stats[1459]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534235904ULL),((void*)545534252032ULL),((void*)545534310912ULL),((void*)545534219776ULL));
stats[1460]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534235904ULL),((void*)545534310912ULL));
stats[1461]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001460;}
stats[1462]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001461;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204615680ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001461;stats[0]++;stats[1]+=3;}
stats[1463]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,8192UL))return 2001462;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),8192UL);
stats[1464]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545534235904ULL),((void*)545532638976ULL),((void*)545534310912ULL),((void*)548073459712ULL));
stats[1465]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545534310912ULL),((void*)545534235904ULL));
stats[1466]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545992773632ULL)(((void*)545534258176ULL),((void*)545534235904ULL),((void*)545534310912ULL),((void*)545534232064ULL),((void*)545930379264ULL),value0);
stats[1467]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545534235904ULL),((void*)545534258176ULL),((void*)545963409408ULL),((void*)545534311168ULL));
stats[1468]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545534258176ULL),((void*)545534235904ULL));
stats[1469]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531568128ULL),((void*)545534258176ULL),((void*)545534232064ULL));
stats[1470]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001469;}
stats[1471]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001470;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204617728ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001470;stats[0]++;stats[1]+=3;}
stats[1472]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531570432ULL,6144UL))return 2001471;
stats[1473]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534235904ULL),((void*)545531570432ULL),((void*)545534232064ULL),((void*)548073451520ULL));
stats[1474]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534310912ULL),((void*)545534235904ULL));
stats[1475]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545534242048ULL),((void*)545534252032ULL),((void*)545534235904ULL),((void*)545534310912ULL),((void*)545534225920ULL));
stats[1476]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534232064ULL),((void*)545534242048ULL));
stats[1477]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534235904ULL),((void*)545534242048ULL),((void*)545534232064ULL),((void*)545534222848ULL));
stats[1478]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534235904ULL),((void*)545534310912ULL));
stats[1479]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001478;}
stats[1480]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001479;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204619776ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001479;stats[0]++;stats[1]+=3;}
stats[1481]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,98304UL))return 2001480;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),98304UL);
stats[1482]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545533706240ULL),((void*)545532638976ULL),((void*)545534310912ULL),((void*)548111548416ULL));
stats[1483]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545534248192ULL),((void*)545533706240ULL));
stats[1484]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545533804544ULL),((void*)545533706240ULL));
stats[1485]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545533706240ULL),((void*)545534248192ULL),((void*)545533804544ULL),((void*)545534311424ULL));
stats[1486]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545534248192ULL),((void*)545533706240ULL));
stats[1487]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545534264576ULL),((void*)545533706240ULL));
stats[1488]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545534280960ULL),((void*)545533706240ULL));
stats[1489]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533706240ULL),((void*)545534248192ULL));
stats[1490]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545534248192ULL),((void*)545534264576ULL));
stats[1491]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545534264576ULL),((void*)545534280960ULL));
stats[1492]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545533706240ULL),((void*)545534232064ULL));
stats[1493]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531572480ULL),((void*)545534248192ULL),((void*)545534232320ULL));
stats[1494]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531576832ULL),((void*)545534264576ULL),((void*)545534235904ULL));
stats[1495]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001494;}
stats[1496]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001495;}
stats[1497]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001496;}
stats[1498]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001497;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204621824ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001497;stats[0]++;stats[1]+=3;}
stats[1499]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531572480ULL)[r];unsigned b=((const unsigned*)545531572480ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001498;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204623872ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001498;stats[0]++;stats[1]+=3;}
stats[1500]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531576832ULL)[r];unsigned b=((const unsigned*)545531576832ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001499;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204625920ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001499;stats[0]++;stats[1]+=3;}
stats[1501]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531581184ULL,6144UL))return 2001500;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637184ULL),((void*)545531581184ULL),6144UL);
stats[1502]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531587328ULL,6144UL))return 2001501;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532643328ULL),((void*)545531587328ULL),6144UL);
stats[1503]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531593472ULL,6144UL))return 2001502;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532649472ULL),((void*)545531593472ULL),6144UL);
stats[1504]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534310912ULL),((void*)545532637184ULL),((void*)545534232064ULL),((void*)548073484288ULL));
stats[1505]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534219776ULL),((void*)545532643328ULL),((void*)545534232320ULL),((void*)548073476096ULL));
stats[1506]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534248192ULL),((void*)545532649472ULL),((void*)545534235904ULL),((void*)548073467904ULL));
stats[1507]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545534317056ULL),((void*)545534310912ULL),((void*)545534219776ULL),((void*)545534248192ULL));
stats[1508]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545534235904ULL),((void*)545534242048ULL),((void*)545534310912ULL),((void*)545534219776ULL),((void*)545534248192ULL),((void*)545534317056ULL),((void*)545534228992ULL));
stats[1509]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545534310912ULL),((void*)545534235904ULL));
stats[1510]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534310912ULL),((void*)545534317056ULL));
stats[1511]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001510;}
stats[1512]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001511;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204627968ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001511;stats[0]++;stats[1]+=3;}
stats[1513]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,1024UL))return 2001512;
stats[1514]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545534310912ULL),((void*)545531569920ULL),((void*)545534317056ULL),((void*)548073447424ULL));
stats[1515]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545534311936ULL),((void*)545534310912ULL),((void*)545534302720ULL));
stats[1516]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545531568128ULL),((void*)545534311936ULL),((void*)545534310912ULL));
stats[1517]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001516;}
stats[1518]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001517;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204630016ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001517;stats[0]++;stats[1]+=3;}
stats[1519]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531568896ULL,6144UL))return 2001518;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637952ULL),((void*)545531568896ULL),6144UL);
stats[1520]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534311168ULL),((void*)545532637952ULL),((void*)545534310912ULL),((void*)548073439232ULL));
stats[1521]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534317312ULL),((void*)545534311168ULL));
stats[1522]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545534219776ULL),((void*)545534235904ULL),((void*)545534311168ULL),((void*)545534317312ULL),((void*)545534232832ULL),((void*)545534232576ULL));
stats[1523]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534310912ULL),((void*)545534219776ULL));
stats[1524]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545992794112ULL)(((void*)545534311168ULL),value0);
stats[1525]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545534311424ULL));
stats[1526]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534225920ULL),((void*)545534219776ULL),((void*)545534310912ULL),((void*)545534203136ULL));
stats[1527]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534225920ULL),((void*)545534310912ULL));
stats[1528]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001527;}
stats[1529]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001528;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204632064ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001528;stats[0]++;stats[1]+=3;}
stats[1530]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,16384UL))return 2001529;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),16384UL);
stats[1531]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547578646528ULL)(((void*)545534225920ULL),((void*)545532638976ULL),((void*)545534310912ULL),((void*)548073398272ULL));
stats[1532]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547578642432ULL)(((void*)545534310912ULL),((void*)545534225920ULL));
stats[1533]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545992769536ULL)(((void*)545534242304ULL),((void*)545534225920ULL),((void*)545534310912ULL),((void*)545534215424ULL),((void*)545546043392ULL),value0);
stats[1534]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547788783616ULL)(((void*)545534225920ULL),((void*)545534242304ULL),((void*)545962360832ULL),((void*)545534311168ULL));
stats[1535]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545534242304ULL),((void*)545534225920ULL));
stats[1536]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545534242304ULL),((void*)545534310912ULL));
stats[1537]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001536;}
stats[1538]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001537;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204634112ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001537;stats[0]++;stats[1]+=3;}
stats[1539]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531572480ULL,6144UL))return 2001538;
stats[1540]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534225920ULL),((void*)545531572480ULL),((void*)545534310912ULL),((void*)548073381888ULL));
stats[1541]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534310912ULL),((void*)545534225920ULL));
stats[1542]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545534232064ULL),((void*)545534219776ULL),((void*)545534225920ULL),((void*)545534310912ULL),((void*)545534209280ULL));
stats[1543]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534310912ULL),((void*)545534232064ULL));
stats[1544]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534219776ULL),((void*)545534232064ULL),((void*)545534310912ULL),((void*)545534206208ULL));
stats[1545]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534219776ULL),((void*)545534310912ULL));
stats[1546]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001545;}
stats[1547]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001546;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204636160ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001546;stats[0]++;stats[1]+=3;}
stats[1548]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,98304UL))return 2001547;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),98304UL);
stats[1549]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545533706240ULL),((void*)545532638976ULL),((void*)545534310912ULL),((void*)548111450112ULL));
stats[1550]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545534238208ULL),((void*)545533706240ULL));
stats[1551]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545533804544ULL),((void*)545533706240ULL));
stats[1552]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545533706240ULL),((void*)545534238208ULL),((void*)545533804544ULL),((void*)545534311424ULL));
stats[1553]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545534238208ULL),((void*)545533706240ULL));
stats[1554]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545534254592ULL),((void*)545533706240ULL));
stats[1555]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545534270976ULL),((void*)545533706240ULL));
stats[1556]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545534287360ULL),((void*)545534238208ULL));
stats[1557]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545534238208ULL),((void*)545534254592ULL));
stats[1558]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545534254592ULL),((void*)545534270976ULL));
stats[1559]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545534287360ULL),((void*)545534215424ULL));
stats[1560]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531572480ULL),((void*)545534238208ULL),((void*)545534215680ULL));
stats[1561]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531576832ULL),((void*)545534254592ULL),((void*)545534215936ULL));
stats[1562]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001561;}
stats[1563]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001562;}
stats[1564]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001563;}
stats[1565]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001564;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204638208ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001564;stats[0]++;stats[1]+=3;}
stats[1566]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531572480ULL)[r];unsigned b=((const unsigned*)545531572480ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001565;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204640256ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001565;stats[0]++;stats[1]+=3;}
stats[1567]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531576832ULL)[r];unsigned b=((const unsigned*)545531576832ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001566;}
{struct Submit submit={5,6000,0,3,0,0,18446743525686542336ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001566;stats[0]++;stats[1]+=3;}
stats[1568]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531581184ULL,6144UL))return 2001567;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637184ULL),((void*)545531581184ULL),6144UL);
stats[1569]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531587328ULL,6144UL))return 2001568;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532643328ULL),((void*)545531587328ULL),6144UL);
stats[1570]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531593472ULL,6144UL))return 2001569;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532649472ULL),((void*)545531593472ULL),6144UL);
stats[1571]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534310912ULL),((void*)545532637184ULL),((void*)545534215424ULL),((void*)548073431040ULL));
stats[1572]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534203136ULL),((void*)545532643328ULL),((void*)545534215680ULL),((void*)548073422848ULL));
stats[1573]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534219776ULL),((void*)545532649472ULL),((void*)545534215936ULL),((void*)548073414656ULL));
stats[1574]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545534317056ULL),((void*)545534310912ULL),((void*)545534203136ULL),((void*)545534219776ULL));
stats[1575]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545534225920ULL),((void*)545534232064ULL),((void*)545534310912ULL),((void*)545534203136ULL),((void*)545534219776ULL),((void*)545534317056ULL),((void*)545534212352ULL));
stats[1576]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545534219776ULL),((void*)545534225920ULL));
stats[1577]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534219776ULL),((void*)545534310912ULL));
stats[1578]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001577;}
stats[1579]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001578;}
{struct Submit submit={5,6000,0,3,0,0,18446743525686544384ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001578;stats[0]++;stats[1]+=3;}
stats[1580]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,1024UL))return 2001579;
stats[1581]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545534219776ULL),((void*)545531569920ULL),((void*)545534310912ULL),((void*)548073377792ULL));
stats[1582]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545534220800ULL),((void*)545534219776ULL),((void*)545534303744ULL));
stats[1583]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545531568128ULL),((void*)545534220800ULL),((void*)545534219776ULL));
stats[1584]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001583;}
stats[1585]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001584;}
{struct Submit submit={5,6000,0,3,0,0,18446743525686546432ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001584;stats[0]++;stats[1]+=3;}
stats[1586]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531568896ULL,6144UL))return 2001585;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637952ULL),((void*)545531568896ULL),6144UL);
stats[1587]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534310912ULL),((void*)545532637952ULL),((void*)545534219776ULL),((void*)548073369600ULL));
stats[1588]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534317056ULL),((void*)545534310912ULL));
stats[1589]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545534219776ULL),((void*)545534225920ULL),((void*)545534310912ULL),((void*)545534317056ULL),((void*)545534216704ULL),((void*)545534216448ULL));
stats[1590]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534310912ULL),((void*)545534219776ULL));
stats[1591]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545992794112ULL)(((void*)545534311168ULL),value0);
stats[1592]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545534311424ULL));
stats[1593]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534203136ULL),((void*)545534219776ULL),((void*)545534310912ULL),((void*)545534187008ULL));
stats[1594]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534203136ULL),((void*)545534310912ULL));
stats[1595]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001594;}
stats[1596]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001595;}
{struct Submit submit={5,6000,0,3,0,0,18446743525686548480ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001595;stats[0]++;stats[1]+=3;}
stats[1597]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,8192UL))return 2001596;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),8192UL);
stats[1598]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545534203136ULL),((void*)545532638976ULL),((void*)545534310912ULL),((void*)548073336832ULL));
stats[1599]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545534310912ULL),((void*)545534203136ULL));
stats[1600]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545992773632ULL)(((void*)545534211328ULL),((void*)545534203136ULL),((void*)545534310912ULL),((void*)545534199296ULL),((void*)545930379264ULL),value0);
stats[1601]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545534203136ULL),((void*)545534211328ULL),((void*)545963409408ULL),((void*)545534311168ULL));
stats[1602]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545534211328ULL),((void*)545534203136ULL));
stats[1603]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531568128ULL),((void*)545534211328ULL),((void*)545534219520ULL));
stats[1604]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001603;}
stats[1605]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001604;}
{struct Submit submit={5,6000,0,3,0,0,18446743525686550528ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001604;stats[0]++;stats[1]+=3;}
stats[1606]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531570432ULL,6144UL))return 2001605;
stats[1607]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534203136ULL),((void*)545531570432ULL),((void*)545534219520ULL),((void*)548073328640ULL));
stats[1608]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534199296ULL),((void*)545534203136ULL));
stats[1609]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545534209280ULL),((void*)545534219776ULL),((void*)545534203136ULL),((void*)545534199296ULL),((void*)545534193152ULL));
stats[1610]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534310912ULL),((void*)545534209280ULL));
stats[1611]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534203136ULL),((void*)545534209280ULL),((void*)545534310912ULL),((void*)545534190080ULL));
stats[1612]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534203136ULL),((void*)545534199296ULL));
stats[1613]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001612;}
stats[1614]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001613;}
{struct Submit submit={5,6000,0,3,0,0,18446743525686552576ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001613;stats[0]++;stats[1]+=3;}
stats[1615]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,98304UL))return 2001614;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),98304UL);
stats[1616]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545533706240ULL),((void*)545532638976ULL),((void*)545534199296ULL),((void*)548111351808ULL));
stats[1617]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545534215424ULL),((void*)545533706240ULL));
stats[1618]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545533804544ULL),((void*)545533706240ULL));
stats[1619]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545533706240ULL),((void*)545534215424ULL),((void*)545533804544ULL),((void*)545534311424ULL));
stats[1620]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545534215424ULL),((void*)545533706240ULL));
stats[1621]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545534231808ULL),((void*)545533706240ULL));
stats[1622]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545534248192ULL),((void*)545533706240ULL));
stats[1623]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545534264576ULL),((void*)545534215424ULL));
stats[1624]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545534215424ULL),((void*)545534231808ULL));
stats[1625]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545534231808ULL),((void*)545534248192ULL));
stats[1626]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545534264576ULL),((void*)545534199296ULL));
stats[1627]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531572480ULL),((void*)545534215424ULL),((void*)545534199552ULL));
stats[1628]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531576832ULL),((void*)545534231808ULL),((void*)545534203136ULL));
stats[1629]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001628;}
stats[1630]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001629;}
stats[1631]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001630;}
stats[1632]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001631;}
{struct Submit submit={5,6000,0,3,0,0,18446743525686554624ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001631;stats[0]++;stats[1]+=3;}
stats[1633]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531572480ULL)[r];unsigned b=((const unsigned*)545531572480ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001632;}
{struct Submit submit={5,6000,0,3,0,0,18446743525686556672ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001632;stats[0]++;stats[1]+=3;}
stats[1634]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531576832ULL)[r];unsigned b=((const unsigned*)545531576832ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001633;}
{struct Submit submit={5,6000,0,3,0,0,18446743525686558720ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001633;stats[0]++;stats[1]+=3;}
stats[1635]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531581184ULL,6144UL))return 2001634;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637184ULL),((void*)545531581184ULL),6144UL);
stats[1636]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531587328ULL,6144UL))return 2001635;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532643328ULL),((void*)545531587328ULL),6144UL);
stats[1637]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531593472ULL,6144UL))return 2001636;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532649472ULL),((void*)545531593472ULL),6144UL);
stats[1638]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534310912ULL),((void*)545532637184ULL),((void*)545534199296ULL),((void*)548073361408ULL));
stats[1639]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534187008ULL),((void*)545532643328ULL),((void*)545534199552ULL),((void*)548073353216ULL));
stats[1640]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534215424ULL),((void*)545532649472ULL),((void*)545534203136ULL),((void*)548073345024ULL));
stats[1641]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545534317056ULL),((void*)545534310912ULL),((void*)545534187008ULL),((void*)545534215424ULL));
stats[1642]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545534203136ULL),((void*)545534209280ULL),((void*)545534310912ULL),((void*)545534187008ULL),((void*)545534215424ULL),((void*)545534317056ULL),((void*)545534196224ULL));
stats[1643]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545534310912ULL),((void*)545534203136ULL));
stats[1644]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534310912ULL),((void*)545534317056ULL));
stats[1645]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001644;}
stats[1646]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001645;}
{struct Submit submit={5,6000,0,3,0,0,18446743525686560768ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001645;stats[0]++;stats[1]+=3;}
stats[1647]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,1024UL))return 2001646;
stats[1648]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545534310912ULL),((void*)545531569920ULL),((void*)545534317056ULL),((void*)548073324544ULL));
stats[1649]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545534311936ULL),((void*)545534310912ULL),((void*)545534304768ULL));
stats[1650]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545531568128ULL),((void*)545534311936ULL),((void*)545534310912ULL));
stats[1651]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001650;}
stats[1652]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001651;}
{struct Submit submit={5,6000,0,3,0,0,18446743525686562816ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001651;stats[0]++;stats[1]+=3;}
stats[1653]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531568896ULL,6144UL))return 2001652;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637952ULL),((void*)545531568896ULL),6144UL);
stats[1654]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534311168ULL),((void*)545532637952ULL),((void*)545534310912ULL),((void*)548073316352ULL));
stats[1655]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534317312ULL),((void*)545534311168ULL));
stats[1656]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545534187008ULL),((void*)545534203136ULL),((void*)545534311168ULL),((void*)545534317312ULL),((void*)545534200064ULL),((void*)545534199808ULL));
stats[1657]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534310912ULL),((void*)545534187008ULL));
stats[1658]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545992794112ULL)(((void*)545534311168ULL),value0);
stats[1659]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545534311424ULL));
stats[1660]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534193152ULL),((void*)545534187008ULL),((void*)545534310912ULL),((void*)545534170880ULL));
stats[1661]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534193152ULL),((void*)545534310912ULL));
stats[1662]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001661;}
stats[1663]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001662;}
{struct Submit submit={5,6000,0,3,0,0,18446743525686564864ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001662;stats[0]++;stats[1]+=3;}
stats[1664]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,8192UL))return 2001663;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),8192UL);
stats[1665]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545534193152ULL),((void*)545532638976ULL),((void*)545534310912ULL),((void*)548073283584ULL));
stats[1666]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545534310912ULL),((void*)545534193152ULL));
stats[1667]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545992773632ULL)(((void*)545534201344ULL),((void*)545534193152ULL),((void*)545534310912ULL),((void*)545534183168ULL),((void*)545930379264ULL),value0);
stats[1668]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545534193152ULL),((void*)545534201344ULL),((void*)545963409408ULL),((void*)545534311168ULL));
stats[1669]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545534201344ULL),((void*)545534193152ULL));
stats[1670]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531568128ULL),((void*)545534201344ULL),((void*)545534183168ULL));
stats[1671]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001670;}
stats[1672]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001671;}
{struct Submit submit={5,6000,0,3,0,0,18446743525686566912ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001671;stats[0]++;stats[1]+=3;}
stats[1673]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531570432ULL,6144UL))return 2001672;
stats[1674]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534193152ULL),((void*)545531570432ULL),((void*)545534183168ULL),((void*)548073275392ULL));
stats[1675]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534310912ULL),((void*)545534193152ULL));
stats[1676]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545534199296ULL),((void*)545534187008ULL),((void*)545534193152ULL),((void*)545534310912ULL),((void*)545534177024ULL));
stats[1677]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534183168ULL),((void*)545534199296ULL));
stats[1678]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534187008ULL),((void*)545534199296ULL),((void*)545534183168ULL),((void*)545534173952ULL));
stats[1679]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534187008ULL),((void*)545534310912ULL));
stats[1680]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001679;}
stats[1681]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001680;}
{struct Submit submit={5,6000,0,3,0,0,18446743525686568960ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001680;stats[0]++;stats[1]+=3;}
stats[1682]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,98304UL))return 2001681;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),98304UL);
stats[1683]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545534205440ULL),((void*)545532638976ULL),((void*)545534310912ULL),((void*)548111253504ULL));
stats[1684]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545533706240ULL),((void*)545534205440ULL));
stats[1685]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545533755392ULL),((void*)545534205440ULL));
stats[1686]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545534205440ULL),((void*)545533706240ULL),((void*)545533755392ULL),((void*)545534311424ULL));
stats[1687]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545534254592ULL),((void*)545534205440ULL));
stats[1688]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545534270976ULL),((void*)545534205440ULL));
stats[1689]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545534287360ULL),((void*)545534205440ULL));
stats[1690]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545534205440ULL),((void*)545534254592ULL));
stats[1691]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545534221824ULL),((void*)545534270976ULL));
stats[1692]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545534238208ULL),((void*)545534287360ULL));
stats[1693]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545534205440ULL),((void*)545534183168ULL));
stats[1694]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531572480ULL),((void*)545534221824ULL),((void*)545534183424ULL));
stats[1695]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531576832ULL),((void*)545534238208ULL),((void*)545534310912ULL));
stats[1696]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001695;}
stats[1697]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001696;}
stats[1698]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001697;}
stats[1699]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001698;}
{struct Submit submit={5,6000,0,3,0,0,18446743525686571008ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001698;stats[0]++;stats[1]+=3;}
stats[1700]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531572480ULL)[r];unsigned b=((const unsigned*)545531572480ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001699;}
{struct Submit submit={5,6000,0,3,0,0,18446743525686573056ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001699;stats[0]++;stats[1]+=3;}
stats[1701]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531576832ULL)[r];unsigned b=((const unsigned*)545531576832ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001700;}
{struct Submit submit={5,6000,0,3,0,0,18446743524131143680ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001700;stats[0]++;stats[1]+=3;}
stats[1702]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531581184ULL,6144UL))return 2001701;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637184ULL),((void*)545531581184ULL),6144UL);
stats[1703]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531587328ULL,6144UL))return 2001702;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532643328ULL),((void*)545531587328ULL),6144UL);
stats[1704]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531593472ULL,6144UL))return 2001703;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532649472ULL),((void*)545531593472ULL),6144UL);
stats[1705]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534311168ULL),((void*)545532637184ULL),((void*)545534183168ULL),((void*)548073308160ULL));
stats[1706]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534170880ULL),((void*)545532643328ULL),((void*)545534183424ULL),((void*)548073299968ULL));
stats[1707]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534187008ULL),((void*)545532649472ULL),((void*)545534310912ULL),((void*)548073291776ULL));
stats[1708]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545534317312ULL),((void*)545534311168ULL),((void*)545534170880ULL),((void*)545534187008ULL));
stats[1709]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545534193152ULL),((void*)545534199296ULL),((void*)545534311168ULL),((void*)545534170880ULL),((void*)545534187008ULL),((void*)545534317312ULL),((void*)545534180096ULL));
stats[1710]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545534187008ULL),((void*)545534193152ULL));
stats[1711]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534187008ULL),((void*)545534310912ULL));
stats[1712]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001711;}
stats[1713]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001712;}
{struct Submit submit={5,6000,0,3,0,0,18446743524131145728ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001712;stats[0]++;stats[1]+=3;}
stats[1714]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,1024UL))return 2001713;
stats[1715]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545534187008ULL),((void*)545531569920ULL),((void*)545534310912ULL),((void*)548073271296ULL));
stats[1716]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545534188032ULL),((void*)545534187008ULL),((void*)545534305792ULL));
stats[1717]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545531568128ULL),((void*)545534188032ULL),((void*)545534187008ULL));
stats[1718]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001717;}
stats[1719]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001718;}
{struct Submit submit={5,6000,0,3,0,0,18446743524131147776ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001718;stats[0]++;stats[1]+=3;}
stats[1720]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531568896ULL,6144UL))return 2001719;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637952ULL),((void*)545531568896ULL),6144UL);
stats[1721]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534310912ULL),((void*)545532637952ULL),((void*)545534187008ULL),((void*)548073263104ULL));
stats[1722]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534317056ULL),((void*)545534310912ULL));
stats[1723]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545534187008ULL),((void*)545534193152ULL),((void*)545534310912ULL),((void*)545534317056ULL),((void*)545534183936ULL),((void*)545534183680ULL));
stats[1724]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534310912ULL),((void*)545534187008ULL));
stats[1725]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545992794112ULL)(((void*)545534311168ULL),value0);
stats[1726]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545534311424ULL));
stats[1727]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534170880ULL),((void*)545534187008ULL),((void*)545534310912ULL),((void*)545534154752ULL));
stats[1728]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534170880ULL),((void*)545534310912ULL));
stats[1729]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001728;}
stats[1730]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001729;}
{struct Submit submit={5,6000,0,3,0,0,18446743524131149824ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001729;stats[0]++;stats[1]+=3;}
stats[1731]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,8192UL))return 2001730;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),8192UL);
stats[1732]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545534170880ULL),((void*)545532638976ULL),((void*)545534310912ULL),((void*)548073230336ULL));
stats[1733]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545534310912ULL),((void*)545534170880ULL));
stats[1734]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545992773632ULL)(((void*)545534193152ULL),((void*)545534170880ULL),((void*)545534310912ULL),((void*)545534167040ULL),((void*)545930379264ULL),value0);
stats[1735]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545534170880ULL),((void*)545534193152ULL),((void*)545963409408ULL),((void*)545534311168ULL));
stats[1736]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545534193152ULL),((void*)545534170880ULL));
stats[1737]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531568128ULL),((void*)545534193152ULL),((void*)545534167040ULL));
stats[1738]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001737;}
stats[1739]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001738;}
{struct Submit submit={5,6000,0,3,0,0,18446743524131151872ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001738;stats[0]++;stats[1]+=3;}
stats[1740]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531570432ULL,6144UL))return 2001739;
stats[1741]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534170880ULL),((void*)545531570432ULL),((void*)545534167040ULL),((void*)548073222144ULL));
stats[1742]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534310912ULL),((void*)545534170880ULL));
stats[1743]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545534177024ULL),((void*)545534187008ULL),((void*)545534170880ULL),((void*)545534310912ULL),((void*)545534160896ULL));
stats[1744]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534167040ULL),((void*)545534177024ULL));
stats[1745]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534170880ULL),((void*)545534177024ULL),((void*)545534167040ULL),((void*)545534157824ULL));
stats[1746]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534170880ULL),((void*)545534310912ULL));
stats[1747]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001746;}
stats[1748]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001747;}
{struct Submit submit={5,6000,0,3,0,0,18446743524131153920ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001747;stats[0]++;stats[1]+=3;}
stats[1749]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,98304UL))return 2001748;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),98304UL);
stats[1750]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545534183168ULL),((void*)545532638976ULL),((void*)545534310912ULL),((void*)548111155200ULL));
stats[1751]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545533706240ULL),((void*)545534183168ULL));
stats[1752]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545533755392ULL),((void*)545534183168ULL));
stats[1753]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545534183168ULL),((void*)545533706240ULL),((void*)545533755392ULL),((void*)545534311424ULL));
stats[1754]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545534232320ULL),((void*)545534183168ULL));
stats[1755]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545534248704ULL),((void*)545534183168ULL));
stats[1756]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545534265088ULL),((void*)545534183168ULL));
stats[1757]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545534281472ULL),((void*)545534232320ULL));
stats[1758]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545534183168ULL),((void*)545534248704ULL));
stats[1759]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545534199552ULL),((void*)545534265088ULL));
stats[1760]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545534281472ULL),((void*)545534167040ULL));
stats[1761]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531572480ULL),((void*)545534183168ULL),((void*)545534167296ULL));
stats[1762]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531576832ULL),((void*)545534199552ULL),((void*)545534170880ULL));
stats[1763]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001762;}
stats[1764]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001763;}
stats[1765]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001764;}
stats[1766]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001765;}
{struct Submit submit={5,6000,0,3,0,0,18446743524131155968ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001765;stats[0]++;stats[1]+=3;}
stats[1767]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531572480ULL)[r];unsigned b=((const unsigned*)545531572480ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001766;}
{struct Submit submit={5,6000,0,3,0,0,18446743524131158016ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001766;stats[0]++;stats[1]+=3;}
stats[1768]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531576832ULL)[r];unsigned b=((const unsigned*)545531576832ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001767;}
{struct Submit submit={5,6000,0,3,0,0,18446743524131160064ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001767;stats[0]++;stats[1]+=3;}
stats[1769]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531581184ULL,6144UL))return 2001768;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637184ULL),((void*)545531581184ULL),6144UL);
stats[1770]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531587328ULL,6144UL))return 2001769;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532643328ULL),((void*)545531587328ULL),6144UL);
stats[1771]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531593472ULL,6144UL))return 2001770;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532649472ULL),((void*)545531593472ULL),6144UL);
stats[1772]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534310912ULL),((void*)545532637184ULL),((void*)545534167040ULL),((void*)548073254912ULL));
stats[1773]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534154752ULL),((void*)545532643328ULL),((void*)545534167296ULL),((void*)548073246720ULL));
stats[1774]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534183168ULL),((void*)545532649472ULL),((void*)545534170880ULL),((void*)548073238528ULL));
stats[1775]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545534317056ULL),((void*)545534310912ULL),((void*)545534154752ULL),((void*)545534183168ULL));
stats[1776]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545534170880ULL),((void*)545534177024ULL),((void*)545534310912ULL),((void*)545534154752ULL),((void*)545534183168ULL),((void*)545534317056ULL),((void*)545534163968ULL));
stats[1777]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545534310912ULL),((void*)545534170880ULL));
stats[1778]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534310912ULL),((void*)545534317056ULL));
stats[1779]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001778;}
stats[1780]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001779;}
{struct Submit submit={5,6000,0,3,0,0,18446743524131162112ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001779;stats[0]++;stats[1]+=3;}
stats[1781]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,1024UL))return 2001780;
stats[1782]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545534310912ULL),((void*)545531569920ULL),((void*)545534317056ULL),((void*)548072824832ULL));
stats[1783]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545534311936ULL),((void*)545534310912ULL),((void*)545534306816ULL));
stats[1784]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545531568128ULL),((void*)545534311936ULL),((void*)545534310912ULL));
stats[1785]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001784;}
stats[1786]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001785;}
{struct Submit submit={5,6000,0,3,0,0,18446743524131164160ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001785;stats[0]++;stats[1]+=3;}
stats[1787]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531568896ULL,6144UL))return 2001786;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637952ULL),((void*)545531568896ULL),6144UL);
stats[1788]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534311168ULL),((void*)545532637952ULL),((void*)545534310912ULL),((void*)548072816640ULL));
stats[1789]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534317312ULL),((void*)545534311168ULL));
stats[1790]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545534154752ULL),((void*)545534170880ULL),((void*)545534311168ULL),((void*)545534317312ULL),((void*)545534167808ULL),((void*)545534167552ULL));
stats[1791]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534310912ULL),((void*)545534154752ULL));
stats[1792]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545992794112ULL)(((void*)545534311168ULL),value0);
stats[1793]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545534311424ULL));
stats[1794]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534160896ULL),((void*)545534154752ULL),((void*)545534310912ULL),((void*)545534138624ULL));
stats[1795]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534160896ULL),((void*)545534310912ULL));
stats[1796]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001795;}
stats[1797]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001796;}
{struct Submit submit={5,6000,0,3,0,0,18446743524131166208ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001796;stats[0]++;stats[1]+=3;}
stats[1798]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,8192UL))return 2001797;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),8192UL);
stats[1799]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545534160896ULL),((void*)545532638976ULL),((void*)545534310912ULL),((void*)548072783872ULL));
stats[1800]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545534310912ULL),((void*)545534160896ULL));
stats[1801]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545992773632ULL)(((void*)545534169088ULL),((void*)545534160896ULL),((void*)545534310912ULL),((void*)545534150912ULL),((void*)545930379264ULL),value0);
stats[1802]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545534160896ULL),((void*)545534169088ULL),((void*)545963409408ULL),((void*)545534311168ULL));
stats[1803]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545534169088ULL),((void*)545534160896ULL));
stats[1804]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531568128ULL),((void*)545534169088ULL),((void*)545534150912ULL));
stats[1805]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001804;}
stats[1806]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001805;}
{struct Submit submit={5,6000,0,3,0,0,18446743524131168256ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001805;stats[0]++;stats[1]+=3;}
stats[1807]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531570432ULL,6144UL))return 2001806;
stats[1808]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534160896ULL),((void*)545531570432ULL),((void*)545534150912ULL),((void*)548072775680ULL));
stats[1809]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534310912ULL),((void*)545534160896ULL));
stats[1810]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545534167040ULL),((void*)545534154752ULL),((void*)545534160896ULL),((void*)545534310912ULL),((void*)545534144768ULL));
stats[1811]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534150912ULL),((void*)545534167040ULL));
stats[1812]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534154752ULL),((void*)545534167040ULL),((void*)545534150912ULL),((void*)545534141696ULL));
stats[1813]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534154752ULL),((void*)545534310912ULL));
stats[1814]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001813;}
stats[1815]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001814;}
{struct Submit submit={5,6000,0,3,0,0,18446743524131170304ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001814;stats[0]++;stats[1]+=3;}
stats[1816]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,98304UL))return 2001815;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),98304UL);
stats[1817]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545534173184ULL),((void*)545532638976ULL),((void*)545534310912ULL),((void*)548111056896ULL));
stats[1818]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545533706240ULL),((void*)545534173184ULL));
stats[1819]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545533755392ULL),((void*)545534173184ULL));
stats[1820]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545534173184ULL),((void*)545533706240ULL),((void*)545533755392ULL),((void*)545534311424ULL));
stats[1821]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545534222336ULL),((void*)545534173184ULL));
stats[1822]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545534238720ULL),((void*)545534173184ULL));
stats[1823]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545534255104ULL),((void*)545534173184ULL));
stats[1824]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545534271488ULL),((void*)545534222336ULL));
stats[1825]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545534287872ULL),((void*)545534238720ULL));
stats[1826]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545534173184ULL),((void*)545534255104ULL));
stats[1827]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545534271488ULL),((void*)545534150912ULL));
stats[1828]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531572480ULL),((void*)545534287872ULL),((void*)545534151168ULL));
stats[1829]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531576832ULL),((void*)545534173184ULL),((void*)545534310912ULL));
stats[1830]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001829;}
stats[1831]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001830;}
stats[1832]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001831;}
stats[1833]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001832;}
{struct Submit submit={5,6000,0,3,0,0,18446743524131172352ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001832;stats[0]++;stats[1]+=3;}
stats[1834]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531572480ULL)[r];unsigned b=((const unsigned*)545531572480ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001833;}
{struct Submit submit={5,6000,0,3,0,0,18446743524131174400ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001833;stats[0]++;stats[1]+=3;}
stats[1835]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531576832ULL)[r];unsigned b=((const unsigned*)545531576832ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001834;}
{struct Submit submit={5,6000,0,3,0,0,18446743526432309248ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001834;stats[0]++;stats[1]+=3;}
stats[1836]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531581184ULL,6144UL))return 2001835;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637184ULL),((void*)545531581184ULL),6144UL);
stats[1837]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531587328ULL,6144UL))return 2001836;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532643328ULL),((void*)545531587328ULL),6144UL);
stats[1838]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531593472ULL,6144UL))return 2001837;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532649472ULL),((void*)545531593472ULL),6144UL);
stats[1839]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534311168ULL),((void*)545532637184ULL),((void*)545534150912ULL),((void*)548072808448ULL));
stats[1840]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534138624ULL),((void*)545532643328ULL),((void*)545534151168ULL),((void*)548072800256ULL));
stats[1841]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534154752ULL),((void*)545532649472ULL),((void*)545534310912ULL),((void*)548072792064ULL));
stats[1842]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545534317312ULL),((void*)545534311168ULL),((void*)545534138624ULL),((void*)545534154752ULL));
stats[1843]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545534160896ULL),((void*)545534167040ULL),((void*)545534311168ULL),((void*)545534138624ULL),((void*)545534154752ULL),((void*)545534317312ULL),((void*)545534147840ULL));
stats[1844]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545534154752ULL),((void*)545534160896ULL));
stats[1845]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534154752ULL),((void*)545534310912ULL));
stats[1846]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001845;}
stats[1847]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001846;}
{struct Submit submit={5,6000,0,3,0,0,18446743526432311296ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001846;stats[0]++;stats[1]+=3;}
stats[1848]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,1024UL))return 2001847;
stats[1849]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545534154752ULL),((void*)545531569920ULL),((void*)545534310912ULL),((void*)548072771584ULL));
stats[1850]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545534155776ULL),((void*)545534154752ULL),((void*)545534307840ULL));
stats[1851]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545531568128ULL),((void*)545534155776ULL),((void*)545534154752ULL));
stats[1852]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001851;}
stats[1853]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001852;}
{struct Submit submit={5,6000,0,3,0,0,18446743526432313344ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001852;stats[0]++;stats[1]+=3;}
stats[1854]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531568896ULL,6144UL))return 2001853;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637952ULL),((void*)545531568896ULL),6144UL);
stats[1855]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534310912ULL),((void*)545532637952ULL),((void*)545534154752ULL),((void*)548072763392ULL));
stats[1856]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534317056ULL),((void*)545534310912ULL));
stats[1857]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545534154752ULL),((void*)545534160896ULL),((void*)545534310912ULL),((void*)545534317056ULL),((void*)545534151680ULL),((void*)545534151424ULL));
stats[1858]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534310912ULL),((void*)545534154752ULL));
stats[1859]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545992794112ULL)(((void*)545534311168ULL),value0);
stats[1860]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545534311424ULL));
stats[1861]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534138624ULL),((void*)545534154752ULL),((void*)545534310912ULL),((void*)545534121984ULL));
stats[1862]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534138624ULL),((void*)545534310912ULL));
stats[1863]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001862;}
stats[1864]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001863;}
{struct Submit submit={5,6000,0,3,0,0,18446743526432315392ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001863;stats[0]++;stats[1]+=3;}
stats[1865]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,16384UL))return 2001864;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),16384UL);
stats[1866]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547578646528ULL)(((void*)545534160896ULL),((void*)545532638976ULL),((void*)545534310912ULL),((void*)548072722432ULL));
stats[1867]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547578642432ULL)(((void*)545534310912ULL),((void*)545534160896ULL));
stats[1868]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545992769536ULL)(((void*)545534177280ULL),((void*)545534160896ULL),((void*)545534310912ULL),((void*)545534134272ULL),((void*)545546043392ULL),value0);
stats[1869]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547788783616ULL)(((void*)545534160896ULL),((void*)545534177280ULL),((void*)545962360832ULL),((void*)545534311168ULL));
stats[1870]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545534177280ULL),((void*)545534160896ULL));
stats[1871]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545534177280ULL),((void*)545534310912ULL));
stats[1872]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001871;}
stats[1873]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001872;}
{struct Submit submit={5,6000,0,3,0,0,18446743526432317440ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001872;stats[0]++;stats[1]+=3;}
stats[1874]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531572480ULL,6144UL))return 2001873;
stats[1875]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534138624ULL),((void*)545531572480ULL),((void*)545534310912ULL),((void*)548072714240ULL));
stats[1876]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534310912ULL),((void*)545534138624ULL));
stats[1877]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545534144768ULL),((void*)545534154752ULL),((void*)545534138624ULL),((void*)545534310912ULL),((void*)545534128128ULL));
stats[1878]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534310912ULL),((void*)545534144768ULL));
stats[1879]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534138624ULL),((void*)545534144768ULL),((void*)545534310912ULL),((void*)545534125056ULL));
stats[1880]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534138624ULL),((void*)545534310912ULL));
stats[1881]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001880;}
stats[1882]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001881;}
{struct Submit submit={5,6000,0,3,0,0,18446743526432319488ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001881;stats[0]++;stats[1]+=3;}
stats[1883]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,98304UL))return 2001882;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),98304UL);
stats[1884]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545534150912ULL),((void*)545532638976ULL),((void*)545534310912ULL),((void*)548110958592ULL));
stats[1885]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545534249216ULL),((void*)545534150912ULL));
stats[1886]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545533706240ULL),((void*)545534150912ULL));
stats[1887]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545534150912ULL),((void*)545534249216ULL),((void*)545533706240ULL),((void*)545534311424ULL));
stats[1888]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545534200064ULL),((void*)545534150912ULL));
stats[1889]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545534216448ULL),((void*)545534150912ULL));
stats[1890]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545534232832ULL),((void*)545534150912ULL));
stats[1891]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545534150912ULL),((void*)545534200064ULL));
stats[1892]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545534167296ULL),((void*)545534216448ULL));
stats[1893]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545534183680ULL),((void*)545534232832ULL));
stats[1894]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545534150912ULL),((void*)545534134272ULL));
stats[1895]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531572480ULL),((void*)545534167296ULL),((void*)545534134528ULL));
stats[1896]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531576832ULL),((void*)545534183680ULL),((void*)545534134784ULL));
stats[1897]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001896;}
stats[1898]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001897;}
stats[1899]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001898;}
stats[1900]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001899;}
{struct Submit submit={5,6000,0,3,0,0,18446743526432321536ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001899;stats[0]++;stats[1]+=3;}
stats[1901]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531572480ULL)[r];unsigned b=((const unsigned*)545531572480ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001900;}
{struct Submit submit={5,6000,0,3,0,0,18446743526432323584ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001900;stats[0]++;stats[1]+=3;}
stats[1902]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531576832ULL)[r];unsigned b=((const unsigned*)545531576832ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001901;}
{struct Submit submit={5,6000,0,3,0,0,18446743526432325632ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001901;stats[0]++;stats[1]+=3;}
stats[1903]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531581184ULL,6144UL))return 2001902;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637184ULL),((void*)545531581184ULL),6144UL);
stats[1904]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531587328ULL,6144UL))return 2001903;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532643328ULL),((void*)545531587328ULL),6144UL);
stats[1905]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531593472ULL,6144UL))return 2001904;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532649472ULL),((void*)545531593472ULL),6144UL);
stats[1906]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534138624ULL),((void*)545532637184ULL),((void*)545534134272ULL),((void*)548072755200ULL));
stats[1907]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534310912ULL),((void*)545532643328ULL),((void*)545534134528ULL),((void*)548072747008ULL));
stats[1908]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534121984ULL),((void*)545532649472ULL),((void*)545534134784ULL),((void*)548072738816ULL));
stats[1909]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545534317056ULL),((void*)545534138624ULL),((void*)545534310912ULL),((void*)545534121984ULL));
stats[1910]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545534150912ULL),((void*)545534144768ULL),((void*)545534138624ULL),((void*)545534310912ULL),((void*)545534121984ULL),((void*)545534317056ULL),((void*)545534131200ULL));
stats[1911]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545534310912ULL),((void*)545534150912ULL));
stats[1912]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534310912ULL),((void*)545534317056ULL));
stats[1913]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001912;}
stats[1914]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001913;}
{struct Submit submit={5,6000,0,3,0,0,18446743526432327680ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001913;stats[0]++;stats[1]+=3;}
stats[1915]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,1024UL))return 2001914;
stats[1916]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545534310912ULL),((void*)545531569920ULL),((void*)545534317056ULL),((void*)548072710144ULL));
stats[1917]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545534311936ULL),((void*)545534310912ULL),((void*)545534308864ULL));
stats[1918]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545531568128ULL),((void*)545534311936ULL),((void*)545534310912ULL));
stats[1919]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001918;}
stats[1920]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001919;}
{struct Submit submit={5,6000,0,3,0,0,18446743526432329728ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001919;stats[0]++;stats[1]+=3;}
stats[1921]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531568896ULL,6144UL))return 2001920;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637952ULL),((void*)545531568896ULL),6144UL);
stats[1922]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534311168ULL),((void*)545532637952ULL),((void*)545534310912ULL),((void*)548072701952ULL));
stats[1923]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534317312ULL),((void*)545534311168ULL));
stats[1924]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545534138624ULL),((void*)545534150912ULL),((void*)545534311168ULL),((void*)545534317312ULL),((void*)545534135552ULL),((void*)545534135296ULL));
stats[1925]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534310912ULL),((void*)545534138624ULL));
stats[1926]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545992794112ULL)(((void*)545534311168ULL),value0);
stats[1927]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545534311424ULL));
stats[1928]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534121984ULL),((void*)545534138624ULL),((void*)545534310912ULL),((void*)545534105856ULL));
stats[1929]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534121984ULL),((void*)545534310912ULL));
stats[1930]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001929;}
stats[1931]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001930;}
{struct Submit submit={5,6000,0,3,0,0,18446743526432331776ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001930;stats[0]++;stats[1]+=3;}
stats[1932]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,8192UL))return 2001931;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),8192UL);
stats[1933]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545534121984ULL),((void*)545532638976ULL),((void*)545534310912ULL),((void*)548072669184ULL));
stats[1934]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545534310912ULL),((void*)545534121984ULL));
stats[1935]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545992773632ULL)(((void*)545534130176ULL),((void*)545534121984ULL),((void*)545534310912ULL),((void*)545534118144ULL),((void*)545930379264ULL),value0);
stats[1936]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545534121984ULL),((void*)545534130176ULL),((void*)545963409408ULL),((void*)545534311168ULL));
stats[1937]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545534130176ULL),((void*)545534121984ULL));
stats[1938]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531568128ULL),((void*)545534130176ULL),((void*)545534138368ULL));
stats[1939]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001938;}
stats[1940]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001939;}
{struct Submit submit={5,6000,0,3,0,0,18446743526432333824ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001939;stats[0]++;stats[1]+=3;}
stats[1941]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531570432ULL,6144UL))return 2001940;
stats[1942]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534121984ULL),((void*)545531570432ULL),((void*)545534138368ULL),((void*)548072660992ULL));
stats[1943]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534118144ULL),((void*)545534121984ULL));
stats[1944]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545534128128ULL),((void*)545534138624ULL),((void*)545534121984ULL),((void*)545534118144ULL),((void*)545534112000ULL));
stats[1945]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534310912ULL),((void*)545534128128ULL));
stats[1946]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534121984ULL),((void*)545534128128ULL),((void*)545534310912ULL),((void*)545534108928ULL));
stats[1947]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534121984ULL),((void*)545534118144ULL));
stats[1948]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001947;}
stats[1949]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001948;}
{struct Submit submit={5,6000,0,3,0,0,18446743526432335872ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001948;stats[0]++;stats[1]+=3;}
stats[1950]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,98304UL))return 2001949;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),98304UL);
stats[1951]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545534134272ULL),((void*)545532638976ULL),((void*)545534118144ULL),((void*)548110860288ULL));
stats[1952]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545534232576ULL),((void*)545534134272ULL));
stats[1953]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545533706240ULL),((void*)545534134272ULL));
stats[1954]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545534134272ULL),((void*)545534232576ULL),((void*)545533706240ULL),((void*)545534311424ULL));
stats[1955]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545534183424ULL),((void*)545534134272ULL));
stats[1956]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545534199808ULL),((void*)545534134272ULL));
stats[1957]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545534216192ULL),((void*)545534134272ULL));
stats[1958]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545534134272ULL),((void*)545534183424ULL));
stats[1959]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545534150656ULL),((void*)545534199808ULL));
stats[1960]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545534167040ULL),((void*)545534216192ULL));
stats[1961]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545534134272ULL),((void*)545534118144ULL));
stats[1962]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531572480ULL),((void*)545534150656ULL),((void*)545534118400ULL));
stats[1963]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531576832ULL),((void*)545534167040ULL),((void*)545534121984ULL));
stats[1964]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001963;}
stats[1965]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001964;}
stats[1966]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001965;}
stats[1967]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001966;}
{struct Submit submit={5,6000,0,3,0,0,18446743526432337920ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001966;stats[0]++;stats[1]+=3;}
stats[1968]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531572480ULL)[r];unsigned b=((const unsigned*)545531572480ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001967;}
{struct Submit submit={5,6000,0,3,0,0,18446743526432339968ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001967;stats[0]++;stats[1]+=3;}
stats[1969]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531576832ULL)[r];unsigned b=((const unsigned*)545531576832ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001968;}
{struct Submit submit={5,6000,0,3,0,0,18446743524724080640ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001968;stats[0]++;stats[1]+=3;}
stats[1970]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531581184ULL,6144UL))return 2001969;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637184ULL),((void*)545531581184ULL),6144UL);
stats[1971]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531587328ULL,6144UL))return 2001970;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532643328ULL),((void*)545531587328ULL),6144UL);
stats[1972]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531593472ULL,6144UL))return 2001971;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532649472ULL),((void*)545531593472ULL),6144UL);
stats[1973]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534310912ULL),((void*)545532637184ULL),((void*)545534118144ULL),((void*)548072693760ULL));
stats[1974]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534105856ULL),((void*)545532643328ULL),((void*)545534118400ULL),((void*)548072685568ULL));
stats[1975]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534134272ULL),((void*)545532649472ULL),((void*)545534121984ULL),((void*)548072677376ULL));
stats[1976]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545534317056ULL),((void*)545534310912ULL),((void*)545534105856ULL),((void*)545534134272ULL));
stats[1977]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545534121984ULL),((void*)545534128128ULL),((void*)545534310912ULL),((void*)545534105856ULL),((void*)545534134272ULL),((void*)545534317056ULL),((void*)545534115072ULL));
stats[1978]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545534310912ULL),((void*)545534121984ULL));
stats[1979]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534310912ULL),((void*)545534317056ULL));
stats[1980]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001979;}
stats[1981]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001980;}
{struct Submit submit={5,6000,0,3,0,0,18446743524724082688ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001980;stats[0]++;stats[1]+=3;}
stats[1982]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,1024UL))return 2001981;
stats[1983]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545534310912ULL),((void*)545531569920ULL),((void*)545534317056ULL),((void*)548072656896ULL));
stats[1984]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545534311936ULL),((void*)545534310912ULL),((void*)545534309888ULL));
stats[1985]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545531568128ULL),((void*)545534311936ULL),((void*)545534312960ULL));
stats[1986]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001985;}
stats[1987]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001986;}
{struct Submit submit={5,6000,0,3,0,0,18446743524724084736ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001986;stats[0]++;stats[1]+=3;}
stats[1988]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531568896ULL,6144UL))return 2001987;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637952ULL),((void*)545531568896ULL),6144UL);
stats[1989]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534105856ULL),((void*)545532637952ULL),((void*)545534312960ULL),((void*)548072648704ULL));
stats[1990]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534112000ULL),((void*)545534105856ULL));
stats[1991]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545534112256ULL),((void*)545534121984ULL),((void*)545534105856ULL),((void*)545534112000ULL),((void*)545534118912ULL),((void*)545534118656ULL));
stats[1992]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534105856ULL),((void*)545534112256ULL));
stats[1993]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545992794112ULL)(((void*)545534106112ULL),value0);
stats[1994]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545534106368ULL));
stats[1995]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534118400ULL),((void*)545534112256ULL),((void*)545534105856ULL),((void*)545534089728ULL));
stats[1996]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534118400ULL),((void*)545534105856ULL));
stats[1997]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001996;}
stats[1998]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001997;}
{struct Submit submit={5,6000,0,3,0,0,18446743524724086784ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001997;stats[0]++;stats[1]+=3;}
stats[1999]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,8192UL))return 2001998;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),8192UL);
stats[2000]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545534118400ULL),((void*)545532638976ULL),((void*)545534105856ULL),((void*)548072615936ULL));
stats[2001]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545534105856ULL),((void*)545534118400ULL));
stats[2002]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545992773632ULL)(((void*)545534126592ULL),((void*)545534118400ULL),((void*)545534105856ULL),((void*)545534102016ULL),((void*)545930379264ULL),value0);
stats[2003]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545534118400ULL),((void*)545534126592ULL),((void*)545963409408ULL),((void*)545534106112ULL));
stats[2004]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545534126592ULL),((void*)545534118400ULL));
stats[2005]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531568128ULL),((void*)545534126592ULL),((void*)545534102016ULL));
stats[2006]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002005;}
stats[2007]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002006;}
{struct Submit submit={5,6000,0,3,0,0,18446743524724088832ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002006;stats[0]++;stats[1]+=3;}
stats[2008]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531570432ULL,6144UL))return 2002007;
stats[2009]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534118400ULL),((void*)545531570432ULL),((void*)545534102016ULL),((void*)548072607744ULL));
stats[2010]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534105856ULL),((void*)545534118400ULL));
stats[2011]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545534124544ULL),((void*)545534112256ULL),((void*)545534118400ULL),((void*)545534105856ULL),((void*)545534095872ULL));
stats[2012]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534102016ULL),((void*)545534124544ULL));
stats[2013]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534106624ULL),((void*)545534124544ULL),((void*)545534102016ULL),((void*)545534092800ULL));
stats[2014]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534106624ULL),((void*)545534105856ULL));
stats[2015]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002014;}
stats[2016]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002015;}
{struct Submit submit={5,6000,0,3,0,0,18446743524724090880ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002015;stats[0]++;stats[1]+=3;}
stats[2017]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,98304UL))return 2002016;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),98304UL);
stats[2018]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545534130688ULL),((void*)545532638976ULL),((void*)545534105856ULL),((void*)548110761984ULL));
stats[2019]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545534228992ULL),((void*)545534130688ULL));
stats[2020]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545533706240ULL),((void*)545534130688ULL));
stats[2021]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545534130688ULL),((void*)545534228992ULL),((void*)545533706240ULL),((void*)545534106368ULL));
stats[2022]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545534105856ULL),((void*)545534130688ULL));
stats[2023]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545534179840ULL),((void*)545534130688ULL));
stats[2024]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545534196224ULL),((void*)545534130688ULL));
stats[2025]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545534130688ULL),((void*)545534105856ULL));
stats[2026]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545534105856ULL),((void*)545534179840ULL));
stats[2027]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545534147072ULL),((void*)545534196224ULL));
stats[2028]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545534130688ULL),((void*)545534102016ULL));
stats[2029]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531572480ULL),((void*)545534105856ULL),((void*)545534102272ULL));
stats[2030]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531576832ULL),((void*)545534147072ULL),((void*)545534089728ULL));
stats[2031]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002030;}
stats[2032]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002031;}
stats[2033]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002032;}
stats[2034]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002033;}
{struct Submit submit={5,6000,0,3,0,0,18446743524724092928ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002033;stats[0]++;stats[1]+=3;}
stats[2035]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531572480ULL)[r];unsigned b=((const unsigned*)545531572480ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002034;}
{struct Submit submit={5,6000,0,3,0,0,18446743524724094976ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002034;stats[0]++;stats[1]+=3;}
stats[2036]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531576832ULL)[r];unsigned b=((const unsigned*)545531576832ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002035;}
{struct Submit submit={5,6000,0,3,0,0,18446743524724097024ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002035;stats[0]++;stats[1]+=3;}
stats[2037]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531581184ULL,6144UL))return 2002036;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637184ULL),((void*)545531581184ULL),6144UL);
stats[2038]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531587328ULL,6144UL))return 2002037;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532643328ULL),((void*)545531587328ULL),6144UL);
stats[2039]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531593472ULL,6144UL))return 2002038;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532649472ULL),((void*)545531593472ULL),6144UL);
stats[2040]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534089984ULL),((void*)545532637184ULL),((void*)545534102016ULL),((void*)548072640512ULL));
stats[2041]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534105856ULL),((void*)545532643328ULL),((void*)545534102272ULL),((void*)548072632320ULL));
stats[2042]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534112000ULL),((void*)545532649472ULL),((void*)545534089728ULL),((void*)548072624128ULL));
stats[2043]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545534089728ULL),((void*)545534089984ULL),((void*)545534105856ULL),((void*)545534112000ULL));
stats[2044]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545534118144ULL),((void*)545534124544ULL),((void*)545534089984ULL),((void*)545534105856ULL),((void*)545534112000ULL),((void*)545534089728ULL),((void*)545534098944ULL));
stats[2045]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545534105856ULL),((void*)545534118144ULL));
stats[2046]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534105856ULL),((void*)545534112000ULL));
stats[2047]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002046;}
stats[2048]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002047;}
{struct Submit submit={5,6000,0,3,0,0,18446743524724099072ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002047;stats[0]++;stats[1]+=3;}
stats[2049]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,1024UL))return 2002048;
stats[2050]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545534112256ULL),((void*)545531569920ULL),((void*)545534112000ULL),((void*)548072603648ULL));
stats[2051]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545534113280ULL),((void*)545534112256ULL),((void*)545534317568ULL));
stats[2052]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545531568128ULL),((void*)545534113280ULL),((void*)545534114304ULL));
stats[2053]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002052;}
stats[2054]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002053;}
{struct Submit submit={5,6000,0,3,0,0,18446743524724101120ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002053;stats[0]++;stats[1]+=3;}
stats[2055]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531568896ULL,6144UL))return 2002054;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637952ULL),((void*)545531568896ULL),6144UL);
stats[2056]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534105856ULL),((void*)545532637952ULL),((void*)545534114304ULL),((void*)548072595456ULL));
stats[2057]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534112000ULL),((void*)545534105856ULL));
stats[2058]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545534089728ULL),((void*)545534118144ULL),((void*)545534105856ULL),((void*)545534112000ULL),((void*)545534102784ULL),((void*)545534102528ULL));
stats[2059]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534095872ULL),((void*)545534089728ULL));
stats[2060]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545992794112ULL)(((void*)545534096128ULL),value0);
stats[2061]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545534096384ULL));
stats[2062]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534096640ULL),((void*)545534089728ULL),((void*)545534095872ULL),((void*)545534073600ULL));
stats[2063]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534096640ULL),((void*)545534095872ULL));
stats[2064]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002063;}
stats[2065]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002064;}
{struct Submit submit={5,6000,0,3,0,0,18446743524724103168ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002064;stats[0]++;stats[1]+=3;}
stats[2066]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,8192UL))return 2002065;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),8192UL);
stats[2067]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545534096640ULL),((void*)545532638976ULL),((void*)545534095872ULL),((void*)548072562688ULL));
stats[2068]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545534095872ULL),((void*)545534096640ULL));
stats[2069]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545992773632ULL)(((void*)545534104832ULL),((void*)545534096640ULL),((void*)545534095872ULL),((void*)545534085888ULL),((void*)545930379264ULL),value0);
stats[2070]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545534096640ULL),((void*)545534104832ULL),((void*)545963409408ULL),((void*)545534096128ULL));
stats[2071]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545534104832ULL),((void*)545534096640ULL));
stats[2072]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531568128ULL),((void*)545534104832ULL),((void*)545534085888ULL));
stats[2073]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002072;}
stats[2074]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002073;}
{struct Submit submit={5,6000,0,3,0,0,18446743524724105216ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002073;stats[0]++;stats[1]+=3;}
stats[2075]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531570432ULL,6144UL))return 2002074;
stats[2076]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534096640ULL),((void*)545531570432ULL),((void*)545534085888ULL),((void*)548072554496ULL));
stats[2077]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534095872ULL),((void*)545534096640ULL));
stats[2078]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545534102784ULL),((void*)545534089728ULL),((void*)545534096640ULL),((void*)545534095872ULL),((void*)545534079744ULL));
stats[2079]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534085888ULL),((void*)545534102784ULL));
stats[2080]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534096640ULL),((void*)545534102784ULL),((void*)545534085888ULL),((void*)545534076672ULL));
stats[2081]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534096640ULL),((void*)545534085888ULL));
stats[2082]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002081;}
stats[2083]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002082;}
{struct Submit submit={5,6000,0,3,0,0,18446743524724107264ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002082;stats[0]++;stats[1]+=3;}
stats[2084]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,98304UL))return 2002083;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),98304UL);
stats[2085]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545534108928ULL),((void*)545532638976ULL),((void*)545534085888ULL),((void*)548074745856ULL));
stats[2086]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545534207232ULL),((void*)545534108928ULL));
stats[2087]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545534256384ULL),((void*)545534108928ULL));
stats[2088]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545534108928ULL),((void*)545534207232ULL),((void*)545534256384ULL),((void*)545534096384ULL));
stats[2089]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545534158080ULL),((void*)545534108928ULL));
stats[2090]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545534174464ULL),((void*)545534108928ULL));
stats[2091]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545534190848ULL),((void*)545534108928ULL));
stats[2092]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545534108928ULL),((void*)545534158080ULL));
stats[2093]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545534125312ULL),((void*)545534174464ULL));
stats[2094]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545534141696ULL),((void*)545534190848ULL));
stats[2095]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545534108928ULL),((void*)545534085888ULL));
stats[2096]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531572480ULL),((void*)545534125312ULL),((void*)545534086144ULL));
stats[2097]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531576832ULL),((void*)545534141696ULL),((void*)545534073600ULL));
stats[2098]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002097;}
stats[2099]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002098;}
stats[2100]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002099;}
stats[2101]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002100;}
{struct Submit submit={5,6000,0,3,0,0,18446743524724109312ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002100;stats[0]++;stats[1]+=3;}
stats[2102]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531572480ULL)[r];unsigned b=((const unsigned*)545531572480ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002101;}
{struct Submit submit={5,6000,0,3,0,0,18446743524724111360ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002101;stats[0]++;stats[1]+=3;}
stats[2103]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531576832ULL)[r];unsigned b=((const unsigned*)545531576832ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002102;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431686656ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002102;stats[0]++;stats[1]+=3;}
stats[2104]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531581184ULL,6144UL))return 2002103;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637184ULL),((void*)545531581184ULL),6144UL);
stats[2105]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531587328ULL,6144UL))return 2002104;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532643328ULL),((void*)545531587328ULL),6144UL);
stats[2106]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531593472ULL,6144UL))return 2002105;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532649472ULL),((void*)545531593472ULL),6144UL);
stats[2107]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534073856ULL),((void*)545532637184ULL),((void*)545534085888ULL),((void*)548072587264ULL));
stats[2108]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534089728ULL),((void*)545532643328ULL),((void*)545534086144ULL),((void*)548072579072ULL));
stats[2109]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534095872ULL),((void*)545532649472ULL),((void*)545534073600ULL),((void*)548072570880ULL));
stats[2110]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545534073600ULL),((void*)545534073856ULL),((void*)545534089728ULL),((void*)545534095872ULL));
stats[2111]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545534108928ULL),((void*)545534102784ULL),((void*)545534073856ULL),((void*)545534089728ULL),((void*)545534095872ULL),((void*)545534073600ULL),((void*)545534082816ULL));
stats[2112]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545534073600ULL),((void*)545534108928ULL));
stats[2113]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534073600ULL),((void*)545534079744ULL));
stats[2114]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002113;}
stats[2115]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002114;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431688704ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002114;stats[0]++;stats[1]+=3;}
stats[2116]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,1024UL))return 2002115;
stats[2117]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545534073600ULL),((void*)545531569920ULL),((void*)545534079744ULL),((void*)548072550400ULL));
stats[2118]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545534074624ULL),((void*)545534073600ULL),((void*)545534318592ULL));
stats[2119]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545531568128ULL),((void*)545534074624ULL),((void*)545534073600ULL));
stats[2120]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002119;}
stats[2121]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002120;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431690752ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002120;stats[0]++;stats[1]+=3;}
stats[2122]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531568896ULL,6144UL))return 2002121;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637952ULL),((void*)545531568896ULL),6144UL);
stats[2123]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534073856ULL),((void*)545532637952ULL),((void*)545534073600ULL),((void*)548072542208ULL));
stats[2124]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534073600ULL),((void*)545534073856ULL));
stats[2125]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545534080000ULL),((void*)545534108928ULL),((void*)545534073856ULL),((void*)545534073600ULL),((void*)545534086656ULL),((void*)545534086400ULL));
stats[2126]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534073600ULL),((void*)545534080000ULL));
stats[2127]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545992794112ULL)(((void*)545534073856ULL),value0);
stats[2128]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545534074112ULL));
stats[2129]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534086144ULL),((void*)545534080000ULL),((void*)545534073600ULL),((void*)545534057472ULL));
stats[2130]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534086144ULL),((void*)545534073600ULL));
stats[2131]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002130;}
stats[2132]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002131;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431692800ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002131;stats[0]++;stats[1]+=3;}
stats[2133]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,8192UL))return 2002132;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),8192UL);
stats[2134]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545534086144ULL),((void*)545532638976ULL),((void*)545534073600ULL),((void*)548072509440ULL));
stats[2135]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545534073600ULL),((void*)545534086144ULL));
stats[2136]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545992773632ULL)(((void*)545534094336ULL),((void*)545534086144ULL),((void*)545534073600ULL),((void*)545534069760ULL),((void*)545930379264ULL),value0);
stats[2137]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545534086144ULL),((void*)545534094336ULL),((void*)545963409408ULL),((void*)545534073856ULL));
stats[2138]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545534094336ULL),((void*)545534086144ULL));
stats[2139]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531568128ULL),((void*)545534094336ULL),((void*)545534069760ULL));
stats[2140]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002139;}
stats[2141]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002140;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431694848ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002140;stats[0]++;stats[1]+=3;}
stats[2142]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531570432ULL,6144UL))return 2002141;
stats[2143]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534086144ULL),((void*)545531570432ULL),((void*)545534069760ULL),((void*)548072501248ULL));
stats[2144]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534073600ULL),((void*)545534086144ULL));
stats[2145]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545534092288ULL),((void*)545534080000ULL),((void*)545534086144ULL),((void*)545534073600ULL),((void*)545534063616ULL));
stats[2146]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534069760ULL),((void*)545534092288ULL));
stats[2147]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545534074368ULL),((void*)545534092288ULL),((void*)545534069760ULL),((void*)545534060544ULL));
stats[2148]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534074368ULL),((void*)545534073600ULL));
stats[2149]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002148;}
stats[2150]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002149;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431696896ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002149;stats[0]++;stats[1]+=3;}
stats[2151]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,98304UL))return 2002150;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),98304UL);
stats[2152]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545534098432ULL),((void*)545532638976ULL),((void*)545534073600ULL),((void*)548074647552ULL));
stats[2153]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545534196736ULL),((void*)545534098432ULL));
stats[2154]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545534245888ULL),((void*)545534098432ULL));
stats[2155]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545534098432ULL),((void*)545534196736ULL),((void*)545534245888ULL),((void*)545534074112ULL));
stats[2156]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545534073600ULL),((void*)545534098432ULL));
stats[2157]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545534147584ULL),((void*)545534098432ULL));
stats[2158]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545534163968ULL),((void*)545534098432ULL));
stats[2159]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545534098432ULL),((void*)545534073600ULL));
stats[2160]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545534073600ULL),((void*)545534147584ULL));
stats[2161]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545534114816ULL),((void*)545534163968ULL));
stats[2162]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545534098432ULL),((void*)545534069760ULL));
stats[2163]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531572480ULL),((void*)545534073600ULL),((void*)545534070016ULL));
stats[2164]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531576832ULL),((void*)545534114816ULL),((void*)545534057472ULL));
stats[2165]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002164;}
stats[2166]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002165;}
stats[2167]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002166;}
stats[2168]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002167;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431698944ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002167;stats[0]++;stats[1]+=3;}
stats[2169]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531572480ULL)[r];unsigned b=((const unsigned*)545531572480ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002168;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431700992ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002168;stats[0]++;stats[1]+=3;}
stats[2170]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531576832ULL)[r];unsigned b=((const unsigned*)545531576832ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002169;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431703040ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002169;stats[0]++;stats[1]+=3;}
stats[2171]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531581184ULL,6144UL))return 2002170;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637184ULL),((void*)545531581184ULL),6144UL);
stats[2172]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531587328ULL,6144UL))return 2002171;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532643328ULL),((void*)545531587328ULL),6144UL);
stats[2173]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531593472ULL,6144UL))return 2002172;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532649472ULL),((void*)545531593472ULL),6144UL);
stats[2174]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534057728ULL),((void*)545532637184ULL),((void*)545534069760ULL),((void*)548072534016ULL));
stats[2175]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534073600ULL),((void*)545532643328ULL),((void*)545534070016ULL),((void*)548072525824ULL));
stats[2176]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534079744ULL),((void*)545532649472ULL),((void*)545534057472ULL),((void*)548072517632ULL));
stats[2177]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545534057472ULL),((void*)545534057728ULL),((void*)545534073600ULL),((void*)545534079744ULL));
stats[2178]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545534085888ULL),((void*)545534092288ULL),((void*)545534057728ULL),((void*)545534073600ULL),((void*)545534079744ULL),((void*)545534057472ULL),((void*)545534066688ULL));
stats[2179]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545534073600ULL),((void*)545534085888ULL));
stats[2180]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534073600ULL),((void*)545534079744ULL));
stats[2181]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002180;}
stats[2182]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002181;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431705088ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002181;stats[0]++;stats[1]+=3;}
stats[2183]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,1024UL))return 2002182;
stats[2184]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545534080000ULL),((void*)545531569920ULL),((void*)545534079744ULL),((void*)548072497152ULL));
stats[2185]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545534081024ULL),((void*)545534080000ULL),((void*)545534319616ULL));
stats[2186]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545531568128ULL),((void*)545534081024ULL),((void*)545534082048ULL));
stats[2187]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002186;}
stats[2188]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002187;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431707136ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002187;stats[0]++;stats[1]+=3;}
stats[2189]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531568896ULL,6144UL))return 2002188;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637952ULL),((void*)545531568896ULL),6144UL);
stats[2190]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534073600ULL),((void*)545532637952ULL),((void*)545534082048ULL),((void*)548072488960ULL));
stats[2191]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534079744ULL),((void*)545534073600ULL));
stats[2192]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545534057472ULL),((void*)545534085888ULL),((void*)545534073600ULL),((void*)545534079744ULL),((void*)545534070528ULL),((void*)545534070272ULL));
stats[2193]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533706240ULL),((void*)545534057472ULL));
stats[2194]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545992794112ULL)(((void*)545533706496ULL),value0);
stats[2195]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545533706752ULL));
stats[2196]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545533707008ULL),((void*)545534057472ULL),((void*)545533706240ULL),((void*)545534040832ULL));
stats[2197]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545533707008ULL),((void*)545533706240ULL));
stats[2198]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002197;}
stats[2199]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002198;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431709184ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002198;stats[0]++;stats[1]+=3;}
stats[2200]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,16384UL))return 2002199;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),16384UL);
stats[2201]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547578646528ULL)(((void*)545533707008ULL),((void*)545532638976ULL),((void*)545533706240ULL),((void*)548072435712ULL));
stats[2202]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547578642432ULL)(((void*)545533706240ULL),((void*)545533707008ULL));
stats[2203]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545992769536ULL)(((void*)545533723392ULL),((void*)545533707008ULL),((void*)545533706240ULL),((void*)545534053120ULL),((void*)545546043392ULL),value0);
stats[2204]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547788783616ULL)(((void*)545533707008ULL),((void*)545533723392ULL),((void*)545962360832ULL),((void*)545533706496ULL));
stats[2205]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533723392ULL),((void*)545533707008ULL));
stats[2206]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545533723392ULL),((void*)545533706240ULL));
stats[2207]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002206;}
stats[2208]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002207;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431711232ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002207;stats[0]++;stats[1]+=3;}
stats[2209]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531572480ULL,6144UL))return 2002208;
stats[2210]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533707008ULL),((void*)545531572480ULL),((void*)545533706240ULL),((void*)548072427520ULL));
stats[2211]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533706240ULL),((void*)545533707008ULL));
stats[2212]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545533713152ULL),((void*)545534057472ULL),((void*)545533707008ULL),((void*)545533706240ULL),((void*)545534046976ULL));
stats[2213]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533706240ULL),((void*)545533713152ULL));
stats[2214]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545533707008ULL),((void*)545533713152ULL),((void*)545533706240ULL),((void*)545534043904ULL));
stats[2215]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545533707008ULL),((void*)545533706240ULL));
stats[2216]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002215;}
stats[2217]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002216;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431713280ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002216;stats[0]++;stats[1]+=3;}
stats[2218]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,98304UL))return 2002217;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),98304UL);
stats[2219]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545533719296ULL),((void*)545532638976ULL),((void*)545533706240ULL),((void*)548074549248ULL));
stats[2220]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545533817600ULL),((void*)545533719296ULL));
stats[2221]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545533866752ULL),((void*)545533719296ULL));
stats[2222]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545533719296ULL),((void*)545533817600ULL),((void*)545533866752ULL),((void*)545533706752ULL));
stats[2223]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545533768448ULL),((void*)545533719296ULL));
stats[2224]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545533784832ULL),((void*)545533719296ULL));
stats[2225]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545533801216ULL),((void*)545533719296ULL));
stats[2226]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533719296ULL),((void*)545533768448ULL));
stats[2227]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533735680ULL),((void*)545533784832ULL));
stats[2228]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533752064ULL),((void*)545533801216ULL));
stats[2229]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545533719296ULL),((void*)545534053120ULL));
stats[2230]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531572480ULL),((void*)545533735680ULL),((void*)545534053376ULL));
stats[2231]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531576832ULL),((void*)545533752064ULL),((void*)545534053632ULL));
stats[2232]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002231;}
stats[2233]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002232;}
stats[2234]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002233;}
stats[2235]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002234;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431715328ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002234;stats[0]++;stats[1]+=3;}
stats[2236]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531572480ULL)[r];unsigned b=((const unsigned*)545531572480ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002235;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431717376ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002235;stats[0]++;stats[1]+=3;}
stats[2237]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531576832ULL)[r];unsigned b=((const unsigned*)545531576832ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002236;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100126208ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002236;stats[0]++;stats[1]+=3;}
stats[2238]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531581184ULL,6144UL))return 2002237;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637184ULL),((void*)545531581184ULL),6144UL);
stats[2239]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531587328ULL,6144UL))return 2002238;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532643328ULL),((void*)545531587328ULL),6144UL);
stats[2240]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531593472ULL,6144UL))return 2002239;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532649472ULL),((void*)545531593472ULL),6144UL);
stats[2241]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533706240ULL),((void*)545532637184ULL),((void*)545534053120ULL),((void*)548072480768ULL));
stats[2242]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534040832ULL),((void*)545532643328ULL),((void*)545534053376ULL),((void*)548072472576ULL));
stats[2243]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533719296ULL),((void*)545532649472ULL),((void*)545534053632ULL),((void*)548072452096ULL));
stats[2244]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545533712384ULL),((void*)545533706240ULL),((void*)545534040832ULL),((void*)545533719296ULL));
stats[2245]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545533725440ULL),((void*)545533713152ULL),((void*)545533706240ULL),((void*)545534040832ULL),((void*)545533719296ULL),((void*)545533712384ULL),((void*)545534050048ULL));
stats[2246]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545534040832ULL),((void*)545533725440ULL));
stats[2247]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534040832ULL),((void*)545534046976ULL));
stats[2248]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002247;}
stats[2249]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002248;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100128256ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002248;stats[0]++;stats[1]+=3;}
stats[2250]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,1024UL))return 2002249;
stats[2251]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545534040832ULL),((void*)545531569920ULL),((void*)545534046976ULL),((void*)548072468480ULL));
stats[2252]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545534041856ULL),((void*)545534040832ULL),((void*)545534320640ULL));
stats[2253]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545531568128ULL),((void*)545534041856ULL),((void*)545534040832ULL));
stats[2254]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002253;}
stats[2255]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002254;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100130304ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002254;stats[0]++;stats[1]+=3;}
stats[2256]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531568896ULL,6144UL))return 2002255;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637952ULL),((void*)545531568896ULL),6144UL);
stats[2257]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534041088ULL),((void*)545532637952ULL),((void*)545534040832ULL),((void*)548072419328ULL));
stats[2258]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534040832ULL),((void*)545534041088ULL));
stats[2259]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545534047232ULL),((void*)545533725440ULL),((void*)545534041088ULL),((void*)545534040832ULL),((void*)545534054400ULL),((void*)545534054144ULL));
stats[2260]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534040832ULL),((void*)545534047232ULL));
stats[2261]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545992794112ULL)(((void*)545534041088ULL),value0);
stats[2262]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545534041344ULL));
stats[2263]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545533706240ULL),((void*)545534047232ULL),((void*)545534040832ULL),((void*)545534024704ULL));
stats[2264]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545533706240ULL),((void*)545534040832ULL));
stats[2265]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002264;}
stats[2266]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002265;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100132352ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002265;stats[0]++;stats[1]+=3;}
stats[2267]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,8192UL))return 2002266;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),8192UL);
stats[2268]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545533706240ULL),((void*)545532638976ULL),((void*)545534040832ULL),((void*)548072386560ULL));
stats[2269]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545534040832ULL),((void*)545533706240ULL));
stats[2270]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545992773632ULL)(((void*)545533714432ULL),((void*)545533706240ULL),((void*)545534040832ULL),((void*)545534036992ULL),((void*)545930379264ULL),value0);
stats[2271]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545533706240ULL),((void*)545533714432ULL),((void*)545963409408ULL),((void*)545534041088ULL));
stats[2272]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545533714432ULL),((void*)545533706240ULL));
stats[2273]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531568128ULL),((void*)545533714432ULL),((void*)545534036992ULL));
stats[2274]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002273;}
stats[2275]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002274;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100134400ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002274;stats[0]++;stats[1]+=3;}
stats[2276]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531570432ULL,6144UL))return 2002275;
stats[2277]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533706240ULL),((void*)545531570432ULL),((void*)545534036992ULL),((void*)548072378368ULL));
stats[2278]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534040832ULL),((void*)545533706240ULL));
stats[2279]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545533712384ULL),((void*)545534047232ULL),((void*)545533706240ULL),((void*)545534040832ULL),((void*)545534030848ULL));
stats[2280]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534036992ULL),((void*)545533712384ULL));
stats[2281]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545533706240ULL),((void*)545533712384ULL),((void*)545534036992ULL),((void*)545534027776ULL));
stats[2282]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545533706240ULL),((void*)545534040832ULL));
stats[2283]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002282;}
stats[2284]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002283;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100136448ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002283;stats[0]++;stats[1]+=3;}
stats[2285]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,98304UL))return 2002284;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),98304UL);
stats[2286]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545533718528ULL),((void*)545532638976ULL),((void*)545534040832ULL),((void*)548074450944ULL));
stats[2287]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545533816832ULL),((void*)545533718528ULL));
stats[2288]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545533865984ULL),((void*)545533718528ULL));
stats[2289]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545533718528ULL),((void*)545533816832ULL),((void*)545533865984ULL),((void*)545534041344ULL));
stats[2290]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545533767680ULL),((void*)545533718528ULL));
stats[2291]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545533784064ULL),((void*)545533718528ULL));
stats[2292]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545533800448ULL),((void*)545533718528ULL));
stats[2293]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533718528ULL),((void*)545533767680ULL));
stats[2294]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533734912ULL),((void*)545533784064ULL));
stats[2295]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533751296ULL),((void*)545533800448ULL));
stats[2296]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545533718528ULL),((void*)545534036992ULL));
stats[2297]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531572480ULL),((void*)545533734912ULL),((void*)545534037248ULL));
stats[2298]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531576832ULL),((void*)545533751296ULL),((void*)545533706240ULL));
stats[2299]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002298;}
stats[2300]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002299;}
stats[2301]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002300;}
stats[2302]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002301;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100138496ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002301;stats[0]++;stats[1]+=3;}
stats[2303]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531572480ULL)[r];unsigned b=((const unsigned*)545531572480ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002302;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100140544ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002302;stats[0]++;stats[1]+=3;}
stats[2304]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531576832ULL)[r];unsigned b=((const unsigned*)545531576832ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002303;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100142592ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002303;stats[0]++;stats[1]+=3;}
stats[2305]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531581184ULL,6144UL))return 2002304;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637184ULL),((void*)545531581184ULL),6144UL);
stats[2306]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531587328ULL,6144UL))return 2002305;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532643328ULL),((void*)545531587328ULL),6144UL);
stats[2307]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531593472ULL,6144UL))return 2002306;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532649472ULL),((void*)545531593472ULL),6144UL);
stats[2308]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534024704ULL),((void*)545532637184ULL),((void*)545534036992ULL),((void*)548072411136ULL));
stats[2309]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533718528ULL),((void*)545532643328ULL),((void*)545534037248ULL),((void*)548072402944ULL));
stats[2310]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533724672ULL),((void*)545532649472ULL),((void*)545533706240ULL),((void*)548072394752ULL));
stats[2311]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545534036992ULL),((void*)545534024704ULL),((void*)545533718528ULL),((void*)545533724672ULL));
stats[2312]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545533706240ULL),((void*)545533712384ULL),((void*)545534024704ULL),((void*)545533718528ULL),((void*)545533724672ULL),((void*)545534036992ULL),((void*)545534033920ULL));
stats[2313]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545534024704ULL),((void*)545533706240ULL));
stats[2314]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534024704ULL),((void*)545534030848ULL));
stats[2315]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002314;}
stats[2316]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002315;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100144640ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002315;stats[0]++;stats[1]+=3;}
stats[2317]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,1024UL))return 2002316;
stats[2318]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545534024704ULL),((void*)545531569920ULL),((void*)545534030848ULL),((void*)548072374272ULL));
stats[2319]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545534025728ULL),((void*)545534024704ULL),((void*)545534321664ULL));
stats[2320]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545531568128ULL),((void*)545534025728ULL),((void*)545534024704ULL));
stats[2321]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002320;}
stats[2322]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002321;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100146688ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002321;stats[0]++;stats[1]+=3;}
stats[2323]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531568896ULL,6144UL))return 2002322;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637952ULL),((void*)545531568896ULL),6144UL);
stats[2324]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534024960ULL),((void*)545532637952ULL),((void*)545534024704ULL),((void*)548072366080ULL));
stats[2325]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534024704ULL),((void*)545534024960ULL));
stats[2326]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545534031104ULL),((void*)545533706240ULL),((void*)545534024960ULL),((void*)545534024704ULL),((void*)545534037760ULL),((void*)545534037504ULL));
stats[2327]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534024704ULL),((void*)545534031104ULL));
stats[2328]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545992794112ULL)(((void*)545534024960ULL),value0);
stats[2329]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545534025216ULL));
stats[2330]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545533706240ULL),((void*)545534031104ULL),((void*)545534024704ULL),((void*)545534008576ULL));
stats[2331]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545533706240ULL),((void*)545534024704ULL));
stats[2332]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002331;}
stats[2333]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002332;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100148736ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002332;stats[0]++;stats[1]+=3;}
stats[2334]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,8192UL))return 2002333;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),8192UL);
stats[2335]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545533706240ULL),((void*)545532638976ULL),((void*)545534024704ULL),((void*)548072333312ULL));
stats[2336]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545534024704ULL),((void*)545533706240ULL));
stats[2337]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545992773632ULL)(((void*)545533714432ULL),((void*)545533706240ULL),((void*)545534024704ULL),((void*)545534020864ULL),((void*)545930379264ULL),value0);
stats[2338]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545533706240ULL),((void*)545533714432ULL),((void*)545963409408ULL),((void*)545534024960ULL));
stats[2339]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545533714432ULL),((void*)545533706240ULL));
stats[2340]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531568128ULL),((void*)545533714432ULL),((void*)545534020864ULL));
stats[2341]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002340;}
stats[2342]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002341;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100150784ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002341;stats[0]++;stats[1]+=3;}
stats[2343]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531570432ULL,6144UL))return 2002342;
stats[2344]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533706240ULL),((void*)545531570432ULL),((void*)545534020864ULL),((void*)548072325120ULL));
stats[2345]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534024704ULL),((void*)545533706240ULL));
stats[2346]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545533712384ULL),((void*)545534031104ULL),((void*)545533706240ULL),((void*)545534024704ULL),((void*)545534014720ULL));
stats[2347]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534020864ULL),((void*)545533712384ULL));
stats[2348]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545533706240ULL),((void*)545533712384ULL),((void*)545534020864ULL),((void*)545534011648ULL));
stats[2349]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545533706240ULL),((void*)545534024704ULL));
stats[2350]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002349;}
stats[2351]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002350;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100152832ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002350;stats[0]++;stats[1]+=3;}
stats[2352]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,98304UL))return 2002351;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),98304UL);
stats[2353]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545533718528ULL),((void*)545532638976ULL),((void*)545534024704ULL),((void*)548074352640ULL));
stats[2354]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545533816832ULL),((void*)545533718528ULL));
stats[2355]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545533865984ULL),((void*)545533718528ULL));
stats[2356]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545533718528ULL),((void*)545533816832ULL),((void*)545533865984ULL),((void*)545534025216ULL));
stats[2357]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545533767680ULL),((void*)545533718528ULL));
stats[2358]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545533784064ULL),((void*)545533718528ULL));
stats[2359]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545533800448ULL),((void*)545533718528ULL));
stats[2360]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533718528ULL),((void*)545533767680ULL));
stats[2361]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533734912ULL),((void*)545533784064ULL));
stats[2362]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533751296ULL),((void*)545533800448ULL));
stats[2363]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545533718528ULL),((void*)545534020864ULL));
stats[2364]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531572480ULL),((void*)545533734912ULL),((void*)545534021120ULL));
stats[2365]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531576832ULL),((void*)545533751296ULL),((void*)545533706240ULL));
stats[2366]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002365;}
stats[2367]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002366;}
stats[2368]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002367;}
stats[2369]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002368;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100154880ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002368;stats[0]++;stats[1]+=3;}
stats[2370]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531572480ULL)[r];unsigned b=((const unsigned*)545531572480ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002369;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100156928ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002369;stats[0]++;stats[1]+=3;}
stats[2371]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531576832ULL)[r];unsigned b=((const unsigned*)545531576832ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002370;}
{struct Submit submit={5,6000,0,3,0,0,18446743524130521088ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002370;stats[0]++;stats[1]+=3;}
stats[2372]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531581184ULL,6144UL))return 2002371;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637184ULL),((void*)545531581184ULL),6144UL);
stats[2373]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531587328ULL,6144UL))return 2002372;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532643328ULL),((void*)545531587328ULL),6144UL);
stats[2374]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531593472ULL,6144UL))return 2002373;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532649472ULL),((void*)545531593472ULL),6144UL);
stats[2375]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534008576ULL),((void*)545532637184ULL),((void*)545534020864ULL),((void*)548072357888ULL));
stats[2376]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533718528ULL),((void*)545532643328ULL),((void*)545534021120ULL),((void*)548072349696ULL));
stats[2377]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533724672ULL),((void*)545532649472ULL),((void*)545533706240ULL),((void*)548072341504ULL));
stats[2378]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545534020864ULL),((void*)545534008576ULL),((void*)545533718528ULL),((void*)545533724672ULL));
stats[2379]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545533706240ULL),((void*)545533712384ULL),((void*)545534008576ULL),((void*)545533718528ULL),((void*)545533724672ULL),((void*)545534020864ULL),((void*)545534017792ULL));
stats[2380]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545534008576ULL),((void*)545533706240ULL));
stats[2381]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545534008576ULL),((void*)545534014720ULL));
stats[2382]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002381;}
stats[2383]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002382;}
{struct Submit submit={5,6000,0,3,0,0,18446743524130523136ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002382;stats[0]++;stats[1]+=3;}
stats[2384]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,1024UL))return 2002383;
stats[2385]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545534008576ULL),((void*)545531569920ULL),((void*)545534014720ULL),((void*)548072321024ULL));
stats[2386]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545534009600ULL),((void*)545534008576ULL),((void*)545534322688ULL));
stats[2387]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545531568128ULL),((void*)545534009600ULL),((void*)545534008576ULL));
stats[2388]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002387;}
stats[2389]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002388;}
{struct Submit submit={5,6000,0,3,0,0,18446743524130525184ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002388;stats[0]++;stats[1]+=3;}
stats[2390]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531568896ULL,6144UL))return 2002389;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637952ULL),((void*)545531568896ULL),6144UL);
stats[2391]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545534008832ULL),((void*)545532637952ULL),((void*)545534008576ULL),((void*)548072312832ULL));
stats[2392]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534008576ULL),((void*)545534008832ULL));
stats[2393]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545534014976ULL),((void*)545533706240ULL),((void*)545534008832ULL),((void*)545534008576ULL),((void*)545534021632ULL),((void*)545534021376ULL));
stats[2394]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534008576ULL),((void*)545534014976ULL));
stats[2395]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545992794112ULL)(((void*)545534008832ULL),value0);
stats[2396]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545534009088ULL));
stats[2397]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545533706240ULL),((void*)545534014976ULL),((void*)545534008576ULL),((void*)545533992448ULL));
stats[2398]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545533706240ULL),((void*)545534008576ULL));
stats[2399]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002398;}
stats[2400]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002399;}
{struct Submit submit={5,6000,0,3,0,0,18446743524130527232ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002399;stats[0]++;stats[1]+=3;}
stats[2401]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,8192UL))return 2002400;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),8192UL);
stats[2402]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545533706240ULL),((void*)545532638976ULL),((void*)545534008576ULL),((void*)548072280064ULL));
stats[2403]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545534008576ULL),((void*)545533706240ULL));
stats[2404]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545992773632ULL)(((void*)545533714432ULL),((void*)545533706240ULL),((void*)545534008576ULL),((void*)545534004736ULL),((void*)545930379264ULL),value0);
stats[2405]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545533706240ULL),((void*)545533714432ULL),((void*)545963409408ULL),((void*)545534008832ULL));
stats[2406]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545533714432ULL),((void*)545533706240ULL));
stats[2407]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531568128ULL),((void*)545533714432ULL),((void*)545534004736ULL));
stats[2408]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002407;}
stats[2409]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002408;}
{struct Submit submit={5,6000,0,3,0,0,18446743524130529280ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002408;stats[0]++;stats[1]+=3;}
stats[2410]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531570432ULL,6144UL))return 2002409;
stats[2411]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533706240ULL),((void*)545531570432ULL),((void*)545534004736ULL),((void*)548072271872ULL));
stats[2412]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534008576ULL),((void*)545533706240ULL));
stats[2413]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545533712384ULL),((void*)545534014976ULL),((void*)545533706240ULL),((void*)545534008576ULL),((void*)545533998592ULL));
stats[2414]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545534004736ULL),((void*)545533712384ULL));
stats[2415]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545533706240ULL),((void*)545533712384ULL),((void*)545534004736ULL),((void*)545533995520ULL));
stats[2416]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545533706240ULL),((void*)545534008576ULL));
stats[2417]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002416;}
stats[2418]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002417;}
{struct Submit submit={5,6000,0,3,0,0,18446743524130531328ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002417;stats[0]++;stats[1]+=3;}
stats[2419]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,98304UL))return 2002418;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),98304UL);
stats[2420]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545533718528ULL),((void*)545532638976ULL),((void*)545534008576ULL),((void*)548074254336ULL));
stats[2421]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545533816832ULL),((void*)545533718528ULL));
stats[2422]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545533865984ULL),((void*)545533718528ULL));
stats[2423]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545533718528ULL),((void*)545533816832ULL),((void*)545533865984ULL),((void*)545534009088ULL));
stats[2424]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545533767680ULL),((void*)545533718528ULL));
stats[2425]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545533784064ULL),((void*)545533718528ULL));
stats[2426]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545533800448ULL),((void*)545533718528ULL));
stats[2427]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533718528ULL),((void*)545533767680ULL));
stats[2428]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533734912ULL),((void*)545533784064ULL));
stats[2429]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533751296ULL),((void*)545533800448ULL));
stats[2430]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545533718528ULL),((void*)545534004736ULL));
stats[2431]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531572480ULL),((void*)545533734912ULL),((void*)545534004992ULL));
stats[2432]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531576832ULL),((void*)545533751296ULL),((void*)545533706240ULL));
stats[2433]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002432;}
stats[2434]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002433;}
stats[2435]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002434;}
stats[2436]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002435;}
{struct Submit submit={5,6000,0,3,0,0,18446743524130533376ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002435;stats[0]++;stats[1]+=3;}
stats[2437]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531572480ULL)[r];unsigned b=((const unsigned*)545531572480ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002436;}
{struct Submit submit={5,6000,0,3,0,0,18446743524130535424ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002436;stats[0]++;stats[1]+=3;}
stats[2438]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531576832ULL)[r];unsigned b=((const unsigned*)545531576832ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002437;}
{struct Submit submit={5,6000,0,3,0,0,18446743524130537472ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002437;stats[0]++;stats[1]+=3;}
stats[2439]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531581184ULL,6144UL))return 2002438;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637184ULL),((void*)545531581184ULL),6144UL);
stats[2440]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531587328ULL,6144UL))return 2002439;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532643328ULL),((void*)545531587328ULL),6144UL);
stats[2441]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531593472ULL,6144UL))return 2002440;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532649472ULL),((void*)545531593472ULL),6144UL);
stats[2442]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533992448ULL),((void*)545532637184ULL),((void*)545534004736ULL),((void*)548072304640ULL));
stats[2443]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533718528ULL),((void*)545532643328ULL),((void*)545534004992ULL),((void*)548072296448ULL));
stats[2444]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533724672ULL),((void*)545532649472ULL),((void*)545533706240ULL),((void*)548072288256ULL));
stats[2445]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545534004736ULL),((void*)545533992448ULL),((void*)545533718528ULL),((void*)545533724672ULL));
stats[2446]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545533706240ULL),((void*)545533712384ULL),((void*)545533992448ULL),((void*)545533718528ULL),((void*)545533724672ULL),((void*)545534004736ULL),((void*)545534001664ULL));
stats[2447]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545533992448ULL),((void*)545533706240ULL));
stats[2448]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545533992448ULL),((void*)545533998592ULL));
stats[2449]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002448;}
stats[2450]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002449;}
{struct Submit submit={5,6000,0,3,0,0,18446743524130539520ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002449;stats[0]++;stats[1]+=3;}
stats[2451]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,1024UL))return 2002450;
stats[2452]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545533992448ULL),((void*)545531569920ULL),((void*)545533998592ULL),((void*)548072267776ULL));
stats[2453]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545533993472ULL),((void*)545533992448ULL),((void*)545534323712ULL));
stats[2454]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545531568128ULL),((void*)545533993472ULL),((void*)545533992448ULL));
stats[2455]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002454;}
stats[2456]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002455;}
{struct Submit submit={5,6000,0,3,0,0,18446743524130541568ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002455;stats[0]++;stats[1]+=3;}
stats[2457]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531568896ULL,6144UL))return 2002456;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637952ULL),((void*)545531568896ULL),6144UL);
stats[2458]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533992704ULL),((void*)545532637952ULL),((void*)545533992448ULL),((void*)548072259584ULL));
stats[2459]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533992448ULL),((void*)545533992704ULL));
stats[2460]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545533998848ULL),((void*)545533706240ULL),((void*)545533992704ULL),((void*)545533992448ULL),((void*)545534005504ULL),((void*)545534005248ULL));
stats[2461]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533992448ULL),((void*)545533998848ULL));
stats[2462]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545992794112ULL)(((void*)545533992704ULL),value0);
stats[2463]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545533992960ULL));
stats[2464]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545533706240ULL),((void*)545533998848ULL),((void*)545533992448ULL),((void*)545533976320ULL));
stats[2465]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545533706240ULL),((void*)545533992448ULL));
stats[2466]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002465;}
stats[2467]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002466;}
{struct Submit submit={5,6000,0,3,0,0,18446743524130543616ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002466;stats[0]++;stats[1]+=3;}
stats[2468]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,8192UL))return 2002467;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),8192UL);
stats[2469]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545533706240ULL),((void*)545532638976ULL),((void*)545533992448ULL),((void*)548072226816ULL));
stats[2470]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545533992448ULL),((void*)545533706240ULL));
stats[2471]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545992773632ULL)(((void*)545533714432ULL),((void*)545533706240ULL),((void*)545533992448ULL),((void*)545533988608ULL),((void*)545930379264ULL),value0);
stats[2472]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545533706240ULL),((void*)545533714432ULL),((void*)545963409408ULL),((void*)545533992704ULL));
stats[2473]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545533714432ULL),((void*)545533706240ULL));
stats[2474]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545531568128ULL),((void*)545533714432ULL),((void*)545533988608ULL));
stats[2475]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002474;}
stats[2476]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002475;}
{struct Submit submit={5,6000,0,3,0,0,18446743524130545664ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002475;stats[0]++;stats[1]+=3;}
stats[2477]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531570432ULL,6144UL))return 2002476;
stats[2478]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533706240ULL),((void*)545531570432ULL),((void*)545533988608ULL),((void*)548072218624ULL));
stats[2479]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533992448ULL),((void*)545533706240ULL));
stats[2480]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545533712384ULL),((void*)545533998848ULL),((void*)545533706240ULL),((void*)545533992448ULL),((void*)545533982464ULL));
stats[2481]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533988608ULL),((void*)545533712384ULL));
stats[2482]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545533706240ULL),((void*)545533712384ULL),((void*)545533988608ULL),((void*)545533979392ULL));
stats[2483]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545533706240ULL),((void*)545533992448ULL));
stats[2484]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002483;}
stats[2485]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002484;}
{struct Submit submit={5,6000,0,3,0,0,18446743524130547712ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002484;stats[0]++;stats[1]+=3;}
stats[2486]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,98304UL))return 2002485;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),98304UL);
stats[2487]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545533718528ULL),((void*)545532638976ULL),((void*)545533992448ULL),((void*)548074156032ULL));
stats[2488]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545533816832ULL),((void*)545533718528ULL));
stats[2489]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545533865984ULL),((void*)545533718528ULL));
stats[2490]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545533718528ULL),((void*)545533816832ULL),((void*)545533865984ULL),((void*)545533992960ULL));
stats[2491]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545533767680ULL),((void*)545533718528ULL));
stats[2492]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545533784064ULL),((void*)545533718528ULL));
stats[2493]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545533800448ULL),((void*)545533718528ULL));
stats[2494]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533718528ULL),((void*)545533767680ULL));
stats[2495]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533734912ULL),((void*)545533784064ULL));
stats[2496]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533751296ULL),((void*)545533800448ULL));
stats[2497]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545533718528ULL),((void*)545533988608ULL));
stats[2498]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531572480ULL),((void*)545533734912ULL),((void*)545533988864ULL));
stats[2499]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531576832ULL),((void*)545533751296ULL),((void*)545533706240ULL));
stats[2500]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002499;}
stats[2501]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002500;}
stats[2502]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002501;}
stats[2503]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002502;}
{struct Submit submit={5,6000,0,3,0,0,18446743524130549760ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002502;stats[0]++;stats[1]+=3;}
stats[2504]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531572480ULL)[r];unsigned b=((const unsigned*)545531572480ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002503;}
{struct Submit submit={5,6000,0,3,0,0,18446743524130551808ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002503;stats[0]++;stats[1]+=3;}
stats[2505]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531576832ULL)[r];unsigned b=((const unsigned*)545531576832ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002504;}
{struct Submit submit={5,6000,0,3,0,0,18446743525984567296ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002504;stats[0]++;stats[1]+=3;}
stats[2506]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531581184ULL,6144UL))return 2002505;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637184ULL),((void*)545531581184ULL),6144UL);
stats[2507]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531587328ULL,6144UL))return 2002506;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532643328ULL),((void*)545531587328ULL),6144UL);
stats[2508]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531593472ULL,6144UL))return 2002507;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532649472ULL),((void*)545531593472ULL),6144UL);
stats[2509]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533976320ULL),((void*)545532637184ULL),((void*)545533988608ULL),((void*)548072251392ULL));
stats[2510]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533718528ULL),((void*)545532643328ULL),((void*)545533988864ULL),((void*)548072243200ULL));
stats[2511]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533724672ULL),((void*)545532649472ULL),((void*)545533706240ULL),((void*)548072235008ULL));
stats[2512]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545533988608ULL),((void*)545533976320ULL),((void*)545533718528ULL),((void*)545533724672ULL));
stats[2513]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545533706240ULL),((void*)545533712384ULL),((void*)545533976320ULL),((void*)545533718528ULL),((void*)545533724672ULL),((void*)545533988608ULL),((void*)545533985536ULL));
stats[2514]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545533976320ULL),((void*)545533706240ULL));
stats[2515]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545533976320ULL),((void*)545533982464ULL));
stats[2516]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002515;}
stats[2517]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002516;}
{struct Submit submit={5,6000,0,3,0,0,18446743525984569344ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002516;stats[0]++;stats[1]+=3;}
stats[2518]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,1024UL))return 2002517;
stats[2519]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545533976320ULL),((void*)545531569920ULL),((void*)545533982464ULL),((void*)548072214528ULL));
stats[2520]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545533977344ULL),((void*)545533976320ULL),((void*)545534324736ULL));
stats[2521]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545531568128ULL),((void*)545533977344ULL),((void*)545533976320ULL));
stats[2522]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002521;}
stats[2523]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002522;}
{struct Submit submit={5,6000,0,3,0,0,18446743525984571392ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002522;stats[0]++;stats[1]+=3;}
stats[2524]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531568896ULL,6144UL))return 2002523;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637952ULL),((void*)545531568896ULL),6144UL);
stats[2525]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533976576ULL),((void*)545532637952ULL),((void*)545533976320ULL),((void*)548072206336ULL));
stats[2526]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533976320ULL),((void*)545533976576ULL));
stats[2527]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545533982720ULL),((void*)545533706240ULL),((void*)545533976576ULL),((void*)545533976320ULL),((void*)545533989376ULL),((void*)545533989120ULL));
stats[2528]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533976320ULL),((void*)545533982720ULL));
stats[2529]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))545992794112ULL)(((void*)545533976576ULL),value0);
stats[2530]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545533976832ULL));
stats[2531]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545533706240ULL),((void*)545533982720ULL),((void*)545533976320ULL),((void*)545533959680ULL));
stats[2532]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545533706240ULL),((void*)545533976320ULL));
stats[2533]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002532;}
stats[2534]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002533;}
{struct Submit submit={5,6000,0,3,0,0,18446743525984573440ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002533;stats[0]++;stats[1]+=3;}
stats[2535]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,16384UL))return 2002534;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),16384UL);
stats[2536]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547578646528ULL)(((void*)545533706240ULL),((void*)545532638976ULL),((void*)545533976320ULL),((void*)548072165376ULL));
stats[2537]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547578642432ULL)(((void*)545533976320ULL),((void*)545533706240ULL));
stats[2538]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))545992769536ULL)(((void*)545533722624ULL),((void*)545533706240ULL),((void*)545533976320ULL),((void*)545533971968ULL),((void*)545546043392ULL),value0);
stats[2539]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547788783616ULL)(((void*)545533706240ULL),((void*)545533722624ULL),((void*)545962360832ULL),((void*)545533976576ULL));
stats[2540]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533722624ULL),((void*)545533706240ULL));
stats[2541]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545533722624ULL),((void*)545533976320ULL));
stats[2542]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002541;}
stats[2543]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002542;}
{struct Submit submit={5,6000,0,3,0,0,18446743525984575488ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002542;stats[0]++;stats[1]+=3;}
stats[2544]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531572480ULL,6144UL))return 2002543;
stats[2545]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533706240ULL),((void*)545531572480ULL),((void*)545533976320ULL),((void*)548072157184ULL));
stats[2546]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533976320ULL),((void*)545533706240ULL));
stats[2547]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545533712384ULL),((void*)545533982720ULL),((void*)545533706240ULL),((void*)545533976320ULL),((void*)545533965824ULL));
stats[2548]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533976320ULL),((void*)545533712384ULL));
stats[2549]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545533706240ULL),((void*)545533712384ULL),((void*)545533976320ULL),((void*)545533962752ULL));
stats[2550]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545533706240ULL),((void*)545533976320ULL));
stats[2551]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002550;}
stats[2552]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002551;}
{struct Submit submit={5,6000,0,3,0,0,18446743525984577536ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002551;stats[0]++;stats[1]+=3;}
stats[2553]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,98304UL))return 2002552;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532638976ULL),((void*)545531569920ULL),98304UL);
stats[2554]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545533718528ULL),((void*)545532638976ULL),((void*)545533976320ULL),((void*)548074057728ULL));
stats[2555]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545533816832ULL),((void*)545533718528ULL));
stats[2556]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545533865984ULL),((void*)545533718528ULL));
stats[2557]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545533915136ULL),((void*)545533816832ULL),((void*)545533865984ULL),((void*)545533976832ULL));
stats[2558]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545533718528ULL),((void*)545533915136ULL));
stats[2559]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545533734912ULL),((void*)545533915136ULL));
stats[2560]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545533751296ULL),((void*)545533915136ULL));
stats[2561]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533767680ULL),((void*)545533718528ULL));
stats[2562]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533718528ULL),((void*)545533734912ULL));
stats[2563]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545533734912ULL),((void*)545533751296ULL));
stats[2564]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531568128ULL),((void*)545533767680ULL),((void*)545533971968ULL));
stats[2565]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531572480ULL),((void*)545533718528ULL),((void*)545533972224ULL));
stats[2566]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545531576832ULL),((void*)545533734912ULL),((void*)545533972480ULL));
stats[2567]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002566;}
stats[2568]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002567;}
stats[2569]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002568;}
stats[2570]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002569;}
{struct Submit submit={5,6000,0,3,0,0,18446743525984579584ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002569;stats[0]++;stats[1]+=3;}
stats[2571]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531572480ULL)[r];unsigned b=((const unsigned*)545531572480ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002570;}
{struct Submit submit={5,6000,0,3,0,0,18446743525984581632ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002570;stats[0]++;stats[1]+=3;}
stats[2572]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531576832ULL)[r];unsigned b=((const unsigned*)545531576832ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002571;}
{struct Submit submit={5,6000,0,3,0,0,18446743525984583680ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002571;stats[0]++;stats[1]+=3;}
stats[2573]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531581184ULL,6144UL))return 2002572;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637184ULL),((void*)545531581184ULL),6144UL);
stats[2574]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531587328ULL,6144UL))return 2002573;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532643328ULL),((void*)545531587328ULL),6144UL);
stats[2575]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531593472ULL,6144UL))return 2002574;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532649472ULL),((void*)545531593472ULL),6144UL);
stats[2576]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533706240ULL),((void*)545532637184ULL),((void*)545533971968ULL),((void*)548072198144ULL));
stats[2577]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533718528ULL),((void*)545532643328ULL),((void*)545533972224ULL),((void*)548072189952ULL));
stats[2578]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533724672ULL),((void*)545532649472ULL),((void*)545533972480ULL),((void*)548072181760ULL));
stats[2579]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545533971968ULL),((void*)545533706240ULL),((void*)545533718528ULL),((void*)545533724672ULL));
stats[2580]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545533730816ULL),((void*)545533712384ULL),((void*)545533706240ULL),((void*)545533718528ULL),((void*)545533724672ULL),((void*)545533971968ULL),((void*)545533968896ULL));
stats[2581]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545533706240ULL),((void*)545533730816ULL));
stats[2582]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545533706240ULL),((void*)545533712384ULL));
stats[2583]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002582;}
stats[2584]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002583;}
{struct Submit submit={5,6000,0,3,0,0,18446743525984585728ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002583;stats[0]++;stats[1]+=3;}
stats[2585]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531569920ULL,1024UL))return 2002584;
stats[2586]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545533706240ULL),((void*)545531569920ULL),((void*)545533712384ULL),((void*)548072153088ULL));
stats[2587]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545533707264ULL),((void*)545533706240ULL),((void*)545534325760ULL));
stats[2588]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545531568128ULL),((void*)545533707264ULL),((void*)545533706240ULL));
stats[2589]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002588;}
stats[2590]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002589;}
{struct Submit submit={5,6000,0,3,0,0,18446743525984587776ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002589;stats[0]++;stats[1]+=3;}
stats[2591]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531568896ULL,6144UL))return 2002590;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532637952ULL),((void*)545531568896ULL),6144UL);
stats[2592]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545533706496ULL),((void*)545532637952ULL),((void*)545533706240ULL),((void*)548072144896ULL));
stats[2593]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533706240ULL),((void*)545533706496ULL));
stats[2594]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545533712640ULL),((void*)545533730816ULL),((void*)545533706496ULL),((void*)545533706240ULL),((void*)545533973248ULL),((void*)545533972992ULL));
stats[2595]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545533706240ULL),((void*)545533712640ULL));
stats[2596]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))546498609152ULL)(((void*)545533706496ULL),((void*)545533712640ULL),((void*)545533706240ULL),((void*)538041762176ULL));
stats[2597]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531568128ULL),((void*)545533706496ULL),((void*)545533706240ULL));
stats[2598]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531569920ULL),((void*)545533706496ULL),((void*)545533712640ULL));
stats[2599]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531571712ULL),((void*)545533706496ULL),((void*)545533712896ULL));
stats[2600]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531573504ULL),((void*)545533706496ULL),((void*)545533713152ULL));
stats[2601]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531575296ULL),((void*)545533706496ULL),((void*)545533713408ULL));
stats[2602]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531577088ULL),((void*)545533706496ULL),((void*)545533713664ULL));
stats[2603]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531578880ULL),((void*)545533706496ULL),((void*)545533713920ULL));
stats[2604]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531580672ULL),((void*)545533706496ULL),((void*)545533714176ULL));
stats[2605]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531582464ULL),((void*)545533706496ULL),((void*)545533714432ULL));
stats[2606]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531584256ULL),((void*)545533706496ULL),((void*)545533714688ULL));
stats[2607]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545531586048ULL),((void*)545533706496ULL),((void*)545533714944ULL));
stats[2608]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002607;}
stats[2609]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,1792ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002608;}
stats[2610]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,3584ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002609;}
stats[2611]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,5376ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002610;}
stats[2612]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,7168ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002611;}
stats[2613]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,8960ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002612;}
stats[2614]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,10752ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002613;}
stats[2615]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,12544ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002614;}
stats[2616]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,14336ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002615;}
stats[2617]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,16128ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002616;}
stats[2618]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743524132749312ULL,17920ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002617;}
stats[2619]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531568128ULL)[r];unsigned b=((const unsigned*)545531568128ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002618;}
{struct Submit submit={5,6000,0,3,0,0,18446743525984589824ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002618;stats[0]++;stats[1]+=3;}
stats[2620]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531569920ULL)[r];unsigned b=((const unsigned*)545531569920ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002619;}
{struct Submit submit={5,6000,0,3,0,0,18446743525984591872ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002619;stats[0]++;stats[1]+=3;}
stats[2621]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531571712ULL)[r];unsigned b=((const unsigned*)545531571712ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002620;}
{struct Submit submit={5,6000,0,3,0,0,18446743525984593920ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002620;stats[0]++;stats[1]+=3;}
stats[2622]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531573504ULL)[r];unsigned b=((const unsigned*)545531573504ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002621;}
{struct Submit submit={5,6000,0,3,0,0,18446743525984595968ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002621;stats[0]++;stats[1]+=3;}
stats[2623]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531575296ULL)[r];unsigned b=((const unsigned*)545531575296ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002622;}
{struct Submit submit={5,6000,0,3,0,0,18446743525984598016ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002622;stats[0]++;stats[1]+=3;}
stats[2624]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531577088ULL)[r];unsigned b=((const unsigned*)545531577088ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002623;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100486656ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002623;stats[0]++;stats[1]+=3;}
stats[2625]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531578880ULL)[r];unsigned b=((const unsigned*)545531578880ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002624;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100488704ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002624;stats[0]++;stats[1]+=3;}
stats[2626]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531580672ULL)[r];unsigned b=((const unsigned*)545531580672ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002625;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100490752ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002625;stats[0]++;stats[1]+=3;}
stats[2627]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531582464ULL)[r];unsigned b=((const unsigned*)545531582464ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002626;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100492800ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002626;stats[0]++;stats[1]+=3;}
stats[2628]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531584256ULL)[r];unsigned b=((const unsigned*)545531584256ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002627;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100494848ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002627;stats[0]++;stats[1]+=3;}
stats[2629]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545531586048ULL)[r];unsigned b=((const unsigned*)545531586048ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002628;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100496896ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002628;stats[0]++;stats[1]+=3;}
stats[2630]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531587840ULL,65536UL))return 2002629;
stats[2631]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531653376ULL,98304UL))return 2002630;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532722432ULL),((void*)545531653376ULL),98304UL);
stats[2632]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531751680ULL,98304UL))return 2002631;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532820736ULL),((void*)545531751680ULL),98304UL);
stats[2633]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531849984ULL,98304UL))return 2002632;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545532919040ULL),((void*)545531849984ULL),98304UL);
stats[2634]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545531948288ULL,98304UL))return 2002633;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545533017344ULL),((void*)545531948288ULL),98304UL);
stats[2635]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545532046592ULL,98304UL))return 2002634;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545533115648ULL),((void*)545532046592ULL),98304UL);
stats[2636]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545532144896ULL,98304UL))return 2002635;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545533213952ULL),((void*)545532144896ULL),98304UL);
stats[2637]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545532243200ULL,98304UL))return 2002636;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545533312256ULL),((void*)545532243200ULL),98304UL);
stats[2638]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545532341504ULL,98304UL))return 2002637;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545533410560ULL),((void*)545532341504ULL),98304UL);
stats[2639]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545532439808ULL,98304UL))return 2002638;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545533508864ULL),((void*)545532439808ULL),98304UL);
stats[2640]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545532538112ULL,98304UL))return 2002639;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545533607168ULL),((void*)545532538112ULL),98304UL);
stats[2641]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))546423812096ULL)(((void*)545533715200ULL),((void*)545531587840ULL),((void*)545533706240ULL),((void*)548071706624ULL));
stats[2642]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545533780736ULL),((void*)545532722432ULL),((void*)545533712640ULL),((void*)548065476608ULL));
stats[2643]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545533879040ULL),((void*)545532820736ULL),((void*)545533712896ULL),((void*)548065574912ULL));
stats[2644]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545533977344ULL),((void*)545532919040ULL),((void*)545533713152ULL),((void*)548065673216ULL));
stats[2645]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545534075648ULL),((void*)545533017344ULL),((void*)545533713408ULL),((void*)548068933632ULL));
stats[2646]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545534173952ULL),((void*)545533115648ULL),((void*)545533713664ULL),((void*)548069031936ULL));
stats[2647]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545534272256ULL),((void*)545533213952ULL),((void*)545533713920ULL),((void*)548069130240ULL));
stats[2648]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545534370560ULL),((void*)545533312256ULL),((void*)545533714176ULL),((void*)548069228544ULL));
stats[2649]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545534468864ULL),((void*)545533410560ULL),((void*)545533714432ULL),((void*)548071772160ULL));
stats[2650]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545534567168ULL),((void*)545533508864ULL),((void*)545533714688ULL),((void*)548071870464ULL));
stats[2651]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545534665472ULL),((void*)545533607168ULL),((void*)545533714944ULL),((void*)548071968768ULL));
stats[2652]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*,void*,void*,void*,void*,void*))546423808000ULL)(((void*)545534763776ULL),((void*)545534665472ULL),((void*)545534567168ULL),((void*)545534468864ULL),((void*)545534370560ULL),((void*)545534272256ULL),((void*)545534173952ULL),((void*)545534075648ULL),((void*)545533977344ULL),((void*)545533879040ULL),((void*)545533780736ULL),((void*)545533715200ULL));
stats[2653]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545535815680ULL)(((void*)545533706240ULL),((void*)545534763776ULL));
stats[2654]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))546093142016ULL)(((void*)546486984704ULL),((void*)545533706240ULL));
stats[2655]=now()-begin;}
return 0;}