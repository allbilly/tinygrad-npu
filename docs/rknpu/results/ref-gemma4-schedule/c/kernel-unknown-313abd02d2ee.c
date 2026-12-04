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
}static inline U64 now(void){long ts[2];((int(*)(int,void*))548221634704ULL)(1,ts);return (U64)ts[0]*1000000000ULL+ts[1];}int replay(void *input0,long long value0,unsigned long long *stats) { stats[0]=stats[1]=0;
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545302142976ULL));
stats[2]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545302143232ULL));
stats[3]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302143488ULL),((void*)541508294432ULL));
stats[4]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302146560ULL),((void*)541535458080ULL));
stats[5]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302149632ULL),((void*)541545909056ULL));
stats[6]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302152704ULL),((void*)541545915200ULL));
stats[7]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545302155776ULL),((void*)541514985248ULL));
stats[8]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545302156288ULL),((void*)541508293408ULL));
stats[9]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545302156800ULL),((void*)541545909024ULL));
stats[10]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302157056ULL),((void*)541545921344ULL));
stats[11]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302160128ULL),((void*)541469824768ULL));
stats[12]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302163200ULL),((void*)541496988416ULL));
stats[13]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302166272ULL),((void*)541507439392ULL));
stats[14]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302169344ULL),((void*)541507445536ULL));
stats[15]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545302172416ULL),((void*)541476515584ULL));
stats[16]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545302172928ULL),((void*)541469823744ULL));
stats[17]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545302173440ULL),((void*)541507439360ULL));
stats[18]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302173696ULL),((void*)541507451680ULL));
stats[19]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302176768ULL),((void*)541431355104ULL));
stats[20]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302179840ULL),((void*)541458518752ULL));
stats[21]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302182912ULL),((void*)541468969728ULL));
stats[22]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302185984ULL),((void*)541468975872ULL));
stats[23]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545302189056ULL),((void*)541438045920ULL));
stats[24]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545302189568ULL),((void*)541431354080ULL));
stats[25]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545302190080ULL),((void*)541468969696ULL));
stats[26]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302190336ULL),((void*)541468982016ULL));
stats[27]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302193408ULL),((void*)541392885440ULL));
stats[28]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302196480ULL),((void*)541420049088ULL));
stats[29]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302199552ULL),((void*)541430500064ULL));
stats[30]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302202624ULL),((void*)541430506208ULL));
stats[31]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545302205696ULL),((void*)541399576256ULL));
stats[32]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545302206208ULL),((void*)541392884416ULL));
stats[33]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545302206720ULL),((void*)541430500032ULL));
stats[34]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302206976ULL),((void*)541430512352ULL));
stats[35]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302210048ULL),((void*)541347312288ULL));
stats[36]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302213120ULL),((void*)541381579424ULL));
stats[37]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302216192ULL),((void*)541392030400ULL));
stats[38]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302219264ULL),((void*)541392036544ULL));
stats[39]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545302222336ULL),((void*)541360687776ULL));
stats[40]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545302223360ULL),((void*)541347310240ULL));
stats[41]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545302224384ULL),((void*)541392030368ULL));
stats[42]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302224640ULL),((void*)541392042688ULL));
stats[43]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302227712ULL),((void*)541308423808ULL));
stats[44]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302230784ULL),((void*)541335587456ULL));
stats[45]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302233856ULL),((void*)541346038432ULL));
stats[46]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302236928ULL),((void*)541346044576ULL));
stats[47]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545302240000ULL),((void*)541315114624ULL));
stats[48]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545302240512ULL),((void*)541308422784ULL));
stats[49]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545302241024ULL),((void*)541346038400ULL));
stats[50]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302241280ULL),((void*)541346050720ULL));
stats[51]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302244352ULL),((void*)541269954144ULL));
stats[52]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302247424ULL),((void*)541297117792ULL));
stats[53]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302250496ULL),((void*)541307568768ULL));
stats[54]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302253568ULL),((void*)541307574912ULL));
stats[55]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545302256640ULL),((void*)541276644960ULL));
stats[56]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545302257152ULL),((void*)541269953120ULL));
stats[57]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545302257664ULL),((void*)541307568736ULL));
stats[58]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302257920ULL),((void*)541307581056ULL));
stats[59]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302260992ULL),((void*)541231484480ULL));
stats[60]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302264064ULL),((void*)541258648128ULL));
stats[61]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302267136ULL),((void*)541269099104ULL));
stats[62]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302270208ULL),((void*)541269105248ULL));
stats[63]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545302273280ULL),((void*)541238175296ULL));
stats[64]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545302273792ULL),((void*)541231483456ULL));
stats[65]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545302274304ULL),((void*)541269099072ULL));
stats[66]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302274560ULL),((void*)541269111392ULL));
stats[67]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302277632ULL),((void*)541193014816ULL));
stats[68]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302280704ULL),((void*)541220178464ULL));
stats[69]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302283776ULL),((void*)541230629440ULL));
stats[70]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302286848ULL),((void*)541230635584ULL));
stats[71]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545302289920ULL),((void*)541199705632ULL));
stats[72]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545302290432ULL),((void*)541193013792ULL));
stats[73]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545302290944ULL),((void*)541230629408ULL));
stats[74]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302291200ULL),((void*)541230641728ULL));
stats[75]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302294272ULL),((void*)541147441664ULL));
stats[76]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302297344ULL),((void*)541181708800ULL));
stats[77]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302300416ULL),((void*)541192159776ULL));
stats[78]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302303488ULL),((void*)541192165920ULL));
stats[79]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545302306560ULL),((void*)541160817152ULL));
stats[80]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545302307584ULL),((void*)541147439616ULL));
stats[81]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545302308608ULL),((void*)541192159744ULL));
stats[82]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302308864ULL),((void*)541192172064ULL));
stats[83]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302311936ULL),((void*)541108553184ULL));
stats[84]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302315008ULL),((void*)541135716832ULL));
stats[85]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302318080ULL),((void*)541146167808ULL));
stats[86]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302321152ULL),((void*)541146173952ULL));
stats[87]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545302324224ULL),((void*)541115244000ULL));
stats[88]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545302324736ULL),((void*)541108552160ULL));
stats[89]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545302325248ULL),((void*)541146167776ULL));
stats[90]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302325504ULL),((void*)541146180096ULL));
stats[91]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302328576ULL),((void*)541070083520ULL));
stats[92]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302331648ULL),((void*)541097247168ULL));
stats[93]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302334720ULL),((void*)541107698144ULL));
stats[94]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302337792ULL),((void*)541107704288ULL));
stats[95]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545302340864ULL),((void*)541076774336ULL));
stats[96]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545302341376ULL),((void*)541070082496ULL));
stats[97]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545302341888ULL),((void*)541107698112ULL));
stats[98]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302342144ULL),((void*)541107710432ULL));
stats[99]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302345216ULL),((void*)541031613856ULL));
stats[100]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302348288ULL),((void*)541058777504ULL));
stats[101]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302351360ULL),((void*)541069228480ULL));
stats[102]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302354432ULL),((void*)541069234624ULL));
stats[103]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545302357504ULL),((void*)541038304672ULL));
stats[104]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545302358016ULL),((void*)541031612832ULL));
stats[105]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545302358528ULL),((void*)541069228448ULL));
stats[106]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302358784ULL),((void*)541069240768ULL));
stats[107]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302361856ULL),((void*)540993144192ULL));
stats[108]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302364928ULL),((void*)541020307840ULL));
stats[109]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302368000ULL),((void*)541030758816ULL));
stats[110]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302371072ULL),((void*)541030764960ULL));
stats[111]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545302374144ULL),((void*)540999835008ULL));
stats[112]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545302374656ULL),((void*)540993143168ULL));
stats[113]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545302375168ULL),((void*)541030758784ULL));
stats[114]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302375424ULL),((void*)541030771104ULL));
stats[115]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302378496ULL),((void*)541547182912ULL));
stats[116]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302381568ULL),((void*)541581450048ULL));
stats[117]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302384640ULL),((void*)541591901024ULL));
stats[118]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302387712ULL),((void*)541591907168ULL));
stats[119]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545302390784ULL),((void*)541560558400ULL));
stats[120]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545302391808ULL),((void*)541547180864ULL));
stats[121]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545302392832ULL),((void*)541591900992ULL));
stats[122]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302393088ULL),((void*)541591913312ULL));
stats[123]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302396160ULL),((void*)542918204864ULL));
stats[124]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302399232ULL),((void*)542972526016ULL));
stats[125]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302402304ULL),((void*)542993004000ULL));
stats[126]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302405376ULL),((void*)542993010144ULL));
stats[127]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545302408448ULL),((void*)542931580352ULL));
stats[128]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545302409472ULL),((void*)542993003968ULL));
stats[129]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302409728ULL),((void*)542993016288ULL));
stats[130]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302412800ULL),((void*)542849235360ULL));
stats[131]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302415872ULL),((void*)542896453024ULL));
stats[132]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302418944ULL),((void*)542916931008ULL));
stats[133]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302422016ULL),((void*)542916937152ULL));
stats[134]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545302425088ULL),((void*)542855926176ULL));
stats[135]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545302425600ULL),((void*)542916930976ULL));
stats[136]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302425856ULL),((void*)542916943296ULL));
stats[137]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302428928ULL),((void*)542780684672ULL));
stats[138]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302432000ULL),((void*)542827902336ULL));
stats[139]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302435072ULL),((void*)542848380320ULL));
stats[140]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302438144ULL),((void*)542848386464ULL));
stats[141]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545302441216ULL),((void*)542787375488ULL));
stats[142]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545302441728ULL),((void*)542848380288ULL));
stats[143]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302441984ULL),((void*)542848392608ULL));
stats[144]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302445056ULL),((void*)542712133984ULL));
stats[145]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302448128ULL),((void*)542759351648ULL));
stats[146]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302451200ULL),((void*)542779829632ULL));
stats[147]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302454272ULL),((void*)542779835776ULL));
stats[148]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545302457344ULL),((void*)542718824800ULL));
stats[149]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545302457856ULL),((void*)542779829600ULL));
stats[150]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302458112ULL),((void*)542779841920ULL));
stats[151]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302461184ULL),((void*)542643583296ULL));
stats[152]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302464256ULL),((void*)542690800960ULL));
stats[153]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302467328ULL),((void*)542711278944ULL));
stats[154]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302470400ULL),((void*)542711285088ULL));
stats[155]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545302473472ULL),((void*)542650274112ULL));
stats[156]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545302473984ULL),((void*)542711278912ULL));
stats[157]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302474240ULL),((void*)542711291232ULL));
stats[158]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302477312ULL),((void*)542567929120ULL));
stats[159]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302480384ULL),((void*)542622250272ULL));
stats[160]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302483456ULL),((void*)542642728256ULL));
stats[161]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302486528ULL),((void*)542642734400ULL));
stats[162]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545302489600ULL),((void*)542581304608ULL));
stats[163]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545302490624ULL),((void*)542642728224ULL));
stats[164]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302490880ULL),((void*)542642740544ULL));
stats[165]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302493952ULL),((void*)542498959616ULL));
stats[166]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302497024ULL),((void*)542546177280ULL));
stats[167]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302500096ULL),((void*)542566655264ULL));
stats[168]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302503168ULL),((void*)542566661408ULL));
stats[169]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545302506240ULL),((void*)542505650432ULL));
stats[170]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545302506752ULL),((void*)542566655232ULL));
stats[171]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302507008ULL),((void*)542566667552ULL));
stats[172]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302510080ULL),((void*)542430408928ULL));
stats[173]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302513152ULL),((void*)542477626592ULL));
stats[174]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302516224ULL),((void*)542498104576ULL));
stats[175]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302519296ULL),((void*)542498110720ULL));
stats[176]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545302522368ULL),((void*)542437099744ULL));
stats[177]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545302522880ULL),((void*)542498104544ULL));
stats[178]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302523136ULL),((void*)542498116864ULL));
stats[179]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302526208ULL),((void*)542361858240ULL));
stats[180]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302529280ULL),((void*)542409075904ULL));
stats[181]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302532352ULL),((void*)542429553888ULL));
stats[182]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302535424ULL),((void*)542429560032ULL));
stats[183]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545302538496ULL),((void*)542368549056ULL));
stats[184]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545302539008ULL),((void*)542429553856ULL));
stats[185]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302539264ULL),((void*)542429566176ULL));
stats[186]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302542336ULL),((void*)542293307552ULL));
stats[187]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302545408ULL),((void*)542340525216ULL));
stats[188]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302548480ULL),((void*)542361003200ULL));
stats[189]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302551552ULL),((void*)542361009344ULL));
stats[190]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545302554624ULL),((void*)542299998368ULL));
stats[191]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545302555136ULL),((void*)542361003168ULL));
stats[192]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302555392ULL),((void*)542361015488ULL));
stats[193]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302558464ULL),((void*)542217653376ULL));
stats[194]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302561536ULL),((void*)542271974528ULL));
stats[195]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302564608ULL),((void*)542292452512ULL));
stats[196]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302567680ULL),((void*)542292458656ULL));
stats[197]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545302570752ULL),((void*)542231028864ULL));
stats[198]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545302571776ULL),((void*)542292452480ULL));
stats[199]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302572032ULL),((void*)542292464800ULL));
stats[200]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302575104ULL),((void*)542148683872ULL));
stats[201]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302578176ULL),((void*)542195901536ULL));
stats[202]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302581248ULL),((void*)542216379520ULL));
stats[203]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302584320ULL),((void*)542216385664ULL));
stats[204]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545302587392ULL),((void*)542155374688ULL));
stats[205]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545302587904ULL),((void*)542216379488ULL));
stats[206]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302588160ULL),((void*)542216391808ULL));
stats[207]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302591232ULL),((void*)542080133184ULL));
stats[208]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302594304ULL),((void*)542127350848ULL));
stats[209]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302597376ULL),((void*)542147828832ULL));
stats[210]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302600448ULL),((void*)542147834976ULL));
stats[211]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545302603520ULL),((void*)542086824000ULL));
stats[212]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545302604032ULL),((void*)542147828800ULL));
stats[213]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302604288ULL),((void*)542147841120ULL));
stats[214]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302607360ULL),((void*)542011582496ULL));
stats[215]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302610432ULL),((void*)542058800160ULL));
stats[216]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302613504ULL),((void*)542079278144ULL));
stats[217]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302616576ULL),((void*)542079284288ULL));
stats[218]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545302619648ULL),((void*)542018273312ULL));
stats[219]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545302620160ULL),((void*)542079278112ULL));
stats[220]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302620416ULL),((void*)542079290432ULL));
stats[221]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302623488ULL),((void*)541943031808ULL));
stats[222]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302626560ULL),((void*)541990249472ULL));
stats[223]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302629632ULL),((void*)542010727456ULL));
stats[224]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302632704ULL),((void*)542010733600ULL));
stats[225]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545302635776ULL),((void*)541949722624ULL));
stats[226]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545302636288ULL),((void*)542010727424ULL));
stats[227]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302636544ULL),((void*)542010739744ULL));
stats[228]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302639616ULL),((void*)541867377632ULL));
stats[229]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302642688ULL),((void*)541921698784ULL));
stats[230]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302645760ULL),((void*)541942176768ULL));
stats[231]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302648832ULL),((void*)541942182912ULL));
stats[232]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545302651904ULL),((void*)541880753120ULL));
stats[233]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545302652928ULL),((void*)541942176736ULL));
stats[234]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302653184ULL),((void*)541942189056ULL));
stats[235]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302656256ULL),((void*)541798408128ULL));
stats[236]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302659328ULL),((void*)541845625792ULL));
stats[237]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302662400ULL),((void*)541866103776ULL));
stats[238]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302665472ULL),((void*)541866109920ULL));
stats[239]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545302668544ULL),((void*)541805098944ULL));
stats[240]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545302669056ULL),((void*)541866103744ULL));
stats[241]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302669312ULL),((void*)541866116064ULL));
stats[242]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302672384ULL),((void*)541729857440ULL));
stats[243]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302675456ULL),((void*)541777075104ULL));
stats[244]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302678528ULL),((void*)541797553088ULL));
stats[245]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302681600ULL),((void*)541797559232ULL));
stats[246]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545302684672ULL),((void*)541736548256ULL));
stats[247]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545302685184ULL),((void*)541797553056ULL));
stats[248]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302685440ULL),((void*)541797565376ULL));
stats[249]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302688512ULL),((void*)541661306752ULL));
stats[250]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302691584ULL),((void*)541708524416ULL));
stats[251]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302694656ULL),((void*)541729002400ULL));
stats[252]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302697728ULL),((void*)541729008544ULL));
stats[253]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545302700800ULL),((void*)541667997568ULL));
stats[254]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545302701312ULL),((void*)541729002368ULL));
stats[255]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302701568ULL),((void*)541729014688ULL));
stats[256]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302704640ULL),((void*)541592756064ULL));
stats[257]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302707712ULL),((void*)541639973728ULL));
stats[258]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302710784ULL),((void*)541660451712ULL));
stats[259]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302713856ULL),((void*)541660457856ULL));
stats[260]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545302716928ULL),((void*)541599446880ULL));
stats[261]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545302717440ULL),((void*)541660451680ULL));
stats[262]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545302717696ULL),((void*)541660464000ULL));
stats[263]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))548064219136ULL)(((void*)545302720768ULL),((void*)530611818880ULL),((char*)input0+0),((void*)545302142976ULL));
stats[264]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))548064194560ULL)(((void*)545302723840ULL),((void*)523148709248ULL),((char*)input0+0),((void*)545302143232ULL));
stats[265]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061827072ULL)(((void*)545302741760ULL),((void*)545302720768ULL));
stats[266]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061827072ULL)(((void*)545302747904ULL),((void*)545302720768ULL));
stats[267]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302741760ULL),((void*)545302142976ULL));
stats[268]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000267;}
stats[269]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000268;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100499968ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000268;stats[0]++;stats[1]+=3;}
stats[270]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,35840UL))return 2000269;
stats[271]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))548061622272ULL)(((void*)545302754048ULL),((void*)545300006656ULL),((void*)545302142976ULL),((void*)548065439744ULL));
stats[272]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061618176ULL)(((void*)545302142976ULL),((void*)545302754048ULL));
stats[273]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))548061614080ULL)(((void*)545302789888ULL),((void*)545302754048ULL),((void*)545302142976ULL),((void*)538069293440ULL),((void*)545302723840ULL));
stats[274]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061609984ULL)(((void*)545302720768ULL),((void*)545302789888ULL));
stats[275]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061605888ULL)(((void*)545302721792ULL),((void*)545302789888ULL));
stats[276]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061601792ULL)(((void*)545302722816ULL),((void*)545302789888ULL));
stats[277]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061597696ULL)(((void*)545302723840ULL),((void*)545302789888ULL));
stats[278]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061593600ULL)(((void*)545302724864ULL),((void*)545302789888ULL));
stats[279]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061589504ULL)(((void*)545302725888ULL),((void*)545302789888ULL));
stats[280]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061585408ULL)(((void*)545302726912ULL),((void*)545302789888ULL));
stats[281]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061581312ULL)(((void*)545302727936ULL),((void*)545302789888ULL));
stats[282]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061577216ULL)(((void*)545302728960ULL),((void*)545302789888ULL));
stats[283]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061573120ULL)(((void*)545302729984ULL),((void*)545302789888ULL));
stats[284]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061569024ULL)(((void*)545302731008ULL),((void*)545302789888ULL));
stats[285]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061564928ULL)(((void*)545302732032ULL),((void*)545302789888ULL));
stats[286]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061560832ULL)(((void*)545302733056ULL),((void*)545302789888ULL));
stats[287]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061556736ULL)(((void*)545302734080ULL),((void*)545302789888ULL));
stats[288]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061552640ULL)(((void*)545302735104ULL),((void*)545302789888ULL));
stats[289]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061548544ULL)(((void*)545302736128ULL),((void*)545302789888ULL));
stats[290]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061544448ULL)(((void*)545302737152ULL),((void*)545302789888ULL));
stats[291]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061540352ULL)(((void*)545302738176ULL),((void*)545302789888ULL));
stats[292]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061536256ULL)(((void*)545302739200ULL),((void*)545302789888ULL));
stats[293]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061532160ULL)(((void*)545302740224ULL),((void*)545302789888ULL));
stats[294]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061528064ULL)(((void*)545302741248ULL),((void*)545302789888ULL));
stats[295]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061523968ULL)(((void*)545302742272ULL),((void*)545302789888ULL));
stats[296]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061519872ULL)(((void*)545302743296ULL),((void*)545302789888ULL));
stats[297]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061515776ULL)(((void*)545302744320ULL),((void*)545302789888ULL));
stats[298]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061511680ULL)(((void*)545302745344ULL),((void*)545302789888ULL));
stats[299]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061507584ULL)(((void*)545302746368ULL),((void*)545302789888ULL));
stats[300]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061503488ULL)(((void*)545302754048ULL),((void*)545302789888ULL));
stats[301]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061499392ULL)(((void*)545302755072ULL),((void*)545302789888ULL));
stats[302]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061495296ULL)(((void*)545302756096ULL),((void*)545302789888ULL));
stats[303]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061491200ULL)(((void*)545302757120ULL),((void*)545302789888ULL));
stats[304]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061487104ULL)(((void*)545302758144ULL),((void*)545302789888ULL));
stats[305]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061483008ULL)(((void*)545302759168ULL),((void*)545302789888ULL));
stats[306]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061478912ULL)(((void*)545302760192ULL),((void*)545302789888ULL));
stats[307]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061474816ULL)(((void*)545302761216ULL),((void*)545302789888ULL));
stats[308]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061470720ULL)(((void*)545302762240ULL),((void*)545302789888ULL));
stats[309]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302142976ULL),((void*)545302747904ULL));
stats[310]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545302143232ULL),value0);
stats[311]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545302747392ULL));
stats[312]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302763264ULL),((void*)545302747904ULL),((void*)545302142976ULL),((void*)545302361856ULL));
stats[313]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302763264ULL),((void*)545302747648ULL));
stats[314]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000313;}
stats[315]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000314;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100502016ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000314;stats[0]++;stats[1]+=3;}
stats[316]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,10240UL))return 2000315;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),10240UL);
stats[317]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789144064ULL)(((void*)545302763264ULL),((void*)545301075712ULL),((void*)545302747648ULL),((void*)548223934464ULL));
stats[318]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789139968ULL)(((void*)545302142976ULL),((void*)545302763264ULL));
stats[319]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789135872ULL)(((void*)545302747648ULL),((void*)545302763264ULL));
stats[320]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789131776ULL)(((void*)545302361856ULL),((void*)545302763264ULL));
stats[321]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547789127680ULL)(((void*)545302773504ULL),((void*)545302763264ULL),((void*)545302142976ULL),((void*)545302374144ULL),((void*)545930379264ULL),value0);
stats[322]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))547789123584ULL)(((void*)547496861696ULL),((void*)545302763264ULL),((void*)545302747648ULL),((void*)545302374656ULL),((void*)545930379264ULL),((void*)545302361856ULL),value0);
stats[323]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545302763264ULL),((void*)545302773504ULL),((void*)547496861696ULL),((void*)545302143232ULL));
stats[324]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302771456ULL),((void*)545302763264ULL));
stats[325]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300004864ULL),((void*)545302771456ULL),((void*)545302747648ULL));
stats[326]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000325;}
stats[327]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000326;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100504064ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000326;stats[0]++;stats[1]+=3;}
stats[328]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300007168ULL,6144UL))return 2000327;
stats[329]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302763264ULL),((void*)545300007168ULL),((void*)545302747648ULL),((void*)548208164864ULL));
stats[330]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302747648ULL),((void*)545302763264ULL));
stats[331]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545302769408ULL),((void*)545302747904ULL),((void*)545302763264ULL),((void*)545302747648ULL),((void*)545302368000ULL));
stats[332]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302142976ULL),((void*)545302769408ULL));
stats[333]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302763264ULL),((void*)545302769408ULL),((void*)545302142976ULL),((void*)545302364928ULL));
stats[334]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302763264ULL),((void*)545302142976ULL));
stats[335]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000334;}
stats[336]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000335;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100506112ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000335;stats[0]++;stats[1]+=3;}
stats[337]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,49152UL))return 2000336;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),49152UL);
stats[338]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545302775552ULL),((void*)545301075712ULL),((void*)545302142976ULL),((void*)548223664128ULL));
stats[339]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545302824704ULL),((void*)545302775552ULL));
stats[340]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545302849280ULL),((void*)545302775552ULL));
stats[341]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545302775552ULL),((void*)545302824704ULL),((void*)545302849280ULL),((void*)545302747392ULL));
stats[342]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545302800128ULL),((void*)545302775552ULL));
stats[343]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545302361856ULL),((void*)545302775552ULL));
stats[344]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302775552ULL),((void*)545302800128ULL));
stats[345]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302791936ULL),((void*)545302361856ULL));
stats[346]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302775552ULL),((void*)545302142976ULL));
stats[347]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300009216ULL),((void*)545302791936ULL),((void*)545302143232ULL));
stats[348]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000347;}
stats[349]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000348;}
stats[350]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000349;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100508160ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000349;stats[0]++;stats[1]+=3;}
stats[351]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300009216ULL)[r];unsigned b=((const unsigned*)545300009216ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000350;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100510208ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000350;stats[0]++;stats[1]+=3;}
stats[352]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300011520ULL,6144UL))return 2000351;
stats[353]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300017664ULL,6144UL))return 2000352;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301073920ULL),((void*)545300017664ULL),6144UL);
stats[354]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302763264ULL),((void*)545300011520ULL),((void*)545302142976ULL),((void*)548208558080ULL));
stats[355]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747392ULL),((void*)545301073920ULL),((void*)545302143232ULL),((void*)548208336896ULL));
stats[356]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545302753536ULL),((void*)545302763264ULL),((void*)545302747392ULL));
stats[357]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545302361856ULL),((void*)545302769408ULL),((void*)545302763264ULL),((void*)545302747392ULL),((void*)545302753536ULL),((void*)545302371072ULL));
stats[358]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545302747392ULL),((void*)545302361856ULL));
stats[359]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302747392ULL),((void*)545302142976ULL));
stats[360]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000359;}
stats[361]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000360;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100512256ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000360;stats[0]++;stats[1]+=3;}
stats[362]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,1024UL))return 2000361;
stats[363]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545302747392ULL),((void*)545300006656ULL),((void*)545302142976ULL),((void*)548208156672ULL));
stats[364]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545302748416ULL),((void*)545302747392ULL),((void*)545302720768ULL));
stats[365]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545300004864ULL),((void*)545302748416ULL),((void*)545302142976ULL));
stats[366]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000365;}
stats[367]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000366;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100514304ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000366;stats[0]++;stats[1]+=3;}
stats[368]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300005632ULL,6144UL))return 2000367;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301074688ULL),((void*)545300005632ULL),6144UL);
stats[369]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747392ULL),((void*)545301074688ULL),((void*)545302142976ULL),((void*)548113764352ULL));
stats[370]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302753536ULL),((void*)545302747392ULL));
stats[371]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545302368000ULL),((void*)545302361856ULL),((void*)545302747392ULL),((void*)545302753536ULL),((void*)545302375424ULL),((void*)545302375168ULL));
stats[372]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302142976ULL),((void*)545302368000ULL));
stats[373]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545302143232ULL),value0);
stats[374]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545302720768ULL));
stats[375]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302361856ULL),((void*)545302368000ULL),((void*)545302142976ULL),((void*)545302345216ULL));
stats[376]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302361856ULL),((void*)545302142976ULL));
stats[377]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000376;}
stats[378]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000377;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100516352ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000377;stats[0]++;stats[1]+=3;}
stats[379]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,10240UL))return 2000378;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),10240UL);
stats[380]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789144064ULL)(((void*)545302763264ULL),((void*)545301075712ULL),((void*)545302142976ULL),((void*)548223791104ULL));
stats[381]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789139968ULL)(((void*)545302142976ULL),((void*)545302763264ULL));
stats[382]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789135872ULL)(((void*)545302721024ULL),((void*)545302763264ULL));
stats[383]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789131776ULL)(((void*)545302721280ULL),((void*)545302763264ULL));
stats[384]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547789127680ULL)(((void*)545302773504ULL),((void*)545302763264ULL),((void*)545302142976ULL),((void*)545302357504ULL),((void*)545930379264ULL),value0);
stats[385]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))547789123584ULL)(((void*)547400916992ULL),((void*)545302763264ULL),((void*)545302721024ULL),((void*)545302358016ULL),((void*)545930379264ULL),((void*)545302721280ULL),value0);
stats[386]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545302763264ULL),((void*)545302773504ULL),((void*)547400916992ULL),((void*)545302143232ULL));
stats[387]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302771456ULL),((void*)545302763264ULL));
stats[388]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300004864ULL),((void*)545302771456ULL),((void*)545302142976ULL));
stats[389]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000388;}
stats[390]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000389;}
{struct Submit submit={5,6000,0,3,0,0,18446743525100518400ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000389;stats[0]++;stats[1]+=3;}
stats[391]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300007168ULL,6144UL))return 2000390;
stats[392]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302361856ULL),((void*)545300007168ULL),((void*)545302142976ULL),((void*)548112867328ULL));
stats[393]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302142976ULL),((void*)545302361856ULL));
stats[394]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545302747392ULL),((void*)545302368000ULL),((void*)545302361856ULL),((void*)545302142976ULL),((void*)545302351360ULL));
stats[395]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302753536ULL),((void*)545302747392ULL));
stats[396]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302361856ULL),((void*)545302747392ULL),((void*)545302753536ULL),((void*)545302348288ULL));
stats[397]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302361856ULL),((void*)545302142976ULL));
stats[398]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000397;}
stats[399]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000398;}
{struct Submit submit={5,6000,0,3,0,0,18446743524327621632ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000398;stats[0]++;stats[1]+=3;}
stats[400]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,49152UL))return 2000399;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),49152UL);
stats[401]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545302763264ULL),((void*)545301075712ULL),((void*)545302142976ULL),((void*)548223533056ULL));
stats[402]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545302812416ULL),((void*)545302763264ULL));
stats[403]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545302836992ULL),((void*)545302763264ULL));
stats[404]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545302763264ULL),((void*)545302812416ULL),((void*)545302836992ULL),((void*)545302720768ULL));
stats[405]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545302361856ULL),((void*)545302763264ULL));
stats[406]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545302345216ULL),((void*)545302763264ULL));
stats[407]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302763264ULL),((void*)545302361856ULL));
stats[408]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302361856ULL),((void*)545302345216ULL));
stats[409]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302763264ULL),((void*)545302753536ULL));
stats[410]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300009216ULL),((void*)545302361856ULL),((void*)545302753792ULL));
stats[411]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000410;}
stats[412]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000411;}
stats[413]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000412;}
{struct Submit submit={5,6000,0,3,0,0,18446743524327623680ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000412;stats[0]++;stats[1]+=3;}
stats[414]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300009216ULL)[r];unsigned b=((const unsigned*)545300009216ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000413;}
{struct Submit submit={5,6000,0,3,0,0,18446743524327625728ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000413;stats[0]++;stats[1]+=3;}
stats[415]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300011520ULL,6144UL))return 2000414;
stats[416]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300017664ULL,6144UL))return 2000415;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301073920ULL),((void*)545300017664ULL),6144UL);
stats[417]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302345216ULL),((void*)545300011520ULL),((void*)545302753536ULL),((void*)548112883712ULL));
stats[418]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302361856ULL),((void*)545301073920ULL),((void*)545302753792ULL),((void*)548112875520ULL));
stats[419]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545302142976ULL),((void*)545302345216ULL),((void*)545302361856ULL));
stats[420]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545302368000ULL),((void*)545302747392ULL),((void*)545302345216ULL),((void*)545302361856ULL),((void*)545302142976ULL),((void*)545302354432ULL));
stats[421]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545302361856ULL),((void*)545302368000ULL));
stats[422]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302361856ULL),((void*)545302142976ULL));
stats[423]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000422;}
stats[424]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000423;}
{struct Submit submit={5,6000,0,3,0,0,18446743524327627776ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000423;stats[0]++;stats[1]+=3;}
stats[425]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,1024UL))return 2000424;
stats[426]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545302720768ULL),((void*)545300006656ULL),((void*)545302142976ULL),((void*)548112863232ULL));
stats[427]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545302374144ULL),((void*)545302720768ULL),((void*)545302721792ULL));
stats[428]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545300004864ULL),((void*)545302374144ULL),((void*)545302142976ULL));
stats[429]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000428;}
stats[430]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000429;}
{struct Submit submit={5,6000,0,3,0,0,18446743524327629824ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000429;stats[0]++;stats[1]+=3;}
stats[431]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300005632ULL,6144UL))return 2000430;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301074688ULL),((void*)545300005632ULL),6144UL);
stats[432]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302361856ULL),((void*)545301074688ULL),((void*)545302142976ULL),((void*)548112855040ULL));
stats[433]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302142976ULL),((void*)545302361856ULL));
stats[434]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545302747392ULL),((void*)545302368000ULL),((void*)545302361856ULL),((void*)545302142976ULL),((void*)545302358784ULL),((void*)545302358528ULL));
stats[435]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302753536ULL),((void*)545302747392ULL));
stats[436]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545302753792ULL),value0);
stats[437]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545302142976ULL));
stats[438]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302345216ULL),((void*)545302747392ULL),((void*)545302753536ULL),((void*)545302328576ULL));
stats[439]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302345216ULL),((void*)545302143232ULL));
stats[440]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000439;}
stats[441]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000440;}
{struct Submit submit={5,6000,0,3,0,0,18446743524327631872ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000440;stats[0]++;stats[1]+=3;}
stats[442]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,10240UL))return 2000441;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),10240UL);
stats[443]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789144064ULL)(((void*)545302345216ULL),((void*)545301075712ULL),((void*)545302143232ULL),((void*)548223438848ULL));
stats[444]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789139968ULL)(((void*)545302753536ULL),((void*)545302345216ULL));
stats[445]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789135872ULL)(((void*)545302143232ULL),((void*)545302345216ULL));
stats[446]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789131776ULL)(((void*)545302720768ULL),((void*)545302345216ULL));
stats[447]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547789127680ULL)(((void*)545302355456ULL),((void*)545302345216ULL),((void*)545302753536ULL),((void*)545302340864ULL),((void*)545930379264ULL),value0);
stats[448]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))547789123584ULL)(((void*)546498789376ULL),((void*)545302345216ULL),((void*)545302143232ULL),((void*)545302341376ULL),((void*)545930379264ULL),((void*)545302720768ULL),value0);
stats[449]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545302345216ULL),((void*)545302355456ULL),((void*)546498789376ULL),((void*)545302753792ULL));
stats[450]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302353408ULL),((void*)545302345216ULL));
stats[451]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300004864ULL),((void*)545302353408ULL),((void*)545302143232ULL));
stats[452]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000451;}
stats[453]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000452;}
{struct Submit submit={5,6000,0,3,0,0,18446743524327633920ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000452;stats[0]++;stats[1]+=3;}
stats[454]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300007168ULL,6144UL))return 2000453;
stats[455]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302345216ULL),((void*)545300007168ULL),((void*)545302143232ULL),((void*)548112830464ULL));
stats[456]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302143232ULL),((void*)545302345216ULL));
stats[457]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545302351360ULL),((void*)545302747392ULL),((void*)545302345216ULL),((void*)545302143232ULL),((void*)545302334720ULL));
stats[458]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302143232ULL),((void*)545302351360ULL));
stats[459]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302345216ULL),((void*)545302351360ULL),((void*)545302143232ULL),((void*)545302331648ULL));
stats[460]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302345216ULL),((void*)545302143232ULL));
stats[461]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000460;}
stats[462]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000461;}
{struct Submit submit={5,6000,0,3,0,0,18446743524327635968ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000461;stats[0]++;stats[1]+=3;}
stats[463]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,49152UL))return 2000462;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),49152UL);
stats[464]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545302763264ULL),((void*)545301075712ULL),((void*)545302143232ULL),((void*)548214247424ULL));
stats[465]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545302812416ULL),((void*)545302763264ULL));
stats[466]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545302836992ULL),((void*)545302763264ULL));
stats[467]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545302763264ULL),((void*)545302812416ULL),((void*)545302836992ULL),((void*)545302142976ULL));
stats[468]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545302357504ULL),((void*)545302763264ULL));
stats[469]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545302328576ULL),((void*)545302763264ULL));
stats[470]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302763264ULL),((void*)545302357504ULL));
stats[471]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302357504ULL),((void*)545302328576ULL));
stats[472]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302763264ULL),((void*)545302142976ULL));
stats[473]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300009216ULL),((void*)545302357504ULL),((void*)545302143232ULL));
stats[474]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000473;}
stats[475]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000474;}
stats[476]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000475;}
{struct Submit submit={5,6000,0,3,0,0,18446743524327638016ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000475;stats[0]++;stats[1]+=3;}
stats[477]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300009216ULL)[r];unsigned b=((const unsigned*)545300009216ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000476;}
{struct Submit submit={5,6000,0,3,0,0,18446743524327640064ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000476;stats[0]++;stats[1]+=3;}
stats[478]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300011520ULL,6144UL))return 2000477;
stats[479]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300017664ULL,6144UL))return 2000478;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301073920ULL),((void*)545300017664ULL),6144UL);
stats[480]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302345216ULL),((void*)545300011520ULL),((void*)545302142976ULL),((void*)548112846848ULL));
stats[481]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747392ULL),((void*)545301073920ULL),((void*)545302143232ULL),((void*)548112838656ULL));
stats[482]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545302753536ULL),((void*)545302345216ULL),((void*)545302747392ULL));
stats[483]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545302328576ULL),((void*)545302351360ULL),((void*)545302345216ULL),((void*)545302747392ULL),((void*)545302753536ULL),((void*)545302337792ULL));
stats[484]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545302747392ULL),((void*)545302328576ULL));
stats[485]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302747392ULL),((void*)545302142976ULL));
stats[486]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000485;}
stats[487]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000486;}
{struct Submit submit={5,6000,0,3,0,0,18446743524327642112ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000486;stats[0]++;stats[1]+=3;}
stats[488]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,1024UL))return 2000487;
stats[489]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545302720768ULL),((void*)545300006656ULL),((void*)545302142976ULL),((void*)548112826368ULL));
stats[490]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545302721792ULL),((void*)545302720768ULL),((void*)545302722816ULL));
stats[491]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545300004864ULL),((void*)545302721792ULL),((void*)545302142976ULL));
stats[492]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000491;}
stats[493]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000492;}
{struct Submit submit={5,6000,0,3,0,0,18446743524327644160ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000492;stats[0]++;stats[1]+=3;}
stats[494]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300005632ULL,6144UL))return 2000493;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301074688ULL),((void*)545300005632ULL),6144UL);
stats[495]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747392ULL),((void*)545301074688ULL),((void*)545302142976ULL),((void*)548112818176ULL));
stats[496]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302753536ULL),((void*)545302747392ULL));
stats[497]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545302334720ULL),((void*)545302328576ULL),((void*)545302747392ULL),((void*)545302753536ULL),((void*)545302342144ULL),((void*)545302341888ULL));
stats[498]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302142976ULL),((void*)545302334720ULL));
stats[499]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545302143232ULL),value0);
stats[500]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545302720768ULL));
stats[501]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302328576ULL),((void*)545302334720ULL),((void*)545302142976ULL),((void*)545302311936ULL));
stats[502]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302328576ULL),((void*)545302142976ULL));
stats[503]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000502;}
stats[504]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000503;}
{struct Submit submit={5,6000,0,3,0,0,18446743524327646208ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000503;stats[0]++;stats[1]+=3;}
stats[505]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,10240UL))return 2000504;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),10240UL);
stats[506]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789144064ULL)(((void*)545302340864ULL),((void*)545301075712ULL),((void*)545302142976ULL),((void*)548223426560ULL));
stats[507]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789139968ULL)(((void*)545302142976ULL),((void*)545302340864ULL));
stats[508]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789135872ULL)(((void*)545302721024ULL),((void*)545302340864ULL));
stats[509]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789131776ULL)(((void*)545302721280ULL),((void*)545302340864ULL));
stats[510]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547789127680ULL)(((void*)545302351104ULL),((void*)545302340864ULL),((void*)545302142976ULL),((void*)545302324224ULL),((void*)545930379264ULL),value0);
stats[511]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))547789123584ULL)(((void*)546486992896ULL),((void*)545302340864ULL),((void*)545302721024ULL),((void*)545302324736ULL),((void*)545930379264ULL),((void*)545302721280ULL),value0);
stats[512]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545302340864ULL),((void*)545302351104ULL),((void*)546486992896ULL),((void*)545302143232ULL));
stats[513]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302349056ULL),((void*)545302340864ULL));
stats[514]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300004864ULL),((void*)545302349056ULL),((void*)545302142976ULL));
stats[515]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000514;}
stats[516]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000515;}
{struct Submit submit={5,6000,0,3,0,0,18446743524327648256ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000515;stats[0]++;stats[1]+=3;}
stats[517]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300007168ULL,6144UL))return 2000516;
stats[518]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302328576ULL),((void*)545300007168ULL),((void*)545302142976ULL),((void*)548111745024ULL));
stats[519]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302142976ULL),((void*)545302328576ULL));
stats[520]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545302747392ULL),((void*)545302334720ULL),((void*)545302328576ULL),((void*)545302142976ULL),((void*)545302318080ULL));
stats[521]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302753536ULL),((void*)545302747392ULL));
stats[522]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302328576ULL),((void*)545302747392ULL),((void*)545302753536ULL),((void*)545302315008ULL));
stats[523]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302328576ULL),((void*)545302142976ULL));
stats[524]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000523;}
stats[525]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000524;}
{struct Submit submit={5,6000,0,3,0,0,18446743524327650304ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000524;stats[0]++;stats[1]+=3;}
stats[526]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,49152UL))return 2000525;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),49152UL);
stats[527]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545302328576ULL),((void*)545301075712ULL),((void*)545302142976ULL),((void*)548214198272ULL));
stats[528]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545302763264ULL),((void*)545302328576ULL));
stats[529]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545302787840ULL),((void*)545302328576ULL));
stats[530]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545302328576ULL),((void*)545302763264ULL),((void*)545302787840ULL),((void*)545302720768ULL));
stats[531]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545302353152ULL),((void*)545302328576ULL));
stats[532]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545302369536ULL),((void*)545302328576ULL));
stats[533]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302328576ULL),((void*)545302353152ULL));
stats[534]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302311936ULL),((void*)545302369536ULL));
stats[535]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302328576ULL),((void*)545302753536ULL));
stats[536]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300009216ULL),((void*)545302311936ULL),((void*)545302753792ULL));
stats[537]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000536;}
stats[538]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000537;}
stats[539]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000538;}
{struct Submit submit={5,6000,0,3,0,0,18446743524327652352ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000538;stats[0]++;stats[1]+=3;}
stats[540]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300009216ULL)[r];unsigned b=((const unsigned*)545300009216ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000539;}
{struct Submit submit={5,6000,0,3,0,0,18446743525098816512ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000539;stats[0]++;stats[1]+=3;}
stats[541]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300011520ULL,6144UL))return 2000540;
stats[542]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300017664ULL,6144UL))return 2000541;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301073920ULL),((void*)545300017664ULL),6144UL);
stats[543]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302311936ULL),((void*)545300011520ULL),((void*)545302753536ULL),((void*)548112809984ULL));
stats[544]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302328576ULL),((void*)545301073920ULL),((void*)545302753792ULL),((void*)548111753216ULL));
stats[545]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545302142976ULL),((void*)545302311936ULL),((void*)545302328576ULL));
stats[546]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545302334720ULL),((void*)545302747392ULL),((void*)545302311936ULL),((void*)545302328576ULL),((void*)545302142976ULL),((void*)545302321152ULL));
stats[547]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545302328576ULL),((void*)545302334720ULL));
stats[548]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302328576ULL),((void*)545302142976ULL));
stats[549]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000548;}
stats[550]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000549;}
{struct Submit submit={5,6000,0,3,0,0,18446743525098818560ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000549;stats[0]++;stats[1]+=3;}
stats[551]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,1024UL))return 2000550;
stats[552]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545302720768ULL),((void*)545300006656ULL),((void*)545302142976ULL),((void*)548111740928ULL));
stats[553]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545302721792ULL),((void*)545302720768ULL),((void*)545302723840ULL));
stats[554]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545300004864ULL),((void*)545302721792ULL),((void*)545302142976ULL));
stats[555]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000554;}
stats[556]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000555;}
{struct Submit submit={5,6000,0,3,0,0,18446743525098820608ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000555;stats[0]++;stats[1]+=3;}
stats[557]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300005632ULL,6144UL))return 2000556;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301074688ULL),((void*)545300005632ULL),6144UL);
stats[558]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302328576ULL),((void*)545301074688ULL),((void*)545302142976ULL),((void*)548111732736ULL));
stats[559]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302142976ULL),((void*)545302328576ULL));
stats[560]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545302747392ULL),((void*)545302334720ULL),((void*)545302328576ULL),((void*)545302142976ULL),((void*)545302325504ULL),((void*)545302325248ULL));
stats[561]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302753536ULL),((void*)545302747392ULL));
stats[562]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545302753792ULL),value0);
stats[563]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545302142976ULL));
stats[564]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302311936ULL),((void*)545302747392ULL),((void*)545302753536ULL),((void*)545302294272ULL));
stats[565]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302311936ULL),((void*)545302143232ULL));
stats[566]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000565;}
stats[567]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000566;}
{struct Submit submit={5,6000,0,3,0,0,18446743525098822656ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000566;stats[0]++;stats[1]+=3;}
stats[568]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,20480UL))return 2000567;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),20480UL);
stats[569]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547788808192ULL)(((void*)545302311936ULL),((void*)545301075712ULL),((void*)545302143232ULL),((void*)548223406080ULL));
stats[570]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547788804096ULL)(((void*)545302753536ULL),((void*)545302311936ULL));
stats[571]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547788800000ULL)(((void*)545302143232ULL),((void*)545302311936ULL));
stats[572]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547788795904ULL)(((void*)545302294272ULL),((void*)545302311936ULL));
stats[573]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547788791808ULL)(((void*)545302332416ULL),((void*)545302311936ULL),((void*)545302753536ULL),((void*)545302306560ULL),((void*)545546043392ULL),value0);
stats[574]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))547788787712ULL)(((void*)545997291520ULL),((void*)545302311936ULL),((void*)545302143232ULL),((void*)545302307584ULL),((void*)545546043392ULL),((void*)545302294272ULL),value0);
stats[575]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547788783616ULL)(((void*)545302311936ULL),((void*)545302332416ULL),((void*)545997291520ULL),((void*)545302753792ULL));
stats[576]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302328320ULL),((void*)545302311936ULL));
stats[577]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302328320ULL),((void*)545302143232ULL));
stats[578]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000577;}
stats[579]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000578;}
{struct Submit submit={5,6000,0,3,0,0,18446743525098824704ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000578;stats[0]++;stats[1]+=3;}
stats[580]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300009216ULL,6144UL))return 2000579;
stats[581]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302311936ULL),((void*)545300009216ULL),((void*)545302143232ULL),((void*)548074041344ULL));
stats[582]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302143232ULL),((void*)545302311936ULL));
stats[583]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545302318080ULL),((void*)545302747392ULL),((void*)545302311936ULL),((void*)545302143232ULL),((void*)545302300416ULL));
stats[584]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302143232ULL),((void*)545302318080ULL));
stats[585]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302311936ULL),((void*)545302318080ULL),((void*)545302143232ULL),((void*)545302297344ULL));
stats[586]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302311936ULL),((void*)545302143232ULL));
stats[587]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000586;}
stats[588]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000587;}
{struct Submit submit={5,6000,0,3,0,0,18446743525098826752ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000587;stats[0]++;stats[1]+=3;}
stats[589]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,49152UL))return 2000588;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),49152UL);
stats[590]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545302324224ULL),((void*)545301075712ULL),((void*)545302143232ULL),((void*)548212785152ULL));
stats[591]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545302763264ULL),((void*)545302324224ULL));
stats[592]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545302787840ULL),((void*)545302324224ULL));
stats[593]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545302324224ULL),((void*)545302763264ULL),((void*)545302787840ULL),((void*)545302142976ULL));
stats[594]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545302348800ULL),((void*)545302324224ULL));
stats[595]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545302294272ULL),((void*)545302324224ULL));
stats[596]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302324224ULL),((void*)545302348800ULL));
stats[597]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302340608ULL),((void*)545302294272ULL));
stats[598]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302324224ULL),((void*)545302142976ULL));
stats[599]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300009216ULL),((void*)545302340608ULL),((void*)545302143232ULL));
stats[600]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000599;}
stats[601]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000600;}
stats[602]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000601;}
{struct Submit submit={5,6000,0,3,0,0,18446743525098828800ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000601;stats[0]++;stats[1]+=3;}
stats[603]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300009216ULL)[r];unsigned b=((const unsigned*)545300009216ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000602;}
{struct Submit submit={5,6000,0,3,0,0,18446743525098830848ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000602;stats[0]++;stats[1]+=3;}
stats[604]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300011520ULL,6144UL))return 2000603;
stats[605]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300017664ULL,6144UL))return 2000604;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301073920ULL),((void*)545300017664ULL),6144UL);
stats[606]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302311936ULL),((void*)545300011520ULL),((void*)545302142976ULL),((void*)548111724544ULL));
stats[607]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747392ULL),((void*)545301073920ULL),((void*)545302143232ULL),((void*)548074049536ULL));
stats[608]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545302753536ULL),((void*)545302311936ULL),((void*)545302747392ULL));
stats[609]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545302294272ULL),((void*)545302318080ULL),((void*)545302311936ULL),((void*)545302747392ULL),((void*)545302753536ULL),((void*)545302303488ULL));
stats[610]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545302747392ULL),((void*)545302294272ULL));
stats[611]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302747392ULL),((void*)545302142976ULL));
stats[612]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000611;}
stats[613]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000612;}
{struct Submit submit={5,6000,0,3,0,0,18446743525098832896ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000612;stats[0]++;stats[1]+=3;}
stats[614]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,1024UL))return 2000613;
stats[615]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545302720768ULL),((void*)545300006656ULL),((void*)545302142976ULL),((void*)548072067072ULL));
stats[616]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545302721792ULL),((void*)545302720768ULL),((void*)545302724864ULL));
stats[617]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545300004864ULL),((void*)545302721792ULL),((void*)545302142976ULL));
stats[618]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000617;}
stats[619]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000618;}
{struct Submit submit={5,6000,0,3,0,0,18446743525098834944ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000618;stats[0]++;stats[1]+=3;}
stats[620]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300005632ULL,6144UL))return 2000619;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301074688ULL),((void*)545300005632ULL),6144UL);
stats[621]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747392ULL),((void*)545301074688ULL),((void*)545302142976ULL),((void*)548072460288ULL));
stats[622]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302753536ULL),((void*)545302747392ULL));
stats[623]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545302300416ULL),((void*)545302294272ULL),((void*)545302747392ULL),((void*)545302753536ULL),((void*)545302308864ULL),((void*)545302308608ULL));
stats[624]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302142976ULL),((void*)545302300416ULL));
stats[625]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545302143232ULL),value0);
stats[626]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545302720768ULL));
stats[627]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302294272ULL),((void*)545302300416ULL),((void*)545302142976ULL),((void*)545302277632ULL));
stats[628]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302294272ULL),((void*)545302142976ULL));
stats[629]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000628;}
stats[630]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000629;}
{struct Submit submit={5,6000,0,3,0,0,18446743525098836992ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000629;stats[0]++;stats[1]+=3;}
stats[631]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,10240UL))return 2000630;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),10240UL);
stats[632]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789144064ULL)(((void*)545302306560ULL),((void*)545301075712ULL),((void*)545302142976ULL),((void*)548223393792ULL));
stats[633]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789139968ULL)(((void*)545302142976ULL),((void*)545302306560ULL));
stats[634]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789135872ULL)(((void*)545302277632ULL),((void*)545302306560ULL));
stats[635]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789131776ULL)(((void*)545302277888ULL),((void*)545302306560ULL));
stats[636]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547789127680ULL)(((void*)545302316800ULL),((void*)545302306560ULL),((void*)545302142976ULL),((void*)545302289920ULL),((void*)545930379264ULL),value0);
stats[637]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))547789123584ULL)(((void*)545996767232ULL),((void*)545302306560ULL),((void*)545302277632ULL),((void*)545302290432ULL),((void*)545930379264ULL),((void*)545302277888ULL),value0);
stats[638]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545302306560ULL),((void*)545302316800ULL),((void*)545996767232ULL),((void*)545302143232ULL));
stats[639]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302314752ULL),((void*)545302306560ULL));
stats[640]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300004864ULL),((void*)545302314752ULL),((void*)545302142976ULL));
stats[641]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000640;}
stats[642]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000641;}
{struct Submit submit={5,6000,0,3,0,0,18446743525098839040ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000641;stats[0]++;stats[1]+=3;}
stats[643]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300007168ULL,6144UL))return 2000642;
stats[644]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302294272ULL),((void*)545300007168ULL),((void*)545302142976ULL),((void*)548074016768ULL));
stats[645]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302142976ULL),((void*)545302294272ULL));
stats[646]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545302747392ULL),((void*)545302300416ULL),((void*)545302294272ULL),((void*)545302142976ULL),((void*)545302283776ULL));
stats[647]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302753536ULL),((void*)545302747392ULL));
stats[648]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302294272ULL),((void*)545302747392ULL),((void*)545302753536ULL),((void*)545302280704ULL));
stats[649]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302294272ULL),((void*)545302142976ULL));
stats[650]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000649;}
stats[651]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000650;}
{struct Submit submit={5,6000,0,3,0,0,18446743525098841088ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000650;stats[0]++;stats[1]+=3;}
stats[652]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,49152UL))return 2000651;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),49152UL);
stats[653]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545302294272ULL),((void*)545301075712ULL),((void*)545302142976ULL),((void*)548113629184ULL));
stats[654]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545302343424ULL),((void*)545302294272ULL));
stats[655]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545302763264ULL),((void*)545302294272ULL));
stats[656]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545302294272ULL),((void*)545302343424ULL),((void*)545302763264ULL),((void*)545302720768ULL));
stats[657]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545302318848ULL),((void*)545302294272ULL));
stats[658]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545302277632ULL),((void*)545302294272ULL));
stats[659]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302294272ULL),((void*)545302318848ULL));
stats[660]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302310656ULL),((void*)545302277632ULL));
stats[661]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302294272ULL),((void*)545302753536ULL));
stats[662]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300009216ULL),((void*)545302310656ULL),((void*)545302753792ULL));
stats[663]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000662;}
stats[664]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000663;}
stats[665]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000664;}
{struct Submit submit={5,6000,0,3,0,0,18446743525098843136ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000664;stats[0]++;stats[1]+=3;}
stats[666]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300009216ULL)[r];unsigned b=((const unsigned*)545300009216ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000665;}
{struct Submit submit={5,6000,0,3,0,0,18446743525098845184ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000665;stats[0]++;stats[1]+=3;}
stats[667]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300011520ULL,6144UL))return 2000666;
stats[668]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300017664ULL,6144UL))return 2000667;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301073920ULL),((void*)545300017664ULL),6144UL);
stats[669]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302277632ULL),((void*)545300011520ULL),((void*)545302753536ULL),((void*)548074033152ULL));
stats[670]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302294272ULL),((void*)545301073920ULL),((void*)545302753792ULL),((void*)548074024960ULL));
stats[671]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545302142976ULL),((void*)545302277632ULL),((void*)545302294272ULL));
stats[672]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545302300416ULL),((void*)545302747392ULL),((void*)545302277632ULL),((void*)545302294272ULL),((void*)545302142976ULL),((void*)545302286848ULL));
stats[673]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545302294272ULL),((void*)545302300416ULL));
stats[674]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302294272ULL),((void*)545302142976ULL));
stats[675]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000674;}
stats[676]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000675;}
{struct Submit submit={5,6000,0,3,0,0,18446743525098847232ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000675;stats[0]++;stats[1]+=3;}
stats[677]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,1024UL))return 2000676;
stats[678]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545302720768ULL),((void*)545300006656ULL),((void*)545302142976ULL),((void*)548073615360ULL));
stats[679]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545302721792ULL),((void*)545302720768ULL),((void*)545302725888ULL));
stats[680]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545300004864ULL),((void*)545302721792ULL),((void*)545302142976ULL));
stats[681]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000680;}
stats[682]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000681;}
{struct Submit submit={5,6000,0,3,0,0,18446743525374067712ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000681;stats[0]++;stats[1]+=3;}
stats[683]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300005632ULL,6144UL))return 2000682;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301074688ULL),((void*)545300005632ULL),6144UL);
stats[684]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302294272ULL),((void*)545301074688ULL),((void*)545302142976ULL),((void*)548074008576ULL));
stats[685]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302142976ULL),((void*)545302294272ULL));
stats[686]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545302720768ULL),((void*)545302300416ULL),((void*)545302294272ULL),((void*)545302142976ULL),((void*)545302291200ULL),((void*)545302290944ULL));
stats[687]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302142976ULL),((void*)545302720768ULL));
stats[688]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545302143232ULL),value0);
stats[689]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545302747392ULL));
stats[690]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302747648ULL),((void*)545302720768ULL),((void*)545302142976ULL),((void*)545302260992ULL));
stats[691]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302747648ULL),((void*)545302753792ULL));
stats[692]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000691;}
stats[693]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000692;}
{struct Submit submit={5,6000,0,3,0,0,18446743525374069760ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000692;stats[0]++;stats[1]+=3;}
stats[694]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,10240UL))return 2000693;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),10240UL);
stats[695]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789144064ULL)(((void*)545302277632ULL),((void*)545301075712ULL),((void*)545302753792ULL),((void*)548223307776ULL));
stats[696]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789139968ULL)(((void*)545302142976ULL),((void*)545302277632ULL));
stats[697]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789135872ULL)(((void*)545302260992ULL),((void*)545302277632ULL));
stats[698]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789131776ULL)(((void*)545302261248ULL),((void*)545302277632ULL));
stats[699]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547789127680ULL)(((void*)545302287872ULL),((void*)545302277632ULL),((void*)545302142976ULL),((void*)545302273280ULL),((void*)545930379264ULL),value0);
stats[700]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))547789123584ULL)(((void*)545995194368ULL),((void*)545302277632ULL),((void*)545302260992ULL),((void*)545302273792ULL),((void*)545930379264ULL),((void*)545302261248ULL),value0);
stats[701]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545302277632ULL),((void*)545302287872ULL),((void*)545995194368ULL),((void*)545302143232ULL));
stats[702]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302285824ULL),((void*)545302277632ULL));
stats[703]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300004864ULL),((void*)545302285824ULL),((void*)545302142976ULL));
stats[704]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000703;}
stats[705]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000704;}
{struct Submit submit={5,6000,0,3,0,0,18446743525374071808ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000704;stats[0]++;stats[1]+=3;}
stats[706]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300007168ULL,6144UL))return 2000705;
stats[707]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747648ULL),((void*)545300007168ULL),((void*)545302142976ULL),((void*)548073984000ULL));
stats[708]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302753792ULL),((void*)545302747648ULL));
stats[709]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545302277632ULL),((void*)545302720768ULL),((void*)545302747648ULL),((void*)545302753792ULL),((void*)545302267136ULL));
stats[710]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302142976ULL),((void*)545302277632ULL));
stats[711]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302720768ULL),((void*)545302277632ULL),((void*)545302142976ULL),((void*)545302264064ULL));
stats[712]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302720768ULL),((void*)545302142976ULL));
stats[713]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000712;}
stats[714]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000713;}
{struct Submit submit={5,6000,0,3,0,0,18446743525374073856ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000713;stats[0]++;stats[1]+=3;}
stats[715]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,49152UL))return 2000714;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),49152UL);
stats[716]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545302283776ULL),((void*)545301075712ULL),((void*)545302142976ULL),((void*)548113580032ULL));
stats[717]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545302332928ULL),((void*)545302283776ULL));
stats[718]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545302763264ULL),((void*)545302283776ULL));
stats[719]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545302283776ULL),((void*)545302332928ULL),((void*)545302763264ULL),((void*)545302747392ULL));
stats[720]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545302308352ULL),((void*)545302283776ULL));
stats[721]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545302260992ULL),((void*)545302283776ULL));
stats[722]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302283776ULL),((void*)545302308352ULL));
stats[723]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302300160ULL),((void*)545302260992ULL));
stats[724]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302283776ULL),((void*)545302142976ULL));
stats[725]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300009216ULL),((void*)545302300160ULL),((void*)545302143232ULL));
stats[726]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000725;}
stats[727]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000726;}
stats[728]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000727;}
{struct Submit submit={5,6000,0,3,0,0,18446743525374075904ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000727;stats[0]++;stats[1]+=3;}
stats[729]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300009216ULL)[r];unsigned b=((const unsigned*)545300009216ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000728;}
{struct Submit submit={5,6000,0,3,0,0,18446743525374077952ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000728;stats[0]++;stats[1]+=3;}
stats[730]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300011520ULL,6144UL))return 2000729;
stats[731]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300017664ULL,6144UL))return 2000730;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301073920ULL),((void*)545300017664ULL),6144UL);
stats[732]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302720768ULL),((void*)545300011520ULL),((void*)545302142976ULL),((void*)548074000384ULL));
stats[733]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747392ULL),((void*)545301073920ULL),((void*)545302143232ULL),((void*)548073992192ULL));
stats[734]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545302753536ULL),((void*)545302720768ULL),((void*)545302747392ULL));
stats[735]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545302260992ULL),((void*)545302277632ULL),((void*)545302720768ULL),((void*)545302747392ULL),((void*)545302753536ULL),((void*)545302270208ULL));
stats[736]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545302720768ULL),((void*)545302260992ULL));
stats[737]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302720768ULL),((void*)545302142976ULL));
stats[738]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000737;}
stats[739]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000738;}
{struct Submit submit={5,6000,0,3,0,0,18446743525374080000ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000738;stats[0]++;stats[1]+=3;}
stats[740]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,1024UL))return 2000739;
stats[741]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545302720768ULL),((void*)545300006656ULL),((void*)545302142976ULL),((void*)548073979904ULL));
stats[742]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545302721792ULL),((void*)545302720768ULL),((void*)545302726912ULL));
stats[743]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545300004864ULL),((void*)545302721792ULL),((void*)545302142976ULL));
stats[744]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000743;}
stats[745]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000744;}
{struct Submit submit={5,6000,0,3,0,0,18446743525374082048ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000744;stats[0]++;stats[1]+=3;}
stats[746]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300005632ULL,6144UL))return 2000745;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301074688ULL),((void*)545300005632ULL),6144UL);
stats[747]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747392ULL),((void*)545301074688ULL),((void*)545302142976ULL),((void*)548073971712ULL));
stats[748]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302753536ULL),((void*)545302747392ULL));
stats[749]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545302267136ULL),((void*)545302260992ULL),((void*)545302747392ULL),((void*)545302753536ULL),((void*)545302274560ULL),((void*)545302274304ULL));
stats[750]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302142976ULL),((void*)545302267136ULL));
stats[751]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545302143232ULL),value0);
stats[752]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545302260992ULL));
stats[753]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302747392ULL),((void*)545302267136ULL),((void*)545302142976ULL),((void*)545302244352ULL));
stats[754]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302747392ULL),((void*)545302142976ULL));
stats[755]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000754;}
stats[756]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000755;}
{struct Submit submit={5,6000,0,3,0,0,18446743525374084096ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000755;stats[0]++;stats[1]+=3;}
stats[757]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,10240UL))return 2000756;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),10240UL);
stats[758]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789144064ULL)(((void*)545302273280ULL),((void*)545301075712ULL),((void*)545302142976ULL),((void*)548223295488ULL));
stats[759]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789139968ULL)(((void*)545302142976ULL),((void*)545302273280ULL));
stats[760]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789135872ULL)(((void*)545302244352ULL),((void*)545302273280ULL));
stats[761]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789131776ULL)(((void*)545302244608ULL),((void*)545302273280ULL));
stats[762]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547789127680ULL)(((void*)545302283520ULL),((void*)545302273280ULL),((void*)545302142976ULL),((void*)545302256640ULL),((void*)545930379264ULL),value0);
stats[763]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))547789123584ULL)(((void*)545994670080ULL),((void*)545302273280ULL),((void*)545302244352ULL),((void*)545302257152ULL),((void*)545930379264ULL),((void*)545302244608ULL),value0);
stats[764]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545302273280ULL),((void*)545302283520ULL),((void*)545994670080ULL),((void*)545302143232ULL));
stats[765]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302281472ULL),((void*)545302273280ULL));
stats[766]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300004864ULL),((void*)545302281472ULL),((void*)545302142976ULL));
stats[767]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000766;}
stats[768]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000767;}
{struct Submit submit={5,6000,0,3,0,0,18446743525374086144ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000767;stats[0]++;stats[1]+=3;}
stats[769]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300007168ULL,6144UL))return 2000768;
stats[770]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747392ULL),((void*)545300007168ULL),((void*)545302142976ULL),((void*)548073947136ULL));
stats[771]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302753536ULL),((void*)545302747392ULL));
stats[772]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545302720768ULL),((void*)545302267136ULL),((void*)545302747392ULL),((void*)545302753536ULL),((void*)545302250496ULL));
stats[773]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302142976ULL),((void*)545302720768ULL));
stats[774]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302747392ULL),((void*)545302720768ULL),((void*)545302142976ULL),((void*)545302247424ULL));
stats[775]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302747392ULL),((void*)545302753536ULL));
stats[776]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000775;}
stats[777]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000776;}
{struct Submit submit={5,6000,0,3,0,0,18446743525374088192ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000776;stats[0]++;stats[1]+=3;}
stats[778]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,49152UL))return 2000777;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),49152UL);
stats[779]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545302261248ULL),((void*)545301075712ULL),((void*)545302753536ULL),((void*)548113530880ULL));
stats[780]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545302310400ULL),((void*)545302261248ULL));
stats[781]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545302334976ULL),((void*)545302261248ULL));
stats[782]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545302261248ULL),((void*)545302310400ULL),((void*)545302334976ULL),((void*)545302260992ULL));
stats[783]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545302285824ULL),((void*)545302261248ULL));
stats[784]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545302244352ULL),((void*)545302261248ULL));
stats[785]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302260992ULL),((void*)545302285824ULL));
stats[786]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302277376ULL),((void*)545302244352ULL));
stats[787]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302260992ULL),((void*)545302142976ULL));
stats[788]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300009216ULL),((void*)545302277376ULL),((void*)545302143232ULL));
stats[789]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000788;}
stats[790]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000789;}
stats[791]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000790;}
{struct Submit submit={5,6000,0,3,0,0,18446743525374090240ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000790;stats[0]++;stats[1]+=3;}
stats[792]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300009216ULL)[r];unsigned b=((const unsigned*)545300009216ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000791;}
{struct Submit submit={5,6000,0,3,0,0,18446743525374092288ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000791;stats[0]++;stats[1]+=3;}
stats[793]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300011520ULL,6144UL))return 2000792;
stats[794]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300017664ULL,6144UL))return 2000793;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301073920ULL),((void*)545300017664ULL),6144UL);
stats[795]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747392ULL),((void*)545300011520ULL),((void*)545302142976ULL),((void*)548073963520ULL));
stats[796]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302244352ULL),((void*)545301073920ULL),((void*)545302143232ULL),((void*)548073955328ULL));
stats[797]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545302753536ULL),((void*)545302747392ULL),((void*)545302244352ULL));
stats[798]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545302260992ULL),((void*)545302720768ULL),((void*)545302747392ULL),((void*)545302244352ULL),((void*)545302753536ULL),((void*)545302253568ULL));
stats[799]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545302747392ULL),((void*)545302260992ULL));
stats[800]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302747392ULL),((void*)545302142976ULL));
stats[801]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000800;}
stats[802]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000801;}
{struct Submit submit={5,6000,0,3,0,0,18446743525374094336ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000801;stats[0]++;stats[1]+=3;}
stats[803]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,1024UL))return 2000802;
stats[804]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545302747392ULL),((void*)545300006656ULL),((void*)545302142976ULL),((void*)548073943040ULL));
stats[805]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545302748416ULL),((void*)545302747392ULL),((void*)545302727936ULL));
stats[806]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545300004864ULL),((void*)545302748416ULL),((void*)545302142976ULL));
stats[807]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000806;}
stats[808]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000807;}
{struct Submit submit={5,6000,0,3,0,0,18446743525374096384ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000807;stats[0]++;stats[1]+=3;}
stats[809]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300005632ULL,6144UL))return 2000808;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301074688ULL),((void*)545300005632ULL),6144UL);
stats[810]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747392ULL),((void*)545301074688ULL),((void*)545302142976ULL),((void*)548073934848ULL));
stats[811]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302753536ULL),((void*)545302747392ULL));
stats[812]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545302720768ULL),((void*)545302260992ULL),((void*)545302747392ULL),((void*)545302753536ULL),((void*)545302257920ULL),((void*)545302257664ULL));
stats[813]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302142976ULL),((void*)545302720768ULL));
stats[814]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545302143232ULL),value0);
stats[815]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545302726912ULL));
stats[816]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302747392ULL),((void*)545302720768ULL),((void*)545302142976ULL),((void*)545302227712ULL));
stats[817]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302747392ULL),((void*)545302142976ULL));
stats[818]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000817;}
stats[819]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000818;}
{struct Submit submit={5,6000,0,3,0,0,18446743525374098432ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000818;stats[0]++;stats[1]+=3;}
stats[820]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,10240UL))return 2000819;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),10240UL);
stats[821]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789144064ULL)(((void*)545302244352ULL),((void*)545301075712ULL),((void*)545302142976ULL),((void*)548223283200ULL));
stats[822]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789139968ULL)(((void*)545302142976ULL),((void*)545302244352ULL));
stats[823]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789135872ULL)(((void*)545302727168ULL),((void*)545302244352ULL));
stats[824]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789131776ULL)(((void*)545302727424ULL),((void*)545302244352ULL));
stats[825]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547789127680ULL)(((void*)545302254592ULL),((void*)545302244352ULL),((void*)545302142976ULL),((void*)545302240000ULL),((void*)545930379264ULL),value0);
stats[826]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))547789123584ULL)(((void*)545994145792ULL),((void*)545302244352ULL),((void*)545302727168ULL),((void*)545302240512ULL),((void*)545930379264ULL),((void*)545302727424ULL),value0);
stats[827]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545302244352ULL),((void*)545302254592ULL),((void*)545994145792ULL),((void*)545302143232ULL));
stats[828]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302252544ULL),((void*)545302244352ULL));
stats[829]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300004864ULL),((void*)545302252544ULL),((void*)545302142976ULL));
stats[830]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000829;}
stats[831]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000830;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739613696ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000830;stats[0]++;stats[1]+=3;}
stats[832]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300007168ULL,6144UL))return 2000831;
stats[833]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747392ULL),((void*)545300007168ULL),((void*)545302142976ULL),((void*)548073910272ULL));
stats[834]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302753536ULL),((void*)545302747392ULL));
stats[835]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545302244352ULL),((void*)545302720768ULL),((void*)545302747392ULL),((void*)545302753536ULL),((void*)545302233856ULL));
stats[836]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302142976ULL),((void*)545302244352ULL));
stats[837]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302720768ULL),((void*)545302244352ULL),((void*)545302142976ULL),((void*)545302230784ULL));
stats[838]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302720768ULL),((void*)545302142976ULL));
stats[839]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000838;}
stats[840]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000839;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739615744ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000839;stats[0]++;stats[1]+=3;}
stats[841]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,49152UL))return 2000840;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),49152UL);
stats[842]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545302250496ULL),((void*)545301075712ULL),((void*)545302142976ULL),((void*)548113481728ULL));
stats[843]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545302299648ULL),((void*)545302250496ULL));
stats[844]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545302324224ULL),((void*)545302250496ULL));
stats[845]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545302348800ULL),((void*)545302299648ULL),((void*)545302324224ULL),((void*)545302726912ULL));
stats[846]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545302250496ULL),((void*)545302348800ULL));
stats[847]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545302720768ULL),((void*)545302348800ULL));
stats[848]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302266880ULL),((void*)545302250496ULL));
stats[849]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302227712ULL),((void*)545302720768ULL));
stats[850]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302266880ULL),((void*)545302142976ULL));
stats[851]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300009216ULL),((void*)545302227712ULL),((void*)545302143232ULL));
stats[852]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000851;}
stats[853]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000852;}
stats[854]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000853;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739617792ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000853;stats[0]++;stats[1]+=3;}
stats[855]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300009216ULL)[r];unsigned b=((const unsigned*)545300009216ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000854;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739619840ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000854;stats[0]++;stats[1]+=3;}
stats[856]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300011520ULL,6144UL))return 2000855;
stats[857]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300017664ULL,6144UL))return 2000856;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301073920ULL),((void*)545300017664ULL),6144UL);
stats[858]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747392ULL),((void*)545300011520ULL),((void*)545302142976ULL),((void*)548073926656ULL));
stats[859]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302720768ULL),((void*)545301073920ULL),((void*)545302143232ULL),((void*)548073918464ULL));
stats[860]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545302753536ULL),((void*)545302747392ULL),((void*)545302720768ULL));
stats[861]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545302227712ULL),((void*)545302244352ULL),((void*)545302747392ULL),((void*)545302720768ULL),((void*)545302753536ULL),((void*)545302236928ULL));
stats[862]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545302747392ULL),((void*)545302227712ULL));
stats[863]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302747392ULL),((void*)545302142976ULL));
stats[864]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000863;}
stats[865]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000864;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739621888ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000864;stats[0]++;stats[1]+=3;}
stats[866]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,1024UL))return 2000865;
stats[867]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545302747392ULL),((void*)545300006656ULL),((void*)545302142976ULL),((void*)548073906176ULL));
stats[868]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545302748416ULL),((void*)545302747392ULL),((void*)545302728960ULL));
stats[869]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545300004864ULL),((void*)545302748416ULL),((void*)545302142976ULL));
stats[870]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000869;}
stats[871]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000870;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739623936ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000870;stats[0]++;stats[1]+=3;}
stats[872]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300005632ULL,6144UL))return 2000871;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301074688ULL),((void*)545300005632ULL),6144UL);
stats[873]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747392ULL),((void*)545301074688ULL),((void*)545302142976ULL),((void*)548073897984ULL));
stats[874]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302753536ULL),((void*)545302747392ULL));
stats[875]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545302233856ULL),((void*)545302227712ULL),((void*)545302747392ULL),((void*)545302753536ULL),((void*)545302241280ULL),((void*)545302241024ULL));
stats[876]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302142976ULL),((void*)545302233856ULL));
stats[877]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545302143232ULL),value0);
stats[878]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545302227712ULL));
stats[879]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302747392ULL),((void*)545302233856ULL),((void*)545302142976ULL),((void*)545302210048ULL));
stats[880]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302747392ULL),((void*)545302142976ULL));
stats[881]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000880;}
stats[882]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000881;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739625984ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000881;stats[0]++;stats[1]+=3;}
stats[883]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,20480UL))return 2000882;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),20480UL);
stats[884]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547788808192ULL)(((void*)545302240000ULL),((void*)545301075712ULL),((void*)545302142976ULL),((void*)548214177792ULL));
stats[885]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547788804096ULL)(((void*)545302142976ULL),((void*)545302240000ULL));
stats[886]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547788800000ULL)(((void*)545302210048ULL),((void*)545302240000ULL));
stats[887]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547788795904ULL)(((void*)545302210304ULL),((void*)545302240000ULL));
stats[888]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547788791808ULL)(((void*)545302260480ULL),((void*)545302240000ULL),((void*)545302142976ULL),((void*)545302222336ULL),((void*)545546043392ULL),value0);
stats[889]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))547788787712ULL)(((void*)545966555136ULL),((void*)545302240000ULL),((void*)545302210048ULL),((void*)545302223360ULL),((void*)545546043392ULL),((void*)545302210304ULL),value0);
stats[890]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547788783616ULL)(((void*)545302240000ULL),((void*)545302260480ULL),((void*)545966555136ULL),((void*)545302143232ULL));
stats[891]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302256384ULL),((void*)545302240000ULL));
stats[892]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302256384ULL),((void*)545302142976ULL));
stats[893]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000892;}
stats[894]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000893;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739628032ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000893;stats[0]++;stats[1]+=3;}
stats[895]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300009216ULL,6144UL))return 2000894;
stats[896]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747392ULL),((void*)545300009216ULL),((void*)545302142976ULL),((void*)548073873408ULL));
stats[897]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302753536ULL),((void*)545302747392ULL));
stats[898]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545302720768ULL),((void*)545302233856ULL),((void*)545302747392ULL),((void*)545302753536ULL),((void*)545302216192ULL));
stats[899]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302142976ULL),((void*)545302720768ULL));
stats[900]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302747392ULL),((void*)545302720768ULL),((void*)545302142976ULL),((void*)545302213120ULL));
stats[901]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302747392ULL),((void*)545302753536ULL));
stats[902]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000901;}
stats[903]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000902;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739630080ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000902;stats[0]++;stats[1]+=3;}
stats[904]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,49152UL))return 2000903;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),49152UL);
stats[905]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545302227968ULL),((void*)545301075712ULL),((void*)545302753536ULL),((void*)548113432576ULL));
stats[906]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545302277120ULL),((void*)545302227968ULL));
stats[907]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545302301696ULL),((void*)545302227968ULL));
stats[908]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545302227968ULL),((void*)545302277120ULL),((void*)545302301696ULL),((void*)545302227712ULL));
stats[909]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545302252544ULL),((void*)545302227968ULL));
stats[910]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545302210048ULL),((void*)545302227968ULL));
stats[911]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302227712ULL),((void*)545302252544ULL));
stats[912]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302244096ULL),((void*)545302210048ULL));
stats[913]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302227712ULL),((void*)545302142976ULL));
stats[914]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300009216ULL),((void*)545302244096ULL),((void*)545302143232ULL));
stats[915]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000914;}
stats[916]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000915;}
stats[917]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000916;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739632128ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000916;stats[0]++;stats[1]+=3;}
stats[918]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300009216ULL)[r];unsigned b=((const unsigned*)545300009216ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000917;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739634176ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000917;stats[0]++;stats[1]+=3;}
stats[919]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300011520ULL,6144UL))return 2000918;
stats[920]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300017664ULL,6144UL))return 2000919;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301073920ULL),((void*)545300017664ULL),6144UL);
stats[921]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747392ULL),((void*)545300011520ULL),((void*)545302142976ULL),((void*)548073889792ULL));
stats[922]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302210048ULL),((void*)545301073920ULL),((void*)545302143232ULL),((void*)548073881600ULL));
stats[923]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545302753536ULL),((void*)545302747392ULL),((void*)545302210048ULL));
stats[924]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545302227712ULL),((void*)545302720768ULL),((void*)545302747392ULL),((void*)545302210048ULL),((void*)545302753536ULL),((void*)545302219264ULL));
stats[925]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545302747392ULL),((void*)545302227712ULL));
stats[926]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302747392ULL),((void*)545302142976ULL));
stats[927]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000926;}
stats[928]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000927;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739636224ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000927;stats[0]++;stats[1]+=3;}
stats[929]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,1024UL))return 2000928;
stats[930]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545302747392ULL),((void*)545300006656ULL),((void*)545302142976ULL),((void*)548073869312ULL));
stats[931]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545302748416ULL),((void*)545302747392ULL),((void*)545302729984ULL));
stats[932]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545300004864ULL),((void*)545302748416ULL),((void*)545302142976ULL));
stats[933]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000932;}
stats[934]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000933;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739638272ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000933;stats[0]++;stats[1]+=3;}
stats[935]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300005632ULL,6144UL))return 2000934;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301074688ULL),((void*)545300005632ULL),6144UL);
stats[936]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747392ULL),((void*)545301074688ULL),((void*)545302142976ULL),((void*)548073861120ULL));
stats[937]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302753536ULL),((void*)545302747392ULL));
stats[938]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545302720768ULL),((void*)545302227712ULL),((void*)545302747392ULL),((void*)545302753536ULL),((void*)545302224640ULL),((void*)545302224384ULL));
stats[939]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302142976ULL),((void*)545302720768ULL));
stats[940]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545302143232ULL),value0);
stats[941]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545302726912ULL));
stats[942]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302747392ULL),((void*)545302720768ULL),((void*)545302142976ULL),((void*)545302193408ULL));
stats[943]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302747392ULL),((void*)545302142976ULL));
stats[944]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000943;}
stats[945]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000944;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739640320ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000944;stats[0]++;stats[1]+=3;}
stats[946]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,10240UL))return 2000945;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),10240UL);
stats[947]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789144064ULL)(((void*)545302210048ULL),((void*)545301075712ULL),((void*)545302142976ULL),((void*)548214165504ULL));
stats[948]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789139968ULL)(((void*)545302142976ULL),((void*)545302210048ULL));
stats[949]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789135872ULL)(((void*)545302193408ULL),((void*)545302210048ULL));
stats[950]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789131776ULL)(((void*)545302193664ULL),((void*)545302210048ULL));
stats[951]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547789127680ULL)(((void*)545302220288ULL),((void*)545302210048ULL),((void*)545302142976ULL),((void*)545302205696ULL),((void*)545930379264ULL),value0);
stats[952]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))547789123584ULL)(((void*)545966030848ULL),((void*)545302210048ULL),((void*)545302193408ULL),((void*)545302206208ULL),((void*)545930379264ULL),((void*)545302193664ULL),value0);
stats[953]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545302210048ULL),((void*)545302220288ULL),((void*)545966030848ULL),((void*)545302143232ULL));
stats[954]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302218240ULL),((void*)545302210048ULL));
stats[955]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300004864ULL),((void*)545302218240ULL),((void*)545302142976ULL));
stats[956]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000955;}
stats[957]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000956;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739642368ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000956;stats[0]++;stats[1]+=3;}
stats[958]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300007168ULL,6144UL))return 2000957;
stats[959]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747392ULL),((void*)545300007168ULL),((void*)545302142976ULL),((void*)548073836544ULL));
stats[960]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302753536ULL),((void*)545302747392ULL));
stats[961]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545302210048ULL),((void*)545302720768ULL),((void*)545302747392ULL),((void*)545302753536ULL),((void*)545302199552ULL));
stats[962]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302142976ULL),((void*)545302210048ULL));
stats[963]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302720768ULL),((void*)545302210048ULL),((void*)545302142976ULL),((void*)545302196480ULL));
stats[964]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302720768ULL),((void*)545302142976ULL));
stats[965]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000964;}
stats[966]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000965;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739644416ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000965;stats[0]++;stats[1]+=3;}
stats[967]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,49152UL))return 2000966;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),49152UL);
stats[968]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545302216192ULL),((void*)545301075712ULL),((void*)545302142976ULL),((void*)548113383424ULL));
stats[969]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545302265344ULL),((void*)545302216192ULL));
stats[970]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545302289920ULL),((void*)545302216192ULL));
stats[971]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545302216192ULL),((void*)545302265344ULL),((void*)545302289920ULL),((void*)545302726912ULL));
stats[972]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545302240768ULL),((void*)545302216192ULL));
stats[973]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545302193408ULL),((void*)545302216192ULL));
stats[974]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302216192ULL),((void*)545302240768ULL));
stats[975]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302720768ULL),((void*)545302193408ULL));
stats[976]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302216192ULL),((void*)545302142976ULL));
stats[977]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300009216ULL),((void*)545302720768ULL),((void*)545302143232ULL));
stats[978]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000977;}
stats[979]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000978;}
stats[980]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000979;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343686656ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000979;stats[0]++;stats[1]+=3;}
stats[981]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300009216ULL)[r];unsigned b=((const unsigned*)545300009216ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000980;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343688704ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000980;stats[0]++;stats[1]+=3;}
stats[982]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300011520ULL,6144UL))return 2000981;
stats[983]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300017664ULL,6144UL))return 2000982;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301073920ULL),((void*)545300017664ULL),6144UL);
stats[984]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747392ULL),((void*)545300011520ULL),((void*)545302142976ULL),((void*)548073852928ULL));
stats[985]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302193408ULL),((void*)545301073920ULL),((void*)545302143232ULL),((void*)548073844736ULL));
stats[986]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545302753536ULL),((void*)545302747392ULL),((void*)545302193408ULL));
stats[987]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545302720768ULL),((void*)545302210048ULL),((void*)545302747392ULL),((void*)545302193408ULL),((void*)545302753536ULL),((void*)545302202624ULL));
stats[988]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545302747392ULL),((void*)545302720768ULL));
stats[989]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302747392ULL),((void*)545302142976ULL));
stats[990]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000989;}
stats[991]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000990;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343690752ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000990;stats[0]++;stats[1]+=3;}
stats[992]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,1024UL))return 2000991;
stats[993]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545302726912ULL),((void*)545300006656ULL),((void*)545302142976ULL),((void*)548073832448ULL));
stats[994]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545302727936ULL),((void*)545302726912ULL),((void*)545302731008ULL));
stats[995]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545300004864ULL),((void*)545302727936ULL),((void*)545302142976ULL));
stats[996]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000995;}
stats[997]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000996;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343692800ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000996;stats[0]++;stats[1]+=3;}
stats[998]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300005632ULL,6144UL))return 2000997;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301074688ULL),((void*)545300005632ULL),6144UL);
stats[999]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747392ULL),((void*)545301074688ULL),((void*)545302142976ULL),((void*)548073824256ULL));
stats[1000]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302753536ULL),((void*)545302747392ULL));
stats[1001]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545302193408ULL),((void*)545302720768ULL),((void*)545302747392ULL),((void*)545302753536ULL),((void*)545302206976ULL),((void*)545302206720ULL));
stats[1002]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302142976ULL),((void*)545302193408ULL));
stats[1003]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545302143232ULL),value0);
stats[1004]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545302747392ULL));
stats[1005]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302747648ULL),((void*)545302193408ULL),((void*)545302142976ULL),((void*)545302176768ULL));
stats[1006]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302747648ULL),((void*)545302753792ULL));
stats[1007]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001006;}
stats[1008]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001007;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343694848ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001007;stats[0]++;stats[1]+=3;}
stats[1009]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,10240UL))return 2001008;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),10240UL);
stats[1010]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789144064ULL)(((void*)545302720768ULL),((void*)545301075712ULL),((void*)545302753792ULL),((void*)548213100544ULL));
stats[1011]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789139968ULL)(((void*)545302142976ULL),((void*)545302720768ULL));
stats[1012]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789135872ULL)(((void*)545302731008ULL),((void*)545302720768ULL));
stats[1013]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789131776ULL)(((void*)545302731264ULL),((void*)545302720768ULL));
stats[1014]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547789127680ULL)(((void*)545302199552ULL),((void*)545302720768ULL),((void*)545302142976ULL),((void*)545302189056ULL),((void*)545930379264ULL),value0);
stats[1015]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))547789123584ULL)(((void*)545965506560ULL),((void*)545302720768ULL),((void*)545302731008ULL),((void*)545302189568ULL),((void*)545930379264ULL),((void*)545302731264ULL),value0);
stats[1016]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545302720768ULL),((void*)545302199552ULL),((void*)545965506560ULL),((void*)545302143232ULL));
stats[1017]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302199552ULL),((void*)545302720768ULL));
stats[1018]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300004864ULL),((void*)545302199552ULL),((void*)545302142976ULL));
stats[1019]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001018;}
stats[1020]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001019;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343696896ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001019;stats[0]++;stats[1]+=3;}
stats[1021]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300007168ULL,6144UL))return 2001020;
stats[1022]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747648ULL),((void*)545300007168ULL),((void*)545302142976ULL),((void*)548073799680ULL));
stats[1023]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302753792ULL),((void*)545302747648ULL));
stats[1024]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545302720768ULL),((void*)545302193408ULL),((void*)545302747648ULL),((void*)545302753792ULL),((void*)545302182912ULL));
stats[1025]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302142976ULL),((void*)545302720768ULL));
stats[1026]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302747648ULL),((void*)545302720768ULL),((void*)545302142976ULL),((void*)545302179840ULL));
stats[1027]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302747648ULL),((void*)545302753792ULL));
stats[1028]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001027;}
stats[1029]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001028;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343698944ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001028;stats[0]++;stats[1]+=3;}
stats[1030]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,49152UL))return 2001029;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),49152UL);
stats[1031]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545302193408ULL),((void*)545301075712ULL),((void*)545302753792ULL),((void*)548113334272ULL));
stats[1032]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545302242560ULL),((void*)545302193408ULL));
stats[1033]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545302267136ULL),((void*)545302193408ULL));
stats[1034]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545302193408ULL),((void*)545302242560ULL),((void*)545302267136ULL),((void*)545302747392ULL));
stats[1035]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545302217984ULL),((void*)545302193408ULL));
stats[1036]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545302176768ULL),((void*)545302193408ULL));
stats[1037]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302193408ULL),((void*)545302217984ULL));
stats[1038]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302209792ULL),((void*)545302176768ULL));
stats[1039]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302193408ULL),((void*)545302142976ULL));
stats[1040]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300009216ULL),((void*)545302209792ULL),((void*)545302143232ULL));
stats[1041]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001040;}
stats[1042]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001041;}
stats[1043]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001042;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343700992ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001042;stats[0]++;stats[1]+=3;}
stats[1044]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300009216ULL)[r];unsigned b=((const unsigned*)545300009216ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001043;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343703040ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001043;stats[0]++;stats[1]+=3;}
stats[1045]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300011520ULL,6144UL))return 2001044;
stats[1046]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300017664ULL,6144UL))return 2001045;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301073920ULL),((void*)545300017664ULL),6144UL);
stats[1047]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747392ULL),((void*)545300011520ULL),((void*)545302142976ULL),((void*)548073816064ULL));
stats[1048]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302176768ULL),((void*)545301073920ULL),((void*)545302143232ULL),((void*)548073807872ULL));
stats[1049]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545302753536ULL),((void*)545302747392ULL),((void*)545302176768ULL));
stats[1050]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545302193408ULL),((void*)545302720768ULL),((void*)545302747392ULL),((void*)545302176768ULL),((void*)545302753536ULL),((void*)545302185984ULL));
stats[1051]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545302747392ULL),((void*)545302193408ULL));
stats[1052]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302747392ULL),((void*)545302142976ULL));
stats[1053]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001052;}
stats[1054]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001053;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343705088ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001053;stats[0]++;stats[1]+=3;}
stats[1055]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,1024UL))return 2001054;
stats[1056]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545302747392ULL),((void*)545300006656ULL),((void*)545302142976ULL),((void*)548073795584ULL));
stats[1057]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545302748416ULL),((void*)545302747392ULL),((void*)545302732032ULL));
stats[1058]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545300004864ULL),((void*)545302748416ULL),((void*)545302142976ULL));
stats[1059]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001058;}
stats[1060]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001059;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343707136ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001059;stats[0]++;stats[1]+=3;}
stats[1061]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300005632ULL,6144UL))return 2001060;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301074688ULL),((void*)545300005632ULL),6144UL);
stats[1062]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747392ULL),((void*)545301074688ULL),((void*)545302142976ULL),((void*)548073787392ULL));
stats[1063]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302753536ULL),((void*)545302747392ULL));
stats[1064]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545302720768ULL),((void*)545302193408ULL),((void*)545302747392ULL),((void*)545302753536ULL),((void*)545302190336ULL),((void*)545302190080ULL));
stats[1065]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302142976ULL),((void*)545302720768ULL));
stats[1066]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545302143232ULL),value0);
stats[1067]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545302726912ULL));
stats[1068]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302747392ULL),((void*)545302720768ULL),((void*)545302142976ULL),((void*)545302160128ULL));
stats[1069]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302747392ULL),((void*)545302142976ULL));
stats[1070]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001069;}
stats[1071]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001070;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343709184ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001070;stats[0]++;stats[1]+=3;}
stats[1072]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,10240UL))return 2001071;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),10240UL);
stats[1073]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789144064ULL)(((void*)545302176768ULL),((void*)545301075712ULL),((void*)545302142976ULL),((void*)548212772864ULL));
stats[1074]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789139968ULL)(((void*)545302142976ULL),((void*)545302176768ULL));
stats[1075]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789135872ULL)(((void*)545302160128ULL),((void*)545302176768ULL));
stats[1076]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789131776ULL)(((void*)545302160384ULL),((void*)545302176768ULL));
stats[1077]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547789127680ULL)(((void*)545302187008ULL),((void*)545302176768ULL),((void*)545302142976ULL),((void*)545302172416ULL),((void*)545930379264ULL),value0);
stats[1078]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))547789123584ULL)(((void*)545964982272ULL),((void*)545302176768ULL),((void*)545302160128ULL),((void*)545302172928ULL),((void*)545930379264ULL),((void*)545302160384ULL),value0);
stats[1079]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545302176768ULL),((void*)545302187008ULL),((void*)545964982272ULL),((void*)545302143232ULL));
stats[1080]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302184960ULL),((void*)545302176768ULL));
stats[1081]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300004864ULL),((void*)545302184960ULL),((void*)545302142976ULL));
stats[1082]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001081;}
stats[1083]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001082;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343711232ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001082;stats[0]++;stats[1]+=3;}
stats[1084]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300007168ULL,6144UL))return 2001083;
stats[1085]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747392ULL),((void*)545300007168ULL),((void*)545302142976ULL),((void*)548073762816ULL));
stats[1086]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302753536ULL),((void*)545302747392ULL));
stats[1087]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545302176768ULL),((void*)545302720768ULL),((void*)545302747392ULL),((void*)545302753536ULL),((void*)545302166272ULL));
stats[1088]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302142976ULL),((void*)545302176768ULL));
stats[1089]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302720768ULL),((void*)545302176768ULL),((void*)545302142976ULL),((void*)545302163200ULL));
stats[1090]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302720768ULL),((void*)545302142976ULL));
stats[1091]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001090;}
stats[1092]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001091;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343713280ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001091;stats[0]++;stats[1]+=3;}
stats[1093]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,49152UL))return 2001092;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),49152UL);
stats[1094]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545302182912ULL),((void*)545301075712ULL),((void*)545302142976ULL),((void*)548113285120ULL));
stats[1095]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545302232064ULL),((void*)545302182912ULL));
stats[1096]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545302256640ULL),((void*)545302182912ULL));
stats[1097]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545302182912ULL),((void*)545302232064ULL),((void*)545302256640ULL),((void*)545302726912ULL));
stats[1098]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545302207488ULL),((void*)545302182912ULL));
stats[1099]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545302160128ULL),((void*)545302182912ULL));
stats[1100]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302182912ULL),((void*)545302207488ULL));
stats[1101]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302720768ULL),((void*)545302160128ULL));
stats[1102]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302182912ULL),((void*)545302142976ULL));
stats[1103]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300009216ULL),((void*)545302720768ULL),((void*)545302143232ULL));
stats[1104]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001103;}
stats[1105]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001104;}
stats[1106]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001105;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343715328ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001105;stats[0]++;stats[1]+=3;}
stats[1107]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300009216ULL)[r];unsigned b=((const unsigned*)545300009216ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001106;}
{struct Submit submit={5,6000,0,3,0,0,18446743527343717376ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001106;stats[0]++;stats[1]+=3;}
stats[1108]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300011520ULL,6144UL))return 2001107;
stats[1109]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300017664ULL,6144UL))return 2001108;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301073920ULL),((void*)545300017664ULL),6144UL);
stats[1110]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747392ULL),((void*)545300011520ULL),((void*)545302142976ULL),((void*)548073779200ULL));
stats[1111]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302160128ULL),((void*)545301073920ULL),((void*)545302143232ULL),((void*)548073771008ULL));
stats[1112]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545302753536ULL),((void*)545302747392ULL),((void*)545302160128ULL));
stats[1113]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545302720768ULL),((void*)545302176768ULL),((void*)545302747392ULL),((void*)545302160128ULL),((void*)545302753536ULL),((void*)545302169344ULL));
stats[1114]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545302726912ULL),((void*)545302720768ULL));
stats[1115]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302726912ULL),((void*)545302142976ULL));
stats[1116]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001115;}
stats[1117]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001116;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739318784ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001116;stats[0]++;stats[1]+=3;}
stats[1118]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,1024UL))return 2001117;
stats[1119]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545302726912ULL),((void*)545300006656ULL),((void*)545302142976ULL),((void*)548073758720ULL));
stats[1120]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545302727936ULL),((void*)545302726912ULL),((void*)545302733056ULL));
stats[1121]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545300004864ULL),((void*)545302727936ULL),((void*)545302142976ULL));
stats[1122]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001121;}
stats[1123]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001122;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739320832ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001122;stats[0]++;stats[1]+=3;}
stats[1124]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300005632ULL,6144UL))return 2001123;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301074688ULL),((void*)545300005632ULL),6144UL);
stats[1125]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747392ULL),((void*)545301074688ULL),((void*)545302142976ULL),((void*)548073750528ULL));
stats[1126]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302753536ULL),((void*)545302747392ULL));
stats[1127]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545302726912ULL),((void*)545302720768ULL),((void*)545302747392ULL),((void*)545302753536ULL),((void*)545302173696ULL),((void*)545302173440ULL));
stats[1128]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302142976ULL),((void*)545302726912ULL));
stats[1129]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545302143232ULL),value0);
stats[1130]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545302733056ULL));
stats[1131]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302720768ULL),((void*)545302726912ULL),((void*)545302142976ULL),((void*)545302143488ULL));
stats[1132]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302720768ULL),((void*)545302142976ULL));
stats[1133]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001132;}
stats[1134]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001133;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739322880ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001133;stats[0]++;stats[1]+=3;}
stats[1135]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,10240UL))return 2001134;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),10240UL);
stats[1136]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789144064ULL)(((void*)545302160128ULL),((void*)545301075712ULL),((void*)545302142976ULL),((void*)548212760576ULL));
stats[1137]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789139968ULL)(((void*)545302142976ULL),((void*)545302160128ULL));
stats[1138]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789135872ULL)(((void*)545302733312ULL),((void*)545302160128ULL));
stats[1139]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789131776ULL)(((void*)545302733568ULL),((void*)545302160128ULL));
stats[1140]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547789127680ULL)(((void*)545302170368ULL),((void*)545302160128ULL),((void*)545302142976ULL),((void*)545302155776ULL),((void*)545930379264ULL),value0);
stats[1141]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))547789123584ULL)(((void*)545963409408ULL),((void*)545302160128ULL),((void*)545302733312ULL),((void*)545302156288ULL),((void*)545930379264ULL),((void*)545302733568ULL),value0);
stats[1142]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545302160128ULL),((void*)545302170368ULL),((void*)545963409408ULL),((void*)545302143232ULL));
stats[1143]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302168320ULL),((void*)545302160128ULL));
stats[1144]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300004864ULL),((void*)545302168320ULL),((void*)545302733312ULL));
stats[1145]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001144;}
stats[1146]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001145;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739324928ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001145;stats[0]++;stats[1]+=3;}
stats[1147]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300007168ULL,6144UL))return 2001146;
stats[1148]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302720768ULL),((void*)545300007168ULL),((void*)545302733312ULL),((void*)548073725952ULL));
stats[1149]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302733312ULL),((void*)545302720768ULL));
stats[1150]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545302747392ULL),((void*)545302726912ULL),((void*)545302720768ULL),((void*)545302733312ULL),((void*)545302149632ULL));
stats[1151]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302753536ULL),((void*)545302747392ULL));
stats[1152]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302720768ULL),((void*)545302747392ULL),((void*)545302753536ULL),((void*)545302146560ULL));
stats[1153]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302720768ULL),((void*)545302753536ULL));
stats[1154]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001153;}
stats[1155]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001154;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739326976ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001154;stats[0]++;stats[1]+=3;}
stats[1156]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,49152UL))return 2001155;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),49152UL);
stats[1157]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545302160128ULL),((void*)545301075712ULL),((void*)545302753536ULL),((void*)548113235968ULL));
stats[1158]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545302209280ULL),((void*)545302160128ULL));
stats[1159]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545302233856ULL),((void*)545302160128ULL));
stats[1160]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545302160128ULL),((void*)545302209280ULL),((void*)545302233856ULL),((void*)545302733056ULL));
stats[1161]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545302184704ULL),((void*)545302160128ULL));
stats[1162]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545302142976ULL),((void*)545302160128ULL));
stats[1163]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302160128ULL),((void*)545302184704ULL));
stats[1164]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302720768ULL),((void*)545302142976ULL));
stats[1165]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302160128ULL),((void*)545302753536ULL));
stats[1166]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300009216ULL),((void*)545302720768ULL),((void*)545302753792ULL));
stats[1167]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001166;}
stats[1168]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001167;}
stats[1169]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001168;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739329024ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001168;stats[0]++;stats[1]+=3;}
stats[1170]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300009216ULL)[r];unsigned b=((const unsigned*)545300009216ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001169;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739331072ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001169;stats[0]++;stats[1]+=3;}
stats[1171]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300011520ULL,6144UL))return 2001170;
stats[1172]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300017664ULL,6144UL))return 2001171;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301073920ULL),((void*)545300017664ULL),6144UL);
stats[1173]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302142976ULL),((void*)545300011520ULL),((void*)545302753536ULL),((void*)548073742336ULL));
stats[1174]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302720768ULL),((void*)545301073920ULL),((void*)545302753792ULL),((void*)548073734144ULL));
stats[1175]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545302753536ULL),((void*)545302142976ULL),((void*)545302720768ULL));
stats[1176]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545302726912ULL),((void*)545302747392ULL),((void*)545302142976ULL),((void*)545302720768ULL),((void*)545302753536ULL),((void*)545302152704ULL));
stats[1177]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545302720768ULL),((void*)545302726912ULL));
stats[1178]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302720768ULL),((void*)545302733056ULL));
stats[1179]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001178;}
stats[1180]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001179;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739333120ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001179;stats[0]++;stats[1]+=3;}
stats[1181]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,1024UL))return 2001180;
stats[1182]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545302720768ULL),((void*)545300006656ULL),((void*)545302733056ULL),((void*)548073721856ULL));
stats[1183]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545302733056ULL),((void*)545302720768ULL),((void*)545302734080ULL));
stats[1184]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545300004864ULL),((void*)545302733056ULL),((void*)545302734080ULL));
stats[1185]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001184;}
stats[1186]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001185;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739335168ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001185;stats[0]++;stats[1]+=3;}
stats[1187]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300005632ULL,6144UL))return 2001186;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301074688ULL),((void*)545300005632ULL),6144UL);
stats[1188]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302720768ULL),((void*)545301074688ULL),((void*)545302734080ULL),((void*)548073713664ULL));
stats[1189]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302733056ULL),((void*)545302720768ULL));
stats[1190]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545302747392ULL),((void*)545302726912ULL),((void*)545302720768ULL),((void*)545302733056ULL),((void*)545302157056ULL),((void*)545302156800ULL));
stats[1191]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302753536ULL),((void*)545302747392ULL));
stats[1192]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545302753792ULL),value0);
stats[1193]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545302720768ULL));
stats[1194]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302721024ULL),((void*)545302747392ULL),((void*)545302753536ULL),((void*)545302378496ULL));
stats[1195]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302721024ULL),((void*)545302753536ULL));
stats[1196]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001195;}
stats[1197]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001196;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739337216ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001196;stats[0]++;stats[1]+=3;}
stats[1198]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,20480UL))return 2001197;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),20480UL);
stats[1199]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547788808192ULL)(((void*)545302142976ULL),((void*)545301075712ULL),((void*)545302753536ULL),((void*)548208357376ULL));
stats[1200]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547788804096ULL)(((void*)545302753536ULL),((void*)545302142976ULL));
stats[1201]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547788800000ULL)(((void*)545302721024ULL),((void*)545302142976ULL));
stats[1202]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547788795904ULL)(((void*)545302721280ULL),((void*)545302142976ULL));
stats[1203]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547788791808ULL)(((void*)545302163456ULL),((void*)545302142976ULL),((void*)545302753536ULL),((void*)545302390784ULL),((void*)545546043392ULL),value0);
stats[1204]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))547788787712ULL)(((void*)545962360832ULL),((void*)545302142976ULL),((void*)545302721024ULL),((void*)545302391808ULL),((void*)545546043392ULL),((void*)545302721280ULL),value0);
stats[1205]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547788783616ULL)(((void*)545302142976ULL),((void*)545302163456ULL),((void*)545962360832ULL),((void*)545302753792ULL));
stats[1206]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302159360ULL),((void*)545302142976ULL));
stats[1207]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302159360ULL),((void*)545302753536ULL));
stats[1208]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001207;}
stats[1209]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001208;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739339264ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001208;stats[0]++;stats[1]+=3;}
stats[1210]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300009216ULL,6144UL))return 2001209;
stats[1211]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302721024ULL),((void*)545300009216ULL),((void*)545302753536ULL),((void*)548073689088ULL));
stats[1212]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302753536ULL),((void*)545302721024ULL));
stats[1213]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545302727168ULL),((void*)545302747392ULL),((void*)545302721024ULL),((void*)545302753536ULL),((void*)545302384640ULL));
stats[1214]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302733312ULL),((void*)545302727168ULL));
stats[1215]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302721024ULL),((void*)545302727168ULL),((void*)545302733312ULL),((void*)545302381568ULL));
stats[1216]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302721024ULL),((void*)545302733312ULL));
stats[1217]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001216;}
stats[1218]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001217;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739341312ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001217;stats[0]++;stats[1]+=3;}
stats[1219]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,49152UL))return 2001218;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),49152UL);
stats[1220]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545302142976ULL),((void*)545301075712ULL),((void*)545302733312ULL),((void*)548113186816ULL));
stats[1221]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545302192128ULL),((void*)545302142976ULL));
stats[1222]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545302216704ULL),((void*)545302142976ULL));
stats[1223]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545302142976ULL),((void*)545302192128ULL),((void*)545302216704ULL),((void*)545302720768ULL));
stats[1224]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545302167552ULL),((void*)545302142976ULL));
stats[1225]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545302183936ULL),((void*)545302142976ULL));
stats[1226]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302142976ULL),((void*)545302167552ULL));
stats[1227]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302159360ULL),((void*)545302183936ULL));
stats[1228]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302142976ULL),((void*)545302733312ULL));
stats[1229]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300009216ULL),((void*)545302159360ULL),((void*)545302733568ULL));
stats[1230]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001229;}
stats[1231]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001230;}
stats[1232]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001231;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739343360ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001231;stats[0]++;stats[1]+=3;}
stats[1233]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300009216ULL)[r];unsigned b=((const unsigned*)545300009216ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001232;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739345408ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001232;stats[0]++;stats[1]+=3;}
stats[1234]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300011520ULL,6144UL))return 2001233;
stats[1235]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300017664ULL,6144UL))return 2001234;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301073920ULL),((void*)545300017664ULL),6144UL);
stats[1236]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302720768ULL),((void*)545300011520ULL),((void*)545302733312ULL),((void*)548073705472ULL));
stats[1237]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747392ULL),((void*)545301073920ULL),((void*)545302733568ULL),((void*)548073697280ULL));
stats[1238]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545302726912ULL),((void*)545302720768ULL),((void*)545302747392ULL));
stats[1239]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545302142976ULL),((void*)545302727168ULL),((void*)545302720768ULL),((void*)545302747392ULL),((void*)545302726912ULL),((void*)545302387712ULL));
stats[1240]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545302747392ULL),((void*)545302142976ULL));
stats[1241]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302747392ULL),((void*)545302753536ULL));
stats[1242]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001241;}
stats[1243]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001242;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739347456ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001242;stats[0]++;stats[1]+=3;}
stats[1244]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,1024UL))return 2001243;
stats[1245]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545302747392ULL),((void*)545300006656ULL),((void*)545302753536ULL),((void*)548073684992ULL));
stats[1246]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545302748416ULL),((void*)545302747392ULL),((void*)545302735104ULL));
stats[1247]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545300004864ULL),((void*)545302748416ULL),((void*)545302747392ULL));
stats[1248]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001247;}
stats[1249]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001248;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739349504ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001248;stats[0]++;stats[1]+=3;}
stats[1250]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300005632ULL,6144UL))return 2001249;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301074688ULL),((void*)545300005632ULL),6144UL);
stats[1251]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747648ULL),((void*)545301074688ULL),((void*)545302747392ULL),((void*)548073676800ULL));
stats[1252]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302753792ULL),((void*)545302747648ULL));
stats[1253]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545302720768ULL),((void*)545302142976ULL),((void*)545302747648ULL),((void*)545302753792ULL),((void*)545302393088ULL),((void*)545302392832ULL));
stats[1254]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302747392ULL),((void*)545302720768ULL));
stats[1255]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545302747648ULL),value0);
stats[1256]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545302747904ULL));
stats[1257]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302726912ULL),((void*)545302720768ULL),((void*)545302747392ULL),((void*)545302704640ULL));
stats[1258]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302726912ULL),((void*)545302747392ULL));
stats[1259]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001258;}
stats[1260]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001259;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559619072ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001259;stats[0]++;stats[1]+=3;}
stats[1261]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,8192UL))return 2001260;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),8192UL);
stats[1262]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545302726912ULL),((void*)545301075712ULL),((void*)545302747392ULL),((void*)548073631744ULL));
stats[1263]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545302747392ULL),((void*)545302726912ULL));
stats[1264]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547757862912ULL)(((void*)545302142976ULL),((void*)545302726912ULL),((void*)545302747392ULL),((void*)545302716928ULL),((void*)545930379264ULL),value0);
stats[1265]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545302726912ULL),((void*)545302142976ULL),((void*)545963409408ULL),((void*)545302747648ULL));
stats[1266]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302142976ULL),((void*)545302726912ULL));
stats[1267]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300004864ULL),((void*)545302142976ULL),((void*)545302716928ULL));
stats[1268]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001267;}
stats[1269]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001268;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559621120ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001268;stats[0]++;stats[1]+=3;}
stats[1270]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300007168ULL,6144UL))return 2001269;
stats[1271]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302726912ULL),((void*)545300007168ULL),((void*)545302716928ULL),((void*)548073607168ULL));
stats[1272]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302747392ULL),((void*)545302726912ULL));
stats[1273]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545302142976ULL),((void*)545302720768ULL),((void*)545302726912ULL),((void*)545302747392ULL),((void*)545302710784ULL));
stats[1274]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302716928ULL),((void*)545302142976ULL));
stats[1275]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302720768ULL),((void*)545302142976ULL),((void*)545302716928ULL),((void*)545302707712ULL));
stats[1276]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302720768ULL),((void*)545302747392ULL));
stats[1277]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001276;}
stats[1278]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001277;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559623168ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001277;stats[0]++;stats[1]+=3;}
stats[1279]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,98304UL))return 2001278;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),98304UL);
stats[1280]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545302149120ULL),((void*)545301075712ULL),((void*)545302747392ULL),((void*)548113088512ULL));
stats[1281]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545302247424ULL),((void*)545302149120ULL));
stats[1282]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545302296576ULL),((void*)545302149120ULL));
stats[1283]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545302345728ULL),((void*)545302247424ULL),((void*)545302296576ULL),((void*)545302747904ULL));
stats[1284]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545302149120ULL),((void*)545302345728ULL));
stats[1285]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545302165504ULL),((void*)545302345728ULL));
stats[1286]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545302181888ULL),((void*)545302345728ULL));
stats[1287]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302198272ULL),((void*)545302149120ULL));
stats[1288]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302149120ULL),((void*)545302165504ULL));
stats[1289]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302165504ULL),((void*)545302181888ULL));
stats[1290]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302198272ULL),((void*)545302716928ULL));
stats[1291]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300009216ULL),((void*)545302149120ULL),((void*)545302717184ULL));
stats[1292]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300013568ULL),((void*)545302165504ULL),((void*)545302747392ULL));
stats[1293]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001292;}
stats[1294]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001293;}
stats[1295]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001294;}
stats[1296]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001295;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559625216ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001295;stats[0]++;stats[1]+=3;}
stats[1297]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300009216ULL)[r];unsigned b=((const unsigned*)545300009216ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001296;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559627264ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001296;stats[0]++;stats[1]+=3;}
stats[1298]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300013568ULL)[r];unsigned b=((const unsigned*)545300013568ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001297;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559629312ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001297;stats[0]++;stats[1]+=3;}
stats[1299]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300017920ULL,6144UL))return 2001298;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301073920ULL),((void*)545300017920ULL),6144UL);
stats[1300]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300024064ULL,6144UL))return 2001299;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301080064ULL),((void*)545300024064ULL),6144UL);
stats[1301]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300030208ULL,6144UL))return 2001300;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301086208ULL),((void*)545300030208ULL),6144UL);
stats[1302]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747648ULL),((void*)545301073920ULL),((void*)545302716928ULL),((void*)548073664512ULL));
stats[1303]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302704640ULL),((void*)545301080064ULL),((void*)545302717184ULL),((void*)548073652224ULL));
stats[1304]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302720768ULL),((void*)545301086208ULL),((void*)545302747392ULL),((void*)548073639936ULL));
stats[1305]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545302753792ULL),((void*)545302747648ULL),((void*)545302704640ULL),((void*)545302720768ULL));
stats[1306]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545302726912ULL),((void*)545302142976ULL),((void*)545302747648ULL),((void*)545302704640ULL),((void*)545302720768ULL),((void*)545302753792ULL),((void*)545302713856ULL));
stats[1307]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545302720768ULL),((void*)545302726912ULL));
stats[1308]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302720768ULL),((void*)545302733056ULL));
stats[1309]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001308;}
stats[1310]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001309;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559631360ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001309;stats[0]++;stats[1]+=3;}
stats[1311]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,1024UL))return 2001310;
stats[1312]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545302733312ULL),((void*)545300006656ULL),((void*)545302733056ULL),((void*)548073619456ULL));
stats[1313]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545302734336ULL),((void*)545302733312ULL),((void*)545302736128ULL));
stats[1314]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545300004864ULL),((void*)545302734336ULL),((void*)545302733056ULL));
stats[1315]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001314;}
stats[1316]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001315;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559633408ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001315;stats[0]++;stats[1]+=3;}
stats[1317]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300005632ULL,6144UL))return 2001316;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301074688ULL),((void*)545300005632ULL),6144UL);
stats[1318]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302720768ULL),((void*)545301074688ULL),((void*)545302733056ULL),((void*)548073598976ULL));
stats[1319]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302733056ULL),((void*)545302720768ULL));
stats[1320]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545302747392ULL),((void*)545302726912ULL),((void*)545302720768ULL),((void*)545302733056ULL),((void*)545302717696ULL),((void*)545302717440ULL));
stats[1321]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302753536ULL),((void*)545302747392ULL));
stats[1322]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545302753792ULL),value0);
stats[1323]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545302704640ULL));
stats[1324]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302704896ULL),((void*)545302747392ULL),((void*)545302753536ULL),((void*)545302688512ULL));
stats[1325]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302704896ULL),((void*)545302753536ULL));
stats[1326]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001325;}
stats[1327]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001326;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559635456ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001326;stats[0]++;stats[1]+=3;}
stats[1328]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,8192UL))return 2001327;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),8192UL);
stats[1329]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545302704896ULL),((void*)545301075712ULL),((void*)545302753536ULL),((void*)548073566208ULL));
stats[1330]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545302753536ULL),((void*)545302704896ULL));
stats[1331]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547757862912ULL)(((void*)545302713088ULL),((void*)545302704896ULL),((void*)545302753536ULL),((void*)545302700800ULL),((void*)545930379264ULL),value0);
stats[1332]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545302704896ULL),((void*)545302713088ULL),((void*)545963409408ULL),((void*)545302753792ULL));
stats[1333]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302713088ULL),((void*)545302704896ULL));
stats[1334]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300004864ULL),((void*)545302713088ULL),((void*)545302700800ULL));
stats[1335]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001334;}
stats[1336]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001335;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559637504ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001335;stats[0]++;stats[1]+=3;}
stats[1337]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300007168ULL,6144UL))return 2001336;
stats[1338]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302704896ULL),((void*)545300007168ULL),((void*)545302700800ULL),((void*)548073558016ULL));
stats[1339]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302753536ULL),((void*)545302704896ULL));
stats[1340]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545302711040ULL),((void*)545302747392ULL),((void*)545302704896ULL),((void*)545302753536ULL),((void*)545302694656ULL));
stats[1341]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302700800ULL),((void*)545302711040ULL));
stats[1342]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302704896ULL),((void*)545302711040ULL),((void*)545302700800ULL),((void*)545302691584ULL));
stats[1343]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302704896ULL),((void*)545302700800ULL));
stats[1344]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001343;}
stats[1345]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001344;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559639552ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001344;stats[0]++;stats[1]+=3;}
stats[1346]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,98304UL))return 2001345;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),98304UL);
stats[1347]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545302142976ULL),((void*)545301075712ULL),((void*)545302700800ULL),((void*)548112990208ULL));
stats[1348]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545302241280ULL),((void*)545302142976ULL));
stats[1349]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545302290432ULL),((void*)545302142976ULL));
stats[1350]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545302339584ULL),((void*)545302241280ULL),((void*)545302290432ULL),((void*)545302704640ULL));
stats[1351]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545302717184ULL),((void*)545302339584ULL));
stats[1352]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545302142976ULL),((void*)545302339584ULL));
stats[1353]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545302159360ULL),((void*)545302339584ULL));
stats[1354]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302175744ULL),((void*)545302717184ULL));
stats[1355]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302717184ULL),((void*)545302142976ULL));
stats[1356]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302142976ULL),((void*)545302159360ULL));
stats[1357]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302175744ULL),((void*)545302700800ULL));
stats[1358]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300009216ULL),((void*)545302717184ULL),((void*)545302701056ULL));
stats[1359]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300013568ULL),((void*)545302142976ULL),((void*)545302704640ULL));
stats[1360]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001359;}
stats[1361]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001360;}
stats[1362]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001361;}
stats[1363]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001362;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559641600ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001362;stats[0]++;stats[1]+=3;}
stats[1364]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300009216ULL)[r];unsigned b=((const unsigned*)545300009216ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001363;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559643648ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001363;stats[0]++;stats[1]+=3;}
stats[1365]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300013568ULL)[r];unsigned b=((const unsigned*)545300013568ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001364;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559645696ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001364;stats[0]++;stats[1]+=3;}
stats[1366]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300017920ULL,6144UL))return 2001365;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301073920ULL),((void*)545300017920ULL),6144UL);
stats[1367]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300024064ULL,6144UL))return 2001366;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301080064ULL),((void*)545300024064ULL),6144UL);
stats[1368]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300030208ULL,6144UL))return 2001367;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301086208ULL),((void*)545300030208ULL),6144UL);
stats[1369]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302704896ULL),((void*)545301073920ULL),((void*)545302700800ULL),((void*)548073590784ULL));
stats[1370]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747392ULL),((void*)545301080064ULL),((void*)545302701056ULL),((void*)548073582592ULL));
stats[1371]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302688512ULL),((void*)545301086208ULL),((void*)545302704640ULL),((void*)548073574400ULL));
stats[1372]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545302704640ULL),((void*)545302704896ULL),((void*)545302747392ULL),((void*)545302688512ULL));
stats[1373]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545302717184ULL),((void*)545302711040ULL),((void*)545302704896ULL),((void*)545302747392ULL),((void*)545302688512ULL),((void*)545302704640ULL),((void*)545302697728ULL));
stats[1374]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545302747392ULL),((void*)545302717184ULL));
stats[1375]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302747392ULL),((void*)545302753536ULL));
stats[1376]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001375;}
stats[1377]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001376;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559647744ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001376;stats[0]++;stats[1]+=3;}
stats[1378]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,1024UL))return 2001377;
stats[1379]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545302747392ULL),((void*)545300006656ULL),((void*)545302753536ULL),((void*)548073553920ULL));
stats[1380]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545302748416ULL),((void*)545302747392ULL),((void*)545302737152ULL));
stats[1381]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545300004864ULL),((void*)545302748416ULL),((void*)545302747392ULL));
stats[1382]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001381;}
stats[1383]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001382;}
{struct Submit submit={5,6000,0,3,0,0,18446743524559649792ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001382;stats[0]++;stats[1]+=3;}
stats[1384]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300005632ULL,6144UL))return 2001383;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301074688ULL),((void*)545300005632ULL),6144UL);
stats[1385]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747648ULL),((void*)545301074688ULL),((void*)545302747392ULL),((void*)548073545728ULL));
stats[1386]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302753792ULL),((void*)545302747648ULL));
stats[1387]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545302704640ULL),((void*)545302717184ULL),((void*)545302747648ULL),((void*)545302753792ULL),((void*)545302701568ULL),((void*)545302701312ULL));
stats[1388]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302747392ULL),((void*)545302704640ULL));
stats[1389]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545302747648ULL),value0);
stats[1390]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545302747904ULL));
stats[1391]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302688512ULL),((void*)545302704640ULL),((void*)545302747392ULL),((void*)545302672384ULL));
stats[1392]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302688512ULL),((void*)545302747392ULL));
stats[1393]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001392;}
stats[1394]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001393;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342900224ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001393;stats[0]++;stats[1]+=3;}
stats[1395]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,8192UL))return 2001394;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),8192UL);
stats[1396]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545302688512ULL),((void*)545301075712ULL),((void*)545302747392ULL),((void*)548073512960ULL));
stats[1397]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545302747392ULL),((void*)545302688512ULL));
stats[1398]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547757862912ULL)(((void*)545302710784ULL),((void*)545302688512ULL),((void*)545302747392ULL),((void*)545302684672ULL),((void*)545930379264ULL),value0);
stats[1399]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545302688512ULL),((void*)545302710784ULL),((void*)545963409408ULL),((void*)545302747648ULL));
stats[1400]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302710784ULL),((void*)545302688512ULL));
stats[1401]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300004864ULL),((void*)545302710784ULL),((void*)545302684672ULL));
stats[1402]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001401;}
stats[1403]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001402;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342902272ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001402;stats[0]++;stats[1]+=3;}
stats[1404]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300007168ULL,6144UL))return 2001403;
stats[1405]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302688512ULL),((void*)545300007168ULL),((void*)545302684672ULL),((void*)548073504768ULL));
stats[1406]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302747392ULL),((void*)545302688512ULL));
stats[1407]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545302694656ULL),((void*)545302704640ULL),((void*)545302688512ULL),((void*)545302747392ULL),((void*)545302678528ULL));
stats[1408]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302684672ULL),((void*)545302694656ULL));
stats[1409]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302688512ULL),((void*)545302694656ULL),((void*)545302684672ULL),((void*)545302675456ULL));
stats[1410]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302688512ULL),((void*)545302747392ULL));
stats[1411]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001410;}
stats[1412]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001411;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342904320ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001411;stats[0]++;stats[1]+=3;}
stats[1413]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,98304UL))return 2001412;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),98304UL);
stats[1414]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545302142976ULL),((void*)545301075712ULL),((void*)545302747392ULL),((void*)548112891904ULL));
stats[1415]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545302241280ULL),((void*)545302142976ULL));
stats[1416]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545302290432ULL),((void*)545302142976ULL));
stats[1417]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545302339584ULL),((void*)545302241280ULL),((void*)545302290432ULL),((void*)545302747904ULL));
stats[1418]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545302700800ULL),((void*)545302339584ULL));
stats[1419]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545302717184ULL),((void*)545302339584ULL));
stats[1420]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545302142976ULL),((void*)545302339584ULL));
stats[1421]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302159360ULL),((void*)545302700800ULL));
stats[1422]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302700800ULL),((void*)545302717184ULL));
stats[1423]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302717184ULL),((void*)545302142976ULL));
stats[1424]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302159360ULL),((void*)545302684672ULL));
stats[1425]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300009216ULL),((void*)545302700800ULL),((void*)545302684928ULL));
stats[1426]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300013568ULL),((void*)545302717184ULL),((void*)545302733568ULL));
stats[1427]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001426;}
stats[1428]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001427;}
stats[1429]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001428;}
stats[1430]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001429;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342906368ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001429;stats[0]++;stats[1]+=3;}
stats[1431]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300009216ULL)[r];unsigned b=((const unsigned*)545300009216ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001430;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342908416ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001430;stats[0]++;stats[1]+=3;}
stats[1432]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300013568ULL)[r];unsigned b=((const unsigned*)545300013568ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001431;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342910464ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001431;stats[0]++;stats[1]+=3;}
stats[1433]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300017920ULL,6144UL))return 2001432;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301073920ULL),((void*)545300017920ULL),6144UL);
stats[1434]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300024064ULL,6144UL))return 2001433;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301080064ULL),((void*)545300024064ULL),6144UL);
stats[1435]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300030208ULL,6144UL))return 2001434;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301086208ULL),((void*)545300030208ULL),6144UL);
stats[1436]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302688512ULL),((void*)545301073920ULL),((void*)545302684672ULL),((void*)548073537536ULL));
stats[1437]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747392ULL),((void*)545301080064ULL),((void*)545302684928ULL),((void*)548073529344ULL));
stats[1438]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302672384ULL),((void*)545301086208ULL),((void*)545302733568ULL),((void*)548073521152ULL));
stats[1439]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545302753536ULL),((void*)545302688512ULL),((void*)545302747392ULL),((void*)545302672384ULL));
stats[1440]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545302700800ULL),((void*)545302694656ULL),((void*)545302688512ULL),((void*)545302747392ULL),((void*)545302672384ULL),((void*)545302753536ULL),((void*)545302681600ULL));
stats[1441]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545302747392ULL),((void*)545302700800ULL));
stats[1442]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302747392ULL),((void*)545302753536ULL));
stats[1443]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001442;}
stats[1444]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001443;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342912512ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001443;stats[0]++;stats[1]+=3;}
stats[1445]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,1024UL))return 2001444;
stats[1446]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545302747392ULL),((void*)545300006656ULL),((void*)545302753536ULL),((void*)548073500672ULL));
stats[1447]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545302748416ULL),((void*)545302747392ULL),((void*)545302738176ULL));
stats[1448]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545300004864ULL),((void*)545302748416ULL),((void*)545302747392ULL));
stats[1449]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001448;}
stats[1450]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001449;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342914560ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001449;stats[0]++;stats[1]+=3;}
stats[1451]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300005632ULL,6144UL))return 2001450;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301074688ULL),((void*)545300005632ULL),6144UL);
stats[1452]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747648ULL),((void*)545301074688ULL),((void*)545302747392ULL),((void*)548073492480ULL));
stats[1453]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302753792ULL),((void*)545302747648ULL));
stats[1454]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545302688512ULL),((void*)545302700800ULL),((void*)545302747648ULL),((void*)545302753792ULL),((void*)545302685440ULL),((void*)545302685184ULL));
stats[1455]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302747392ULL),((void*)545302688512ULL));
stats[1456]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545302747648ULL),value0);
stats[1457]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545302747904ULL));
stats[1458]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302672384ULL),((void*)545302688512ULL),((void*)545302747392ULL),((void*)545302656256ULL));
stats[1459]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302672384ULL),((void*)545302747392ULL));
stats[1460]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001459;}
stats[1461]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001460;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342916608ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001460;stats[0]++;stats[1]+=3;}
stats[1462]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,8192UL))return 2001461;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),8192UL);
stats[1463]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545302672384ULL),((void*)545301075712ULL),((void*)545302747392ULL),((void*)548073459712ULL));
stats[1464]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545302747392ULL),((void*)545302672384ULL));
stats[1465]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547757862912ULL)(((void*)545302694656ULL),((void*)545302672384ULL),((void*)545302747392ULL),((void*)545302668544ULL),((void*)545930379264ULL),value0);
stats[1466]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545302672384ULL),((void*)545302694656ULL),((void*)545963409408ULL),((void*)545302747648ULL));
stats[1467]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302694656ULL),((void*)545302672384ULL));
stats[1468]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300004864ULL),((void*)545302694656ULL),((void*)545302668544ULL));
stats[1469]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001468;}
stats[1470]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001469;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342918656ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001469;stats[0]++;stats[1]+=3;}
stats[1471]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300007168ULL,6144UL))return 2001470;
stats[1472]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302672384ULL),((void*)545300007168ULL),((void*)545302668544ULL),((void*)548073451520ULL));
stats[1473]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302747392ULL),((void*)545302672384ULL));
stats[1474]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545302678528ULL),((void*)545302688512ULL),((void*)545302672384ULL),((void*)545302747392ULL),((void*)545302662400ULL));
stats[1475]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302668544ULL),((void*)545302678528ULL));
stats[1476]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302672384ULL),((void*)545302678528ULL),((void*)545302668544ULL),((void*)545302659328ULL));
stats[1477]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302672384ULL),((void*)545302747392ULL));
stats[1478]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001477;}
stats[1479]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001478;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342920704ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001478;stats[0]++;stats[1]+=3;}
stats[1480]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,98304UL))return 2001479;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),98304UL);
stats[1481]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545302142976ULL),((void*)545301075712ULL),((void*)545302747392ULL),((void*)548111548416ULL));
stats[1482]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545302684672ULL),((void*)545302142976ULL));
stats[1483]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545302241280ULL),((void*)545302142976ULL));
stats[1484]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545302142976ULL),((void*)545302684672ULL),((void*)545302241280ULL),((void*)545302747904ULL));
stats[1485]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545302684672ULL),((void*)545302142976ULL));
stats[1486]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545302701056ULL),((void*)545302142976ULL));
stats[1487]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545302717440ULL),((void*)545302142976ULL));
stats[1488]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302142976ULL),((void*)545302684672ULL));
stats[1489]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302684672ULL),((void*)545302701056ULL));
stats[1490]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302701056ULL),((void*)545302717440ULL));
stats[1491]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302142976ULL),((void*)545302668544ULL));
stats[1492]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300009216ULL),((void*)545302684672ULL),((void*)545302668800ULL));
stats[1493]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300013568ULL),((void*)545302701056ULL),((void*)545302672384ULL));
stats[1494]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001493;}
stats[1495]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001494;}
stats[1496]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001495;}
stats[1497]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001496;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342922752ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001496;stats[0]++;stats[1]+=3;}
stats[1498]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300009216ULL)[r];unsigned b=((const unsigned*)545300009216ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001497;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342924800ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001497;stats[0]++;stats[1]+=3;}
stats[1499]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300013568ULL)[r];unsigned b=((const unsigned*)545300013568ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001498;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342926848ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001498;stats[0]++;stats[1]+=3;}
stats[1500]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300017920ULL,6144UL))return 2001499;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301073920ULL),((void*)545300017920ULL),6144UL);
stats[1501]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300024064ULL,6144UL))return 2001500;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301080064ULL),((void*)545300024064ULL),6144UL);
stats[1502]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300030208ULL,6144UL))return 2001501;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301086208ULL),((void*)545300030208ULL),6144UL);
stats[1503]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747392ULL),((void*)545301073920ULL),((void*)545302668544ULL),((void*)548073484288ULL));
stats[1504]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302656256ULL),((void*)545301080064ULL),((void*)545302668800ULL),((void*)548073476096ULL));
stats[1505]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302684672ULL),((void*)545301086208ULL),((void*)545302672384ULL),((void*)548073467904ULL));
stats[1506]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545302753536ULL),((void*)545302747392ULL),((void*)545302656256ULL),((void*)545302684672ULL));
stats[1507]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545302672384ULL),((void*)545302678528ULL),((void*)545302747392ULL),((void*)545302656256ULL),((void*)545302684672ULL),((void*)545302753536ULL),((void*)545302665472ULL));
stats[1508]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545302747392ULL),((void*)545302672384ULL));
stats[1509]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302747392ULL),((void*)545302753536ULL));
stats[1510]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001509;}
stats[1511]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001510;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342928896ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001510;stats[0]++;stats[1]+=3;}
stats[1512]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,1024UL))return 2001511;
stats[1513]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545302747392ULL),((void*)545300006656ULL),((void*)545302753536ULL),((void*)548073447424ULL));
stats[1514]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545302748416ULL),((void*)545302747392ULL),((void*)545302739200ULL));
stats[1515]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545300004864ULL),((void*)545302748416ULL),((void*)545302747392ULL));
stats[1516]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001515;}
stats[1517]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001516;}
{struct Submit submit={5,6000,0,3,0,0,18446743527342930944ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001516;stats[0]++;stats[1]+=3;}
stats[1518]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300005632ULL,6144UL))return 2001517;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301074688ULL),((void*)545300005632ULL),6144UL);
stats[1519]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747648ULL),((void*)545301074688ULL),((void*)545302747392ULL),((void*)548073439232ULL));
stats[1520]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302753792ULL),((void*)545302747648ULL));
stats[1521]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545302656256ULL),((void*)545302672384ULL),((void*)545302747648ULL),((void*)545302753792ULL),((void*)545302669312ULL),((void*)545302669056ULL));
stats[1522]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302747392ULL),((void*)545302656256ULL));
stats[1523]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545302747648ULL),value0);
stats[1524]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545302747904ULL));
stats[1525]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302662400ULL),((void*)545302656256ULL),((void*)545302747392ULL),((void*)545302639616ULL));
stats[1526]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302662400ULL),((void*)545302747392ULL));
stats[1527]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001526;}
stats[1528]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001527;}
{struct Submit submit={5,6000,0,3,0,0,18446743525099897856ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001527;stats[0]++;stats[1]+=3;}
stats[1529]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,16384UL))return 2001528;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),16384UL);
stats[1530]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547578646528ULL)(((void*)545302662400ULL),((void*)545301075712ULL),((void*)545302747392ULL),((void*)548073398272ULL));
stats[1531]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547578642432ULL)(((void*)545302747392ULL),((void*)545302662400ULL));
stats[1532]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547578638336ULL)(((void*)545302678784ULL),((void*)545302662400ULL),((void*)545302747392ULL),((void*)545302651904ULL),((void*)545546043392ULL),value0);
stats[1533]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547788783616ULL)(((void*)545302662400ULL),((void*)545302678784ULL),((void*)545962360832ULL),((void*)545302747648ULL));
stats[1534]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302678784ULL),((void*)545302662400ULL));
stats[1535]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302678784ULL),((void*)545302747392ULL));
stats[1536]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001535;}
stats[1537]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001536;}
{struct Submit submit={5,6000,0,3,0,0,18446743525099899904ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001536;stats[0]++;stats[1]+=3;}
stats[1538]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300009216ULL,6144UL))return 2001537;
stats[1539]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302662400ULL),((void*)545300009216ULL),((void*)545302747392ULL),((void*)548073381888ULL));
stats[1540]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302747392ULL),((void*)545302662400ULL));
stats[1541]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545302668544ULL),((void*)545302656256ULL),((void*)545302662400ULL),((void*)545302747392ULL),((void*)545302645760ULL));
stats[1542]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302747392ULL),((void*)545302668544ULL));
stats[1543]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302656256ULL),((void*)545302668544ULL),((void*)545302747392ULL),((void*)545302642688ULL));
stats[1544]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302656256ULL),((void*)545302747392ULL));
stats[1545]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001544;}
stats[1546]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001545;}
{struct Submit submit={5,6000,0,3,0,0,18446743525099901952ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001545;stats[0]++;stats[1]+=3;}
stats[1547]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,98304UL))return 2001546;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),98304UL);
stats[1548]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545302142976ULL),((void*)545301075712ULL),((void*)545302747392ULL),((void*)548111450112ULL));
stats[1549]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545302674688ULL),((void*)545302142976ULL));
stats[1550]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545302241280ULL),((void*)545302142976ULL));
stats[1551]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545302142976ULL),((void*)545302674688ULL),((void*)545302241280ULL),((void*)545302747904ULL));
stats[1552]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545302674688ULL),((void*)545302142976ULL));
stats[1553]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545302691072ULL),((void*)545302142976ULL));
stats[1554]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545302707456ULL),((void*)545302142976ULL));
stats[1555]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302723840ULL),((void*)545302674688ULL));
stats[1556]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302674688ULL),((void*)545302691072ULL));
stats[1557]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302691072ULL),((void*)545302707456ULL));
stats[1558]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302723840ULL),((void*)545302651904ULL));
stats[1559]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300009216ULL),((void*)545302674688ULL),((void*)545302652160ULL));
stats[1560]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300013568ULL),((void*)545302691072ULL),((void*)545302652416ULL));
stats[1561]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001560;}
stats[1562]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001561;}
stats[1563]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001562;}
stats[1564]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001563;}
{struct Submit submit={5,6000,0,3,0,0,18446743525099904000ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001563;stats[0]++;stats[1]+=3;}
stats[1565]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300009216ULL)[r];unsigned b=((const unsigned*)545300009216ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001564;}
{struct Submit submit={5,6000,0,3,0,0,18446743525099906048ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001564;stats[0]++;stats[1]+=3;}
stats[1566]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300013568ULL)[r];unsigned b=((const unsigned*)545300013568ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001565;}
{struct Submit submit={5,6000,0,3,0,0,18446743525099908096ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001565;stats[0]++;stats[1]+=3;}
stats[1567]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300017920ULL,6144UL))return 2001566;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301073920ULL),((void*)545300017920ULL),6144UL);
stats[1568]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300024064ULL,6144UL))return 2001567;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301080064ULL),((void*)545300024064ULL),6144UL);
stats[1569]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300030208ULL,6144UL))return 2001568;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301086208ULL),((void*)545300030208ULL),6144UL);
stats[1570]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747392ULL),((void*)545301073920ULL),((void*)545302651904ULL),((void*)548073431040ULL));
stats[1571]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302639616ULL),((void*)545301080064ULL),((void*)545302652160ULL),((void*)548073422848ULL));
stats[1572]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302656256ULL),((void*)545301086208ULL),((void*)545302652416ULL),((void*)548073414656ULL));
stats[1573]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545302753536ULL),((void*)545302747392ULL),((void*)545302639616ULL),((void*)545302656256ULL));
stats[1574]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545302662400ULL),((void*)545302668544ULL),((void*)545302747392ULL),((void*)545302639616ULL),((void*)545302656256ULL),((void*)545302753536ULL),((void*)545302648832ULL));
stats[1575]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545302656256ULL),((void*)545302662400ULL));
stats[1576]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302656256ULL),((void*)545302747392ULL));
stats[1577]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001576;}
stats[1578]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001577;}
{struct Submit submit={5,6000,0,3,0,0,18446743525099910144ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001577;stats[0]++;stats[1]+=3;}
stats[1579]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,1024UL))return 2001578;
stats[1580]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545302656256ULL),((void*)545300006656ULL),((void*)545302747392ULL),((void*)548073377792ULL));
stats[1581]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545302657280ULL),((void*)545302656256ULL),((void*)545302740224ULL));
stats[1582]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545300004864ULL),((void*)545302657280ULL),((void*)545302656256ULL));
stats[1583]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001582;}
stats[1584]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001583;}
{struct Submit submit={5,6000,0,3,0,0,18446743525099912192ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001583;stats[0]++;stats[1]+=3;}
stats[1585]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300005632ULL,6144UL))return 2001584;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301074688ULL),((void*)545300005632ULL),6144UL);
stats[1586]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747392ULL),((void*)545301074688ULL),((void*)545302656256ULL),((void*)548073369600ULL));
stats[1587]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302753536ULL),((void*)545302747392ULL));
stats[1588]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545302656256ULL),((void*)545302662400ULL),((void*)545302747392ULL),((void*)545302753536ULL),((void*)545302653184ULL),((void*)545302652928ULL));
stats[1589]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302747392ULL),((void*)545302656256ULL));
stats[1590]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545302747648ULL),value0);
stats[1591]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545302747904ULL));
stats[1592]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302639616ULL),((void*)545302656256ULL),((void*)545302747392ULL),((void*)545302623488ULL));
stats[1593]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302639616ULL),((void*)545302747392ULL));
stats[1594]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001593;}
stats[1595]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001594;}
{struct Submit submit={5,6000,0,3,0,0,18446743525099914240ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001594;stats[0]++;stats[1]+=3;}
stats[1596]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,8192UL))return 2001595;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),8192UL);
stats[1597]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545302639616ULL),((void*)545301075712ULL),((void*)545302747392ULL),((void*)548073336832ULL));
stats[1598]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545302747392ULL),((void*)545302639616ULL));
stats[1599]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547757862912ULL)(((void*)545302647808ULL),((void*)545302639616ULL),((void*)545302747392ULL),((void*)545302635776ULL),((void*)545930379264ULL),value0);
stats[1600]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545302639616ULL),((void*)545302647808ULL),((void*)545963409408ULL),((void*)545302747648ULL));
stats[1601]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302647808ULL),((void*)545302639616ULL));
stats[1602]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300004864ULL),((void*)545302647808ULL),((void*)545302656000ULL));
stats[1603]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001602;}
stats[1604]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001603;}
{struct Submit submit={5,6000,0,3,0,0,18446743525099916288ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001603;stats[0]++;stats[1]+=3;}
stats[1605]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300007168ULL,6144UL))return 2001604;
stats[1606]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302639616ULL),((void*)545300007168ULL),((void*)545302656000ULL),((void*)548073328640ULL));
stats[1607]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302635776ULL),((void*)545302639616ULL));
stats[1608]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545302645760ULL),((void*)545302656256ULL),((void*)545302639616ULL),((void*)545302635776ULL),((void*)545302629632ULL));
stats[1609]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302747392ULL),((void*)545302645760ULL));
stats[1610]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302639616ULL),((void*)545302645760ULL),((void*)545302747392ULL),((void*)545302626560ULL));
stats[1611]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302639616ULL),((void*)545302635776ULL));
stats[1612]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001611;}
stats[1613]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001612;}
{struct Submit submit={5,6000,0,3,0,0,18446743525099918336ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001612;stats[0]++;stats[1]+=3;}
stats[1614]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,98304UL))return 2001613;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),98304UL);
stats[1615]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545302142976ULL),((void*)545301075712ULL),((void*)545302635776ULL),((void*)548111351808ULL));
stats[1616]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545302651904ULL),((void*)545302142976ULL));
stats[1617]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545302241280ULL),((void*)545302142976ULL));
stats[1618]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545302142976ULL),((void*)545302651904ULL),((void*)545302241280ULL),((void*)545302747904ULL));
stats[1619]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545302651904ULL),((void*)545302142976ULL));
stats[1620]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545302668288ULL),((void*)545302142976ULL));
stats[1621]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545302684672ULL),((void*)545302142976ULL));
stats[1622]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302701056ULL),((void*)545302651904ULL));
stats[1623]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302651904ULL),((void*)545302668288ULL));
stats[1624]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302668288ULL),((void*)545302684672ULL));
stats[1625]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302701056ULL),((void*)545302635776ULL));
stats[1626]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300009216ULL),((void*)545302651904ULL),((void*)545302636032ULL));
stats[1627]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300013568ULL),((void*)545302668288ULL),((void*)545302639616ULL));
stats[1628]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001627;}
stats[1629]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001628;}
stats[1630]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001629;}
stats[1631]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001630;}
{struct Submit submit={5,6000,0,3,0,0,18446743525099920384ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001630;stats[0]++;stats[1]+=3;}
stats[1632]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300009216ULL)[r];unsigned b=((const unsigned*)545300009216ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001631;}
{struct Submit submit={5,6000,0,3,0,0,18446743525099922432ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001631;stats[0]++;stats[1]+=3;}
stats[1633]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300013568ULL)[r];unsigned b=((const unsigned*)545300013568ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001632;}
{struct Submit submit={5,6000,0,3,0,0,18446743525099924480ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001632;stats[0]++;stats[1]+=3;}
stats[1634]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300017920ULL,6144UL))return 2001633;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301073920ULL),((void*)545300017920ULL),6144UL);
stats[1635]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300024064ULL,6144UL))return 2001634;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301080064ULL),((void*)545300024064ULL),6144UL);
stats[1636]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300030208ULL,6144UL))return 2001635;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301086208ULL),((void*)545300030208ULL),6144UL);
stats[1637]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747392ULL),((void*)545301073920ULL),((void*)545302635776ULL),((void*)548073361408ULL));
stats[1638]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302623488ULL),((void*)545301080064ULL),((void*)545302636032ULL),((void*)548073353216ULL));
stats[1639]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302651904ULL),((void*)545301086208ULL),((void*)545302639616ULL),((void*)548073345024ULL));
stats[1640]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545302753536ULL),((void*)545302747392ULL),((void*)545302623488ULL),((void*)545302651904ULL));
stats[1641]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545302639616ULL),((void*)545302645760ULL),((void*)545302747392ULL),((void*)545302623488ULL),((void*)545302651904ULL),((void*)545302753536ULL),((void*)545302632704ULL));
stats[1642]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545302747392ULL),((void*)545302639616ULL));
stats[1643]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302747392ULL),((void*)545302753536ULL));
stats[1644]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001643;}
stats[1645]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001644;}
{struct Submit submit={5,6000,0,3,0,0,18446743525099926528ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001644;stats[0]++;stats[1]+=3;}
stats[1646]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,1024UL))return 2001645;
stats[1647]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545302747392ULL),((void*)545300006656ULL),((void*)545302753536ULL),((void*)548073324544ULL));
stats[1648]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545302748416ULL),((void*)545302747392ULL),((void*)545302741248ULL));
stats[1649]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545300004864ULL),((void*)545302748416ULL),((void*)545302747392ULL));
stats[1650]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001649;}
stats[1651]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001650;}
{struct Submit submit={5,6000,0,3,0,0,18446743525099928576ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001650;stats[0]++;stats[1]+=3;}
stats[1652]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300005632ULL,6144UL))return 2001651;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301074688ULL),((void*)545300005632ULL),6144UL);
stats[1653]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747648ULL),((void*)545301074688ULL),((void*)545302747392ULL),((void*)548073316352ULL));
stats[1654]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302753792ULL),((void*)545302747648ULL));
stats[1655]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545302623488ULL),((void*)545302639616ULL),((void*)545302747648ULL),((void*)545302753792ULL),((void*)545302636544ULL),((void*)545302636288ULL));
stats[1656]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302747392ULL),((void*)545302623488ULL));
stats[1657]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545302747648ULL),value0);
stats[1658]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545302747904ULL));
stats[1659]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302629632ULL),((void*)545302623488ULL),((void*)545302747392ULL),((void*)545302607360ULL));
stats[1660]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302629632ULL),((void*)545302747392ULL));
stats[1661]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001660;}
stats[1662]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001661;}
{struct Submit submit={5,6000,0,3,0,0,18446743526662800384ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001661;stats[0]++;stats[1]+=3;}
stats[1663]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,8192UL))return 2001662;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),8192UL);
stats[1664]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545302629632ULL),((void*)545301075712ULL),((void*)545302747392ULL),((void*)548073283584ULL));
stats[1665]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545302747392ULL),((void*)545302629632ULL));
stats[1666]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547757862912ULL)(((void*)545302637824ULL),((void*)545302629632ULL),((void*)545302747392ULL),((void*)545302619648ULL),((void*)545930379264ULL),value0);
stats[1667]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545302629632ULL),((void*)545302637824ULL),((void*)545963409408ULL),((void*)545302747648ULL));
stats[1668]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302637824ULL),((void*)545302629632ULL));
stats[1669]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300004864ULL),((void*)545302637824ULL),((void*)545302619648ULL));
stats[1670]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001669;}
stats[1671]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001670;}
{struct Submit submit={5,6000,0,3,0,0,18446743526662802432ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001670;stats[0]++;stats[1]+=3;}
stats[1672]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300007168ULL,6144UL))return 2001671;
stats[1673]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302629632ULL),((void*)545300007168ULL),((void*)545302619648ULL),((void*)548073275392ULL));
stats[1674]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302747392ULL),((void*)545302629632ULL));
stats[1675]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545302635776ULL),((void*)545302623488ULL),((void*)545302629632ULL),((void*)545302747392ULL),((void*)545302613504ULL));
stats[1676]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302619648ULL),((void*)545302635776ULL));
stats[1677]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302623488ULL),((void*)545302635776ULL),((void*)545302619648ULL),((void*)545302610432ULL));
stats[1678]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302623488ULL),((void*)545302747392ULL));
stats[1679]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001678;}
stats[1680]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001679;}
{struct Submit submit={5,6000,0,3,0,0,18446743526662804480ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001679;stats[0]++;stats[1]+=3;}
stats[1681]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,98304UL))return 2001680;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),98304UL);
stats[1682]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545302641920ULL),((void*)545301075712ULL),((void*)545302747392ULL),((void*)548111253504ULL));
stats[1683]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545302142976ULL),((void*)545302641920ULL));
stats[1684]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545302192128ULL),((void*)545302641920ULL));
stats[1685]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545302641920ULL),((void*)545302142976ULL),((void*)545302192128ULL),((void*)545302747904ULL));
stats[1686]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545302691072ULL),((void*)545302641920ULL));
stats[1687]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545302707456ULL),((void*)545302641920ULL));
stats[1688]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545302723840ULL),((void*)545302641920ULL));
stats[1689]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302641920ULL),((void*)545302691072ULL));
stats[1690]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302658304ULL),((void*)545302707456ULL));
stats[1691]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302674688ULL),((void*)545302723840ULL));
stats[1692]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302641920ULL),((void*)545302619648ULL));
stats[1693]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300009216ULL),((void*)545302658304ULL),((void*)545302619904ULL));
stats[1694]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300013568ULL),((void*)545302674688ULL),((void*)545302747392ULL));
stats[1695]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001694;}
stats[1696]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001695;}
stats[1697]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001696;}
stats[1698]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001697;}
{struct Submit submit={5,6000,0,3,0,0,18446743526662806528ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001697;stats[0]++;stats[1]+=3;}
stats[1699]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300009216ULL)[r];unsigned b=((const unsigned*)545300009216ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001698;}
{struct Submit submit={5,6000,0,3,0,0,18446743526662808576ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001698;stats[0]++;stats[1]+=3;}
stats[1700]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300013568ULL)[r];unsigned b=((const unsigned*)545300013568ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001699;}
{struct Submit submit={5,6000,0,3,0,0,18446743526662810624ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001699;stats[0]++;stats[1]+=3;}
stats[1701]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300017920ULL,6144UL))return 2001700;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301073920ULL),((void*)545300017920ULL),6144UL);
stats[1702]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300024064ULL,6144UL))return 2001701;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301080064ULL),((void*)545300024064ULL),6144UL);
stats[1703]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300030208ULL,6144UL))return 2001702;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301086208ULL),((void*)545300030208ULL),6144UL);
stats[1704]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747648ULL),((void*)545301073920ULL),((void*)545302619648ULL),((void*)548073308160ULL));
stats[1705]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302607360ULL),((void*)545301080064ULL),((void*)545302619904ULL),((void*)548073299968ULL));
stats[1706]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302623488ULL),((void*)545301086208ULL),((void*)545302747392ULL),((void*)548073291776ULL));
stats[1707]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545302753792ULL),((void*)545302747648ULL),((void*)545302607360ULL),((void*)545302623488ULL));
stats[1708]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545302629632ULL),((void*)545302635776ULL),((void*)545302747648ULL),((void*)545302607360ULL),((void*)545302623488ULL),((void*)545302753792ULL),((void*)545302616576ULL));
stats[1709]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545302623488ULL),((void*)545302629632ULL));
stats[1710]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302623488ULL),((void*)545302747392ULL));
stats[1711]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001710;}
stats[1712]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001711;}
{struct Submit submit={5,6000,0,3,0,0,18446743526662812672ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001711;stats[0]++;stats[1]+=3;}
stats[1713]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,1024UL))return 2001712;
stats[1714]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545302623488ULL),((void*)545300006656ULL),((void*)545302747392ULL),((void*)548073271296ULL));
stats[1715]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545302624512ULL),((void*)545302623488ULL),((void*)545302742272ULL));
stats[1716]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545300004864ULL),((void*)545302624512ULL),((void*)545302623488ULL));
stats[1717]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001716;}
stats[1718]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001717;}
{struct Submit submit={5,6000,0,3,0,0,18446743526662814720ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001717;stats[0]++;stats[1]+=3;}
stats[1719]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300005632ULL,6144UL))return 2001718;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301074688ULL),((void*)545300005632ULL),6144UL);
stats[1720]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747392ULL),((void*)545301074688ULL),((void*)545302623488ULL),((void*)548073263104ULL));
stats[1721]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302753536ULL),((void*)545302747392ULL));
stats[1722]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545302623488ULL),((void*)545302629632ULL),((void*)545302747392ULL),((void*)545302753536ULL),((void*)545302620416ULL),((void*)545302620160ULL));
stats[1723]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302747392ULL),((void*)545302623488ULL));
stats[1724]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545302747648ULL),value0);
stats[1725]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545302747904ULL));
stats[1726]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302607360ULL),((void*)545302623488ULL),((void*)545302747392ULL),((void*)545302591232ULL));
stats[1727]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302607360ULL),((void*)545302747392ULL));
stats[1728]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001727;}
stats[1729]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001728;}
{struct Submit submit={5,6000,0,3,0,0,18446743526662816768ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001728;stats[0]++;stats[1]+=3;}
stats[1730]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,8192UL))return 2001729;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),8192UL);
stats[1731]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545302607360ULL),((void*)545301075712ULL),((void*)545302747392ULL),((void*)548073230336ULL));
stats[1732]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545302747392ULL),((void*)545302607360ULL));
stats[1733]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547757862912ULL)(((void*)545302629632ULL),((void*)545302607360ULL),((void*)545302747392ULL),((void*)545302603520ULL),((void*)545930379264ULL),value0);
stats[1734]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545302607360ULL),((void*)545302629632ULL),((void*)545963409408ULL),((void*)545302747648ULL));
stats[1735]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302629632ULL),((void*)545302607360ULL));
stats[1736]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300004864ULL),((void*)545302629632ULL),((void*)545302603520ULL));
stats[1737]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001736;}
stats[1738]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001737;}
{struct Submit submit={5,6000,0,3,0,0,18446743526662818816ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001737;stats[0]++;stats[1]+=3;}
stats[1739]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300007168ULL,6144UL))return 2001738;
stats[1740]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302607360ULL),((void*)545300007168ULL),((void*)545302603520ULL),((void*)548073222144ULL));
stats[1741]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302747392ULL),((void*)545302607360ULL));
stats[1742]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545302613504ULL),((void*)545302623488ULL),((void*)545302607360ULL),((void*)545302747392ULL),((void*)545302597376ULL));
stats[1743]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302603520ULL),((void*)545302613504ULL));
stats[1744]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302607360ULL),((void*)545302613504ULL),((void*)545302603520ULL),((void*)545302594304ULL));
stats[1745]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302607360ULL),((void*)545302747392ULL));
stats[1746]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001745;}
stats[1747]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001746;}
{struct Submit submit={5,6000,0,3,0,0,18446743526662820864ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001746;stats[0]++;stats[1]+=3;}
stats[1748]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,98304UL))return 2001747;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),98304UL);
stats[1749]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545302619648ULL),((void*)545301075712ULL),((void*)545302747392ULL),((void*)548111155200ULL));
stats[1750]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545302142976ULL),((void*)545302619648ULL));
stats[1751]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545302192128ULL),((void*)545302619648ULL));
stats[1752]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545302619648ULL),((void*)545302142976ULL),((void*)545302192128ULL),((void*)545302747904ULL));
stats[1753]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545302668800ULL),((void*)545302619648ULL));
stats[1754]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545302685184ULL),((void*)545302619648ULL));
stats[1755]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545302701568ULL),((void*)545302619648ULL));
stats[1756]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302717952ULL),((void*)545302668800ULL));
stats[1757]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302619648ULL),((void*)545302685184ULL));
stats[1758]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302636032ULL),((void*)545302701568ULL));
stats[1759]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302717952ULL),((void*)545302603520ULL));
stats[1760]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300009216ULL),((void*)545302619648ULL),((void*)545302603776ULL));
stats[1761]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300013568ULL),((void*)545302636032ULL),((void*)545302607360ULL));
stats[1762]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001761;}
stats[1763]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001762;}
stats[1764]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001763;}
stats[1765]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001764;}
{struct Submit submit={5,6000,0,3,0,0,18446743526662822912ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001764;stats[0]++;stats[1]+=3;}
stats[1766]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300009216ULL)[r];unsigned b=((const unsigned*)545300009216ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001765;}
{struct Submit submit={5,6000,0,3,0,0,18446743526662824960ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001765;stats[0]++;stats[1]+=3;}
stats[1767]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300013568ULL)[r];unsigned b=((const unsigned*)545300013568ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001766;}
{struct Submit submit={5,6000,0,3,0,0,18446743526662827008ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001766;stats[0]++;stats[1]+=3;}
stats[1768]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300017920ULL,6144UL))return 2001767;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301073920ULL),((void*)545300017920ULL),6144UL);
stats[1769]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300024064ULL,6144UL))return 2001768;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301080064ULL),((void*)545300024064ULL),6144UL);
stats[1770]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300030208ULL,6144UL))return 2001769;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301086208ULL),((void*)545300030208ULL),6144UL);
stats[1771]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747392ULL),((void*)545301073920ULL),((void*)545302603520ULL),((void*)548073254912ULL));
stats[1772]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302591232ULL),((void*)545301080064ULL),((void*)545302603776ULL),((void*)548073246720ULL));
stats[1773]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302619648ULL),((void*)545301086208ULL),((void*)545302607360ULL),((void*)548073238528ULL));
stats[1774]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545302753536ULL),((void*)545302747392ULL),((void*)545302591232ULL),((void*)545302619648ULL));
stats[1775]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545302607360ULL),((void*)545302613504ULL),((void*)545302747392ULL),((void*)545302591232ULL),((void*)545302619648ULL),((void*)545302753536ULL),((void*)545302600448ULL));
stats[1776]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545302747392ULL),((void*)545302607360ULL));
stats[1777]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302747392ULL),((void*)545302753536ULL));
stats[1778]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001777;}
stats[1779]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001778;}
{struct Submit submit={5,6000,0,3,0,0,18446743526662829056ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001778;stats[0]++;stats[1]+=3;}
stats[1780]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,1024UL))return 2001779;
stats[1781]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545302747392ULL),((void*)545300006656ULL),((void*)545302753536ULL),((void*)548072824832ULL));
stats[1782]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545302748416ULL),((void*)545302747392ULL),((void*)545302743296ULL));
stats[1783]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545300004864ULL),((void*)545302748416ULL),((void*)545302747392ULL));
stats[1784]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001783;}
stats[1785]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001784;}
{struct Submit submit={5,6000,0,3,0,0,18446743526662831104ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001784;stats[0]++;stats[1]+=3;}
stats[1786]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300005632ULL,6144UL))return 2001785;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301074688ULL),((void*)545300005632ULL),6144UL);
stats[1787]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747648ULL),((void*)545301074688ULL),((void*)545302747392ULL),((void*)548072816640ULL));
stats[1788]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302753792ULL),((void*)545302747648ULL));
stats[1789]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545302591232ULL),((void*)545302607360ULL),((void*)545302747648ULL),((void*)545302753792ULL),((void*)545302604288ULL),((void*)545302604032ULL));
stats[1790]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302747392ULL),((void*)545302591232ULL));
stats[1791]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545302747648ULL),value0);
stats[1792]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545302747904ULL));
stats[1793]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302597376ULL),((void*)545302591232ULL),((void*)545302747392ULL),((void*)545302575104ULL));
stats[1794]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302597376ULL),((void*)545302747392ULL));
stats[1795]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001794;}
stats[1796]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001795;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225333760ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001795;stats[0]++;stats[1]+=3;}
stats[1797]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,8192UL))return 2001796;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),8192UL);
stats[1798]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545302597376ULL),((void*)545301075712ULL),((void*)545302747392ULL),((void*)548072783872ULL));
stats[1799]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545302747392ULL),((void*)545302597376ULL));
stats[1800]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547757862912ULL)(((void*)545302605568ULL),((void*)545302597376ULL),((void*)545302747392ULL),((void*)545302587392ULL),((void*)545930379264ULL),value0);
stats[1801]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545302597376ULL),((void*)545302605568ULL),((void*)545963409408ULL),((void*)545302747648ULL));
stats[1802]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302605568ULL),((void*)545302597376ULL));
stats[1803]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300004864ULL),((void*)545302605568ULL),((void*)545302587392ULL));
stats[1804]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001803;}
stats[1805]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001804;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225335808ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001804;stats[0]++;stats[1]+=3;}
stats[1806]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300007168ULL,6144UL))return 2001805;
stats[1807]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302597376ULL),((void*)545300007168ULL),((void*)545302587392ULL),((void*)548072775680ULL));
stats[1808]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302747392ULL),((void*)545302597376ULL));
stats[1809]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545302603520ULL),((void*)545302591232ULL),((void*)545302597376ULL),((void*)545302747392ULL),((void*)545302581248ULL));
stats[1810]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302587392ULL),((void*)545302603520ULL));
stats[1811]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302591232ULL),((void*)545302603520ULL),((void*)545302587392ULL),((void*)545302578176ULL));
stats[1812]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302591232ULL),((void*)545302747392ULL));
stats[1813]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001812;}
stats[1814]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001813;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225337856ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001813;stats[0]++;stats[1]+=3;}
stats[1815]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,98304UL))return 2001814;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),98304UL);
stats[1816]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545302609664ULL),((void*)545301075712ULL),((void*)545302747392ULL),((void*)548111056896ULL));
stats[1817]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545302142976ULL),((void*)545302609664ULL));
stats[1818]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545302192128ULL),((void*)545302609664ULL));
stats[1819]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545302609664ULL),((void*)545302142976ULL),((void*)545302192128ULL),((void*)545302747904ULL));
stats[1820]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545302658816ULL),((void*)545302609664ULL));
stats[1821]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545302675200ULL),((void*)545302609664ULL));
stats[1822]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545302691584ULL),((void*)545302609664ULL));
stats[1823]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302707968ULL),((void*)545302658816ULL));
stats[1824]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302724352ULL),((void*)545302675200ULL));
stats[1825]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302609664ULL),((void*)545302691584ULL));
stats[1826]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302707968ULL),((void*)545302587392ULL));
stats[1827]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300009216ULL),((void*)545302724352ULL),((void*)545302587648ULL));
stats[1828]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300013568ULL),((void*)545302609664ULL),((void*)545302747392ULL));
stats[1829]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001828;}
stats[1830]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001829;}
stats[1831]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001830;}
stats[1832]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001831;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225339904ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001831;stats[0]++;stats[1]+=3;}
stats[1833]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300009216ULL)[r];unsigned b=((const unsigned*)545300009216ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001832;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225341952ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001832;stats[0]++;stats[1]+=3;}
stats[1834]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300013568ULL)[r];unsigned b=((const unsigned*)545300013568ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001833;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225344000ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001833;stats[0]++;stats[1]+=3;}
stats[1835]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300017920ULL,6144UL))return 2001834;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301073920ULL),((void*)545300017920ULL),6144UL);
stats[1836]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300024064ULL,6144UL))return 2001835;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301080064ULL),((void*)545300024064ULL),6144UL);
stats[1837]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300030208ULL,6144UL))return 2001836;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301086208ULL),((void*)545300030208ULL),6144UL);
stats[1838]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747648ULL),((void*)545301073920ULL),((void*)545302587392ULL),((void*)548072808448ULL));
stats[1839]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302575104ULL),((void*)545301080064ULL),((void*)545302587648ULL),((void*)548072800256ULL));
stats[1840]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302591232ULL),((void*)545301086208ULL),((void*)545302747392ULL),((void*)548072792064ULL));
stats[1841]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545302753792ULL),((void*)545302747648ULL),((void*)545302575104ULL),((void*)545302591232ULL));
stats[1842]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545302597376ULL),((void*)545302603520ULL),((void*)545302747648ULL),((void*)545302575104ULL),((void*)545302591232ULL),((void*)545302753792ULL),((void*)545302584320ULL));
stats[1843]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545302591232ULL),((void*)545302597376ULL));
stats[1844]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302591232ULL),((void*)545302747392ULL));
stats[1845]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001844;}
stats[1846]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001845;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225346048ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001845;stats[0]++;stats[1]+=3;}
stats[1847]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,1024UL))return 2001846;
stats[1848]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545302591232ULL),((void*)545300006656ULL),((void*)545302747392ULL),((void*)548072771584ULL));
stats[1849]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545302592256ULL),((void*)545302591232ULL),((void*)545302744320ULL));
stats[1850]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545300004864ULL),((void*)545302592256ULL),((void*)545302591232ULL));
stats[1851]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001850;}
stats[1852]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001851;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225348096ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001851;stats[0]++;stats[1]+=3;}
stats[1853]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300005632ULL,6144UL))return 2001852;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301074688ULL),((void*)545300005632ULL),6144UL);
stats[1854]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747392ULL),((void*)545301074688ULL),((void*)545302591232ULL),((void*)548072763392ULL));
stats[1855]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302753536ULL),((void*)545302747392ULL));
stats[1856]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545302591232ULL),((void*)545302597376ULL),((void*)545302747392ULL),((void*)545302753536ULL),((void*)545302588160ULL),((void*)545302587904ULL));
stats[1857]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302747392ULL),((void*)545302591232ULL));
stats[1858]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545302747648ULL),value0);
stats[1859]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545302747904ULL));
stats[1860]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302575104ULL),((void*)545302591232ULL),((void*)545302747392ULL),((void*)545302558464ULL));
stats[1861]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302575104ULL),((void*)545302747392ULL));
stats[1862]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001861;}
stats[1863]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001862;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225350144ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001862;stats[0]++;stats[1]+=3;}
stats[1864]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,16384UL))return 2001863;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),16384UL);
stats[1865]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547578646528ULL)(((void*)545302597376ULL),((void*)545301075712ULL),((void*)545302747392ULL),((void*)548072722432ULL));
stats[1866]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547578642432ULL)(((void*)545302747392ULL),((void*)545302597376ULL));
stats[1867]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547578638336ULL)(((void*)545302613760ULL),((void*)545302597376ULL),((void*)545302747392ULL),((void*)545302570752ULL),((void*)545546043392ULL),value0);
stats[1868]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547788783616ULL)(((void*)545302597376ULL),((void*)545302613760ULL),((void*)545962360832ULL),((void*)545302747648ULL));
stats[1869]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302613760ULL),((void*)545302597376ULL));
stats[1870]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302613760ULL),((void*)545302747392ULL));
stats[1871]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001870;}
stats[1872]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001871;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225352192ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001871;stats[0]++;stats[1]+=3;}
stats[1873]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300009216ULL,6144UL))return 2001872;
stats[1874]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302575104ULL),((void*)545300009216ULL),((void*)545302747392ULL),((void*)548072714240ULL));
stats[1875]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302747392ULL),((void*)545302575104ULL));
stats[1876]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545302581248ULL),((void*)545302591232ULL),((void*)545302575104ULL),((void*)545302747392ULL),((void*)545302564608ULL));
stats[1877]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302747392ULL),((void*)545302581248ULL));
stats[1878]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302575104ULL),((void*)545302581248ULL),((void*)545302747392ULL),((void*)545302561536ULL));
stats[1879]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302575104ULL),((void*)545302747392ULL));
stats[1880]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001879;}
stats[1881]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001880;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225354240ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001880;stats[0]++;stats[1]+=3;}
stats[1882]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,98304UL))return 2001881;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),98304UL);
stats[1883]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545302587392ULL),((void*)545301075712ULL),((void*)545302747392ULL),((void*)548110958592ULL));
stats[1884]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545302685696ULL),((void*)545302587392ULL));
stats[1885]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545302142976ULL),((void*)545302587392ULL));
stats[1886]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545302587392ULL),((void*)545302685696ULL),((void*)545302142976ULL),((void*)545302747904ULL));
stats[1887]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545302636544ULL),((void*)545302587392ULL));
stats[1888]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545302652928ULL),((void*)545302587392ULL));
stats[1889]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545302669312ULL),((void*)545302587392ULL));
stats[1890]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302587392ULL),((void*)545302636544ULL));
stats[1891]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302603776ULL),((void*)545302652928ULL));
stats[1892]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302620160ULL),((void*)545302669312ULL));
stats[1893]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302587392ULL),((void*)545302570752ULL));
stats[1894]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300009216ULL),((void*)545302603776ULL),((void*)545302571008ULL));
stats[1895]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300013568ULL),((void*)545302620160ULL),((void*)545302571264ULL));
stats[1896]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001895;}
stats[1897]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001896;}
stats[1898]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001897;}
stats[1899]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001898;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225356288ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001898;stats[0]++;stats[1]+=3;}
stats[1900]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300009216ULL)[r];unsigned b=((const unsigned*)545300009216ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001899;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225358336ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001899;stats[0]++;stats[1]+=3;}
stats[1901]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300013568ULL)[r];unsigned b=((const unsigned*)545300013568ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001900;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225360384ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001900;stats[0]++;stats[1]+=3;}
stats[1902]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300017920ULL,6144UL))return 2001901;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301073920ULL),((void*)545300017920ULL),6144UL);
stats[1903]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300024064ULL,6144UL))return 2001902;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301080064ULL),((void*)545300024064ULL),6144UL);
stats[1904]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300030208ULL,6144UL))return 2001903;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301086208ULL),((void*)545300030208ULL),6144UL);
stats[1905]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302575104ULL),((void*)545301073920ULL),((void*)545302570752ULL),((void*)548072755200ULL));
stats[1906]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747392ULL),((void*)545301080064ULL),((void*)545302571008ULL),((void*)548072747008ULL));
stats[1907]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302558464ULL),((void*)545301086208ULL),((void*)545302571264ULL),((void*)548072738816ULL));
stats[1908]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545302753536ULL),((void*)545302575104ULL),((void*)545302747392ULL),((void*)545302558464ULL));
stats[1909]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545302587392ULL),((void*)545302581248ULL),((void*)545302575104ULL),((void*)545302747392ULL),((void*)545302558464ULL),((void*)545302753536ULL),((void*)545302567680ULL));
stats[1910]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545302747392ULL),((void*)545302587392ULL));
stats[1911]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302747392ULL),((void*)545302753536ULL));
stats[1912]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001911;}
stats[1913]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001912;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225362432ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001912;stats[0]++;stats[1]+=3;}
stats[1914]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,1024UL))return 2001913;
stats[1915]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545302747392ULL),((void*)545300006656ULL),((void*)545302753536ULL),((void*)548072710144ULL));
stats[1916]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545302748416ULL),((void*)545302747392ULL),((void*)545302745344ULL));
stats[1917]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545300004864ULL),((void*)545302748416ULL),((void*)545302747392ULL));
stats[1918]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001917;}
stats[1919]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001918;}
{struct Submit submit={5,6000,0,3,0,0,18446743525225364480ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001918;stats[0]++;stats[1]+=3;}
stats[1920]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300005632ULL,6144UL))return 2001919;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301074688ULL),((void*)545300005632ULL),6144UL);
stats[1921]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747648ULL),((void*)545301074688ULL),((void*)545302747392ULL),((void*)548072701952ULL));
stats[1922]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302753792ULL),((void*)545302747648ULL));
stats[1923]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545302575104ULL),((void*)545302587392ULL),((void*)545302747648ULL),((void*)545302753792ULL),((void*)545302572032ULL),((void*)545302571776ULL));
stats[1924]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302747392ULL),((void*)545302575104ULL));
stats[1925]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545302747648ULL),value0);
stats[1926]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545302747904ULL));
stats[1927]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302558464ULL),((void*)545302575104ULL),((void*)545302747392ULL),((void*)545302542336ULL));
stats[1928]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302558464ULL),((void*)545302747392ULL));
stats[1929]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001928;}
stats[1930]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001929;}
{struct Submit submit={5,6000,0,3,0,0,18446743524738565120ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001929;stats[0]++;stats[1]+=3;}
stats[1931]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,8192UL))return 2001930;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),8192UL);
stats[1932]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545302558464ULL),((void*)545301075712ULL),((void*)545302747392ULL),((void*)548072669184ULL));
stats[1933]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545302747392ULL),((void*)545302558464ULL));
stats[1934]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547757862912ULL)(((void*)545302566656ULL),((void*)545302558464ULL),((void*)545302747392ULL),((void*)545302554624ULL),((void*)545930379264ULL),value0);
stats[1935]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545302558464ULL),((void*)545302566656ULL),((void*)545963409408ULL),((void*)545302747648ULL));
stats[1936]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302566656ULL),((void*)545302558464ULL));
stats[1937]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300004864ULL),((void*)545302566656ULL),((void*)545302574848ULL));
stats[1938]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001937;}
stats[1939]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001938;}
{struct Submit submit={5,6000,0,3,0,0,18446743524738567168ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001938;stats[0]++;stats[1]+=3;}
stats[1940]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300007168ULL,6144UL))return 2001939;
stats[1941]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302558464ULL),((void*)545300007168ULL),((void*)545302574848ULL),((void*)548072660992ULL));
stats[1942]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302554624ULL),((void*)545302558464ULL));
stats[1943]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545302564608ULL),((void*)545302575104ULL),((void*)545302558464ULL),((void*)545302554624ULL),((void*)545302548480ULL));
stats[1944]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302747392ULL),((void*)545302564608ULL));
stats[1945]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302558464ULL),((void*)545302564608ULL),((void*)545302747392ULL),((void*)545302545408ULL));
stats[1946]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302558464ULL),((void*)545302554624ULL));
stats[1947]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001946;}
stats[1948]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001947;}
{struct Submit submit={5,6000,0,3,0,0,18446743524738569216ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001947;stats[0]++;stats[1]+=3;}
stats[1949]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,98304UL))return 2001948;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),98304UL);
stats[1950]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545302570752ULL),((void*)545301075712ULL),((void*)545302554624ULL),((void*)548110860288ULL));
stats[1951]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545302669056ULL),((void*)545302570752ULL));
stats[1952]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545302142976ULL),((void*)545302570752ULL));
stats[1953]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545302570752ULL),((void*)545302669056ULL),((void*)545302142976ULL),((void*)545302747904ULL));
stats[1954]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545302619904ULL),((void*)545302570752ULL));
stats[1955]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545302636288ULL),((void*)545302570752ULL));
stats[1956]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545302652672ULL),((void*)545302570752ULL));
stats[1957]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302570752ULL),((void*)545302619904ULL));
stats[1958]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302587136ULL),((void*)545302636288ULL));
stats[1959]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302603520ULL),((void*)545302652672ULL));
stats[1960]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302570752ULL),((void*)545302554624ULL));
stats[1961]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300009216ULL),((void*)545302587136ULL),((void*)545302554880ULL));
stats[1962]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300013568ULL),((void*)545302603520ULL),((void*)545302558464ULL));
stats[1963]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001962;}
stats[1964]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001963;}
stats[1965]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001964;}
stats[1966]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001965;}
{struct Submit submit={5,6000,0,3,0,0,18446743524738571264ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001965;stats[0]++;stats[1]+=3;}
stats[1967]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300009216ULL)[r];unsigned b=((const unsigned*)545300009216ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001966;}
{struct Submit submit={5,6000,0,3,0,0,18446743524738573312ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001966;stats[0]++;stats[1]+=3;}
stats[1968]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300013568ULL)[r];unsigned b=((const unsigned*)545300013568ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001967;}
{struct Submit submit={5,6000,0,3,0,0,18446743524738575360ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001967;stats[0]++;stats[1]+=3;}
stats[1969]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300017920ULL,6144UL))return 2001968;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301073920ULL),((void*)545300017920ULL),6144UL);
stats[1970]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300024064ULL,6144UL))return 2001969;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301080064ULL),((void*)545300024064ULL),6144UL);
stats[1971]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300030208ULL,6144UL))return 2001970;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301086208ULL),((void*)545300030208ULL),6144UL);
stats[1972]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302747392ULL),((void*)545301073920ULL),((void*)545302554624ULL),((void*)548072693760ULL));
stats[1973]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302542336ULL),((void*)545301080064ULL),((void*)545302554880ULL),((void*)548072685568ULL));
stats[1974]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302570752ULL),((void*)545301086208ULL),((void*)545302558464ULL),((void*)548072677376ULL));
stats[1975]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545302753536ULL),((void*)545302747392ULL),((void*)545302542336ULL),((void*)545302570752ULL));
stats[1976]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545302558464ULL),((void*)545302564608ULL),((void*)545302747392ULL),((void*)545302542336ULL),((void*)545302570752ULL),((void*)545302753536ULL),((void*)545302551552ULL));
stats[1977]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545302747392ULL),((void*)545302558464ULL));
stats[1978]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302747392ULL),((void*)545302753536ULL));
stats[1979]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001978;}
stats[1980]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001979;}
{struct Submit submit={5,6000,0,3,0,0,18446743524738577408ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001979;stats[0]++;stats[1]+=3;}
stats[1981]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,1024UL))return 2001980;
stats[1982]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545302747392ULL),((void*)545300006656ULL),((void*)545302753536ULL),((void*)548072656896ULL));
stats[1983]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545302748416ULL),((void*)545302747392ULL),((void*)545302746368ULL));
stats[1984]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545300004864ULL),((void*)545302748416ULL),((void*)545302749440ULL));
stats[1985]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001984;}
stats[1986]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001985;}
{struct Submit submit={5,6000,0,3,0,0,18446743524738579456ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001985;stats[0]++;stats[1]+=3;}
stats[1987]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300005632ULL,6144UL))return 2001986;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301074688ULL),((void*)545300005632ULL),6144UL);
stats[1988]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302542336ULL),((void*)545301074688ULL),((void*)545302749440ULL),((void*)548072648704ULL));
stats[1989]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302548480ULL),((void*)545302542336ULL));
stats[1990]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545302548736ULL),((void*)545302558464ULL),((void*)545302542336ULL),((void*)545302548480ULL),((void*)545302555392ULL),((void*)545302555136ULL));
stats[1991]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302542336ULL),((void*)545302548736ULL));
stats[1992]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545302542592ULL),value0);
stats[1993]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545302542848ULL));
stats[1994]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302554880ULL),((void*)545302548736ULL),((void*)545302542336ULL),((void*)545302526208ULL));
stats[1995]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302554880ULL),((void*)545302542336ULL));
stats[1996]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001995;}
stats[1997]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001996;}
{struct Submit submit={5,6000,0,3,0,0,18446743524738581504ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001996;stats[0]++;stats[1]+=3;}
stats[1998]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,8192UL))return 2001997;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),8192UL);
stats[1999]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545302554880ULL),((void*)545301075712ULL),((void*)545302542336ULL),((void*)548072615936ULL));
stats[2000]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545302542336ULL),((void*)545302554880ULL));
stats[2001]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547757862912ULL)(((void*)545302563072ULL),((void*)545302554880ULL),((void*)545302542336ULL),((void*)545302538496ULL),((void*)545930379264ULL),value0);
stats[2002]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545302554880ULL),((void*)545302563072ULL),((void*)545963409408ULL),((void*)545302542592ULL));
stats[2003]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302563072ULL),((void*)545302554880ULL));
stats[2004]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300004864ULL),((void*)545302563072ULL),((void*)545302538496ULL));
stats[2005]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002004;}
stats[2006]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002005;}
{struct Submit submit={5,6000,0,3,0,0,18446743524738583552ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002005;stats[0]++;stats[1]+=3;}
stats[2007]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300007168ULL,6144UL))return 2002006;
stats[2008]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302554880ULL),((void*)545300007168ULL),((void*)545302538496ULL),((void*)548072607744ULL));
stats[2009]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302542336ULL),((void*)545302554880ULL));
stats[2010]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545302561024ULL),((void*)545302548736ULL),((void*)545302554880ULL),((void*)545302542336ULL),((void*)545302532352ULL));
stats[2011]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302538496ULL),((void*)545302561024ULL));
stats[2012]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302543104ULL),((void*)545302561024ULL),((void*)545302538496ULL),((void*)545302529280ULL));
stats[2013]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302543104ULL),((void*)545302542336ULL));
stats[2014]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002013;}
stats[2015]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002014;}
{struct Submit submit={5,6000,0,3,0,0,18446743524738585600ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002014;stats[0]++;stats[1]+=3;}
stats[2016]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,98304UL))return 2002015;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),98304UL);
stats[2017]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545302567168ULL),((void*)545301075712ULL),((void*)545302542336ULL),((void*)548110761984ULL));
stats[2018]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545302665472ULL),((void*)545302567168ULL));
stats[2019]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545302142976ULL),((void*)545302567168ULL));
stats[2020]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545302567168ULL),((void*)545302665472ULL),((void*)545302142976ULL),((void*)545302542848ULL));
stats[2021]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545302542336ULL),((void*)545302567168ULL));
stats[2022]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545302616320ULL),((void*)545302567168ULL));
stats[2023]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545302632704ULL),((void*)545302567168ULL));
stats[2024]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302567168ULL),((void*)545302542336ULL));
stats[2025]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302542336ULL),((void*)545302616320ULL));
stats[2026]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302583552ULL),((void*)545302632704ULL));
stats[2027]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302567168ULL),((void*)545302538496ULL));
stats[2028]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300009216ULL),((void*)545302542336ULL),((void*)545302538752ULL));
stats[2029]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300013568ULL),((void*)545302583552ULL),((void*)545302526208ULL));
stats[2030]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002029;}
stats[2031]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002030;}
stats[2032]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002031;}
stats[2033]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002032;}
{struct Submit submit={5,6000,0,3,0,0,18446743524738587648ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002032;stats[0]++;stats[1]+=3;}
stats[2034]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300009216ULL)[r];unsigned b=((const unsigned*)545300009216ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002033;}
{struct Submit submit={5,6000,0,3,0,0,18446743524738589696ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002033;stats[0]++;stats[1]+=3;}
stats[2035]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300013568ULL)[r];unsigned b=((const unsigned*)545300013568ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002034;}
{struct Submit submit={5,6000,0,3,0,0,18446743524738591744ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002034;stats[0]++;stats[1]+=3;}
stats[2036]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300017920ULL,6144UL))return 2002035;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301073920ULL),((void*)545300017920ULL),6144UL);
stats[2037]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300024064ULL,6144UL))return 2002036;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301080064ULL),((void*)545300024064ULL),6144UL);
stats[2038]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300030208ULL,6144UL))return 2002037;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301086208ULL),((void*)545300030208ULL),6144UL);
stats[2039]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302526464ULL),((void*)545301073920ULL),((void*)545302538496ULL),((void*)548072640512ULL));
stats[2040]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302542336ULL),((void*)545301080064ULL),((void*)545302538752ULL),((void*)548072632320ULL));
stats[2041]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302548480ULL),((void*)545301086208ULL),((void*)545302526208ULL),((void*)548072624128ULL));
stats[2042]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545302526208ULL),((void*)545302526464ULL),((void*)545302542336ULL),((void*)545302548480ULL));
stats[2043]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545302554624ULL),((void*)545302561024ULL),((void*)545302526464ULL),((void*)545302542336ULL),((void*)545302548480ULL),((void*)545302526208ULL),((void*)545302535424ULL));
stats[2044]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545302542336ULL),((void*)545302554624ULL));
stats[2045]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302542336ULL),((void*)545302548480ULL));
stats[2046]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002045;}
stats[2047]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002046;}
{struct Submit submit={5,6000,0,3,0,0,18446743524738593792ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002046;stats[0]++;stats[1]+=3;}
stats[2048]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,1024UL))return 2002047;
stats[2049]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545302548736ULL),((void*)545300006656ULL),((void*)545302548480ULL),((void*)548072603648ULL));
stats[2050]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545302549760ULL),((void*)545302548736ULL),((void*)545302754048ULL));
stats[2051]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545300004864ULL),((void*)545302549760ULL),((void*)545302550784ULL));
stats[2052]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002051;}
stats[2053]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002052;}
{struct Submit submit={5,6000,0,3,0,0,18446743524738595840ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002052;stats[0]++;stats[1]+=3;}
stats[2054]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300005632ULL,6144UL))return 2002053;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301074688ULL),((void*)545300005632ULL),6144UL);
stats[2055]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302542336ULL),((void*)545301074688ULL),((void*)545302550784ULL),((void*)548072595456ULL));
stats[2056]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302548480ULL),((void*)545302542336ULL));
stats[2057]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545302526208ULL),((void*)545302554624ULL),((void*)545302542336ULL),((void*)545302548480ULL),((void*)545302539264ULL),((void*)545302539008ULL));
stats[2058]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302532352ULL),((void*)545302526208ULL));
stats[2059]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545302532608ULL),value0);
stats[2060]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545302532864ULL));
stats[2061]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302533120ULL),((void*)545302526208ULL),((void*)545302532352ULL),((void*)545302510080ULL));
stats[2062]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302533120ULL),((void*)545302532352ULL));
stats[2063]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002062;}
stats[2064]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002063;}
{struct Submit submit={5,6000,0,3,0,0,18446743526275253248ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002063;stats[0]++;stats[1]+=3;}
stats[2065]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,8192UL))return 2002064;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),8192UL);
stats[2066]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545302533120ULL),((void*)545301075712ULL),((void*)545302532352ULL),((void*)548072562688ULL));
stats[2067]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545302532352ULL),((void*)545302533120ULL));
stats[2068]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547757862912ULL)(((void*)545302541312ULL),((void*)545302533120ULL),((void*)545302532352ULL),((void*)545302522368ULL),((void*)545930379264ULL),value0);
stats[2069]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545302533120ULL),((void*)545302541312ULL),((void*)545963409408ULL),((void*)545302532608ULL));
stats[2070]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302541312ULL),((void*)545302533120ULL));
stats[2071]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300004864ULL),((void*)545302541312ULL),((void*)545302522368ULL));
stats[2072]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002071;}
stats[2073]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002072;}
{struct Submit submit={5,6000,0,3,0,0,18446743526275255296ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002072;stats[0]++;stats[1]+=3;}
stats[2074]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300007168ULL,6144UL))return 2002073;
stats[2075]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302533120ULL),((void*)545300007168ULL),((void*)545302522368ULL),((void*)548072554496ULL));
stats[2076]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302532352ULL),((void*)545302533120ULL));
stats[2077]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545302539264ULL),((void*)545302526208ULL),((void*)545302533120ULL),((void*)545302532352ULL),((void*)545302516224ULL));
stats[2078]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302522368ULL),((void*)545302539264ULL));
stats[2079]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302533120ULL),((void*)545302539264ULL),((void*)545302522368ULL),((void*)545302513152ULL));
stats[2080]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302533120ULL),((void*)545302522368ULL));
stats[2081]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002080;}
stats[2082]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002081;}
{struct Submit submit={5,6000,0,3,0,0,18446743526275257344ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002081;stats[0]++;stats[1]+=3;}
stats[2083]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,98304UL))return 2002082;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),98304UL);
stats[2084]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545302545408ULL),((void*)545301075712ULL),((void*)545302522368ULL),((void*)548074745856ULL));
stats[2085]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545302643712ULL),((void*)545302545408ULL));
stats[2086]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545302692864ULL),((void*)545302545408ULL));
stats[2087]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545302545408ULL),((void*)545302643712ULL),((void*)545302692864ULL),((void*)545302532864ULL));
stats[2088]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545302594560ULL),((void*)545302545408ULL));
stats[2089]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545302610944ULL),((void*)545302545408ULL));
stats[2090]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545302627328ULL),((void*)545302545408ULL));
stats[2091]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302545408ULL),((void*)545302594560ULL));
stats[2092]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302561792ULL),((void*)545302610944ULL));
stats[2093]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302578176ULL),((void*)545302627328ULL));
stats[2094]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302545408ULL),((void*)545302522368ULL));
stats[2095]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300009216ULL),((void*)545302561792ULL),((void*)545302522624ULL));
stats[2096]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300013568ULL),((void*)545302578176ULL),((void*)545302510080ULL));
stats[2097]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002096;}
stats[2098]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002097;}
stats[2099]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002098;}
stats[2100]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002099;}
{struct Submit submit={5,6000,0,3,0,0,18446743526275259392ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002099;stats[0]++;stats[1]+=3;}
stats[2101]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300009216ULL)[r];unsigned b=((const unsigned*)545300009216ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002100;}
{struct Submit submit={5,6000,0,3,0,0,18446743526275261440ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002100;stats[0]++;stats[1]+=3;}
stats[2102]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300013568ULL)[r];unsigned b=((const unsigned*)545300013568ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002101;}
{struct Submit submit={5,6000,0,3,0,0,18446743526275263488ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002101;stats[0]++;stats[1]+=3;}
stats[2103]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300017920ULL,6144UL))return 2002102;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301073920ULL),((void*)545300017920ULL),6144UL);
stats[2104]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300024064ULL,6144UL))return 2002103;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301080064ULL),((void*)545300024064ULL),6144UL);
stats[2105]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300030208ULL,6144UL))return 2002104;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301086208ULL),((void*)545300030208ULL),6144UL);
stats[2106]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302510336ULL),((void*)545301073920ULL),((void*)545302522368ULL),((void*)548072587264ULL));
stats[2107]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302526208ULL),((void*)545301080064ULL),((void*)545302522624ULL),((void*)548072579072ULL));
stats[2108]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302532352ULL),((void*)545301086208ULL),((void*)545302510080ULL),((void*)548072570880ULL));
stats[2109]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545302510080ULL),((void*)545302510336ULL),((void*)545302526208ULL),((void*)545302532352ULL));
stats[2110]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545302545408ULL),((void*)545302539264ULL),((void*)545302510336ULL),((void*)545302526208ULL),((void*)545302532352ULL),((void*)545302510080ULL),((void*)545302519296ULL));
stats[2111]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545302510080ULL),((void*)545302545408ULL));
stats[2112]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302510080ULL),((void*)545302516224ULL));
stats[2113]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002112;}
stats[2114]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002113;}
{struct Submit submit={5,6000,0,3,0,0,18446743526275265536ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002113;stats[0]++;stats[1]+=3;}
stats[2115]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,1024UL))return 2002114;
stats[2116]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545302510080ULL),((void*)545300006656ULL),((void*)545302516224ULL),((void*)548072550400ULL));
stats[2117]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545302511104ULL),((void*)545302510080ULL),((void*)545302755072ULL));
stats[2118]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545300004864ULL),((void*)545302511104ULL),((void*)545302510080ULL));
stats[2119]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002118;}
stats[2120]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002119;}
{struct Submit submit={5,6000,0,3,0,0,18446743526275267584ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002119;stats[0]++;stats[1]+=3;}
stats[2121]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300005632ULL,6144UL))return 2002120;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301074688ULL),((void*)545300005632ULL),6144UL);
stats[2122]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302510336ULL),((void*)545301074688ULL),((void*)545302510080ULL),((void*)548072542208ULL));
stats[2123]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302510080ULL),((void*)545302510336ULL));
stats[2124]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545302516480ULL),((void*)545302545408ULL),((void*)545302510336ULL),((void*)545302510080ULL),((void*)545302523136ULL),((void*)545302522880ULL));
stats[2125]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302510080ULL),((void*)545302516480ULL));
stats[2126]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545302510336ULL),value0);
stats[2127]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545302510592ULL));
stats[2128]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302522624ULL),((void*)545302516480ULL),((void*)545302510080ULL),((void*)545302493952ULL));
stats[2129]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302522624ULL),((void*)545302510080ULL));
stats[2130]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002129;}
stats[2131]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002130;}
{struct Submit submit={5,6000,0,3,0,0,18446743526275269632ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002130;stats[0]++;stats[1]+=3;}
stats[2132]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,8192UL))return 2002131;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),8192UL);
stats[2133]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545302522624ULL),((void*)545301075712ULL),((void*)545302510080ULL),((void*)548072509440ULL));
stats[2134]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545302510080ULL),((void*)545302522624ULL));
stats[2135]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547757862912ULL)(((void*)545302530816ULL),((void*)545302522624ULL),((void*)545302510080ULL),((void*)545302506240ULL),((void*)545930379264ULL),value0);
stats[2136]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545302522624ULL),((void*)545302530816ULL),((void*)545963409408ULL),((void*)545302510336ULL));
stats[2137]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302530816ULL),((void*)545302522624ULL));
stats[2138]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300004864ULL),((void*)545302530816ULL),((void*)545302506240ULL));
stats[2139]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002138;}
stats[2140]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002139;}
{struct Submit submit={5,6000,0,3,0,0,18446743526275271680ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002139;stats[0]++;stats[1]+=3;}
stats[2141]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300007168ULL,6144UL))return 2002140;
stats[2142]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302522624ULL),((void*)545300007168ULL),((void*)545302506240ULL),((void*)548072501248ULL));
stats[2143]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302510080ULL),((void*)545302522624ULL));
stats[2144]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545302528768ULL),((void*)545302516480ULL),((void*)545302522624ULL),((void*)545302510080ULL),((void*)545302500096ULL));
stats[2145]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302506240ULL),((void*)545302528768ULL));
stats[2146]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302510848ULL),((void*)545302528768ULL),((void*)545302506240ULL),((void*)545302497024ULL));
stats[2147]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302510848ULL),((void*)545302510080ULL));
stats[2148]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002147;}
stats[2149]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002148;}
{struct Submit submit={5,6000,0,3,0,0,18446743526275273728ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002148;stats[0]++;stats[1]+=3;}
stats[2150]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,98304UL))return 2002149;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),98304UL);
stats[2151]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545302534912ULL),((void*)545301075712ULL),((void*)545302510080ULL),((void*)548074647552ULL));
stats[2152]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545302633216ULL),((void*)545302534912ULL));
stats[2153]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545302682368ULL),((void*)545302534912ULL));
stats[2154]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545302534912ULL),((void*)545302633216ULL),((void*)545302682368ULL),((void*)545302510592ULL));
stats[2155]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545302510080ULL),((void*)545302534912ULL));
stats[2156]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545302584064ULL),((void*)545302534912ULL));
stats[2157]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545302600448ULL),((void*)545302534912ULL));
stats[2158]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302534912ULL),((void*)545302510080ULL));
stats[2159]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302510080ULL),((void*)545302584064ULL));
stats[2160]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302551296ULL),((void*)545302600448ULL));
stats[2161]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302534912ULL),((void*)545302506240ULL));
stats[2162]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300009216ULL),((void*)545302510080ULL),((void*)545302506496ULL));
stats[2163]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300013568ULL),((void*)545302551296ULL),((void*)545302493952ULL));
stats[2164]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002163;}
stats[2165]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002164;}
stats[2166]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002165;}
stats[2167]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002166;}
{struct Submit submit={5,6000,0,3,0,0,18446743526275275776ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002166;stats[0]++;stats[1]+=3;}
stats[2168]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300009216ULL)[r];unsigned b=((const unsigned*)545300009216ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002167;}
{struct Submit submit={5,6000,0,3,0,0,18446743526275277824ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002167;stats[0]++;stats[1]+=3;}
stats[2169]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300013568ULL)[r];unsigned b=((const unsigned*)545300013568ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002168;}
{struct Submit submit={5,6000,0,3,0,0,18446743526275279872ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002168;stats[0]++;stats[1]+=3;}
stats[2170]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300017920ULL,6144UL))return 2002169;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301073920ULL),((void*)545300017920ULL),6144UL);
stats[2171]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300024064ULL,6144UL))return 2002170;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301080064ULL),((void*)545300024064ULL),6144UL);
stats[2172]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300030208ULL,6144UL))return 2002171;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301086208ULL),((void*)545300030208ULL),6144UL);
stats[2173]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302494208ULL),((void*)545301073920ULL),((void*)545302506240ULL),((void*)548072534016ULL));
stats[2174]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302510080ULL),((void*)545301080064ULL),((void*)545302506496ULL),((void*)548072525824ULL));
stats[2175]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302516224ULL),((void*)545301086208ULL),((void*)545302493952ULL),((void*)548072517632ULL));
stats[2176]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545302493952ULL),((void*)545302494208ULL),((void*)545302510080ULL),((void*)545302516224ULL));
stats[2177]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545302522368ULL),((void*)545302528768ULL),((void*)545302494208ULL),((void*)545302510080ULL),((void*)545302516224ULL),((void*)545302493952ULL),((void*)545302503168ULL));
stats[2178]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545302510080ULL),((void*)545302522368ULL));
stats[2179]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302510080ULL),((void*)545302516224ULL));
stats[2180]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002179;}
stats[2181]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002180;}
{struct Submit submit={5,6000,0,3,0,0,18446743526275281920ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002180;stats[0]++;stats[1]+=3;}
stats[2182]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,1024UL))return 2002181;
stats[2183]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545302516480ULL),((void*)545300006656ULL),((void*)545302516224ULL),((void*)548072497152ULL));
stats[2184]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545302517504ULL),((void*)545302516480ULL),((void*)545302756096ULL));
stats[2185]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545300004864ULL),((void*)545302517504ULL),((void*)545302518528ULL));
stats[2186]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002185;}
stats[2187]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002186;}
{struct Submit submit={5,6000,0,3,0,0,18446743526275283968ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002186;stats[0]++;stats[1]+=3;}
stats[2188]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300005632ULL,6144UL))return 2002187;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301074688ULL),((void*)545300005632ULL),6144UL);
stats[2189]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302510080ULL),((void*)545301074688ULL),((void*)545302518528ULL),((void*)548072488960ULL));
stats[2190]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302516224ULL),((void*)545302510080ULL));
stats[2191]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545302493952ULL),((void*)545302522368ULL),((void*)545302510080ULL),((void*)545302516224ULL),((void*)545302507008ULL),((void*)545302506752ULL));
stats[2192]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302142976ULL),((void*)545302493952ULL));
stats[2193]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545302143232ULL),value0);
stats[2194]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545302143488ULL));
stats[2195]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302143744ULL),((void*)545302493952ULL),((void*)545302142976ULL),((void*)545302477312ULL));
stats[2196]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302143744ULL),((void*)545302142976ULL));
stats[2197]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002196;}
stats[2198]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002197;}
{struct Submit submit={5,6000,0,3,0,0,18446743524131898368ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002197;stats[0]++;stats[1]+=3;}
stats[2199]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,16384UL))return 2002198;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),16384UL);
stats[2200]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547578646528ULL)(((void*)545302143744ULL),((void*)545301075712ULL),((void*)545302142976ULL),((void*)548072435712ULL));
stats[2201]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547578642432ULL)(((void*)545302142976ULL),((void*)545302143744ULL));
stats[2202]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547578638336ULL)(((void*)545302160128ULL),((void*)545302143744ULL),((void*)545302142976ULL),((void*)545302489600ULL),((void*)545546043392ULL),value0);
stats[2203]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547788783616ULL)(((void*)545302143744ULL),((void*)545302160128ULL),((void*)545962360832ULL),((void*)545302143232ULL));
stats[2204]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302160128ULL),((void*)545302143744ULL));
stats[2205]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302160128ULL),((void*)545302142976ULL));
stats[2206]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002205;}
stats[2207]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002206;}
{struct Submit submit={5,6000,0,3,0,0,18446743524131900416ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002206;stats[0]++;stats[1]+=3;}
stats[2208]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300009216ULL,6144UL))return 2002207;
stats[2209]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302143744ULL),((void*)545300009216ULL),((void*)545302142976ULL),((void*)548072427520ULL));
stats[2210]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302142976ULL),((void*)545302143744ULL));
stats[2211]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545302149888ULL),((void*)545302493952ULL),((void*)545302143744ULL),((void*)545302142976ULL),((void*)545302483456ULL));
stats[2212]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302142976ULL),((void*)545302149888ULL));
stats[2213]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302143744ULL),((void*)545302149888ULL),((void*)545302142976ULL),((void*)545302480384ULL));
stats[2214]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302143744ULL),((void*)545302142976ULL));
stats[2215]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002214;}
stats[2216]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002215;}
{struct Submit submit={5,6000,0,3,0,0,18446743524131902464ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002215;stats[0]++;stats[1]+=3;}
stats[2217]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,98304UL))return 2002216;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),98304UL);
stats[2218]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545302156032ULL),((void*)545301075712ULL),((void*)545302142976ULL),((void*)548074549248ULL));
stats[2219]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545302254336ULL),((void*)545302156032ULL));
stats[2220]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545302303488ULL),((void*)545302156032ULL));
stats[2221]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545302156032ULL),((void*)545302254336ULL),((void*)545302303488ULL),((void*)545302143488ULL));
stats[2222]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545302205184ULL),((void*)545302156032ULL));
stats[2223]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545302221568ULL),((void*)545302156032ULL));
stats[2224]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545302237952ULL),((void*)545302156032ULL));
stats[2225]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302156032ULL),((void*)545302205184ULL));
stats[2226]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302172416ULL),((void*)545302221568ULL));
stats[2227]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302188800ULL),((void*)545302237952ULL));
stats[2228]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302156032ULL),((void*)545302489600ULL));
stats[2229]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300009216ULL),((void*)545302172416ULL),((void*)545302489856ULL));
stats[2230]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300013568ULL),((void*)545302188800ULL),((void*)545302490112ULL));
stats[2231]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002230;}
stats[2232]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002231;}
stats[2233]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002232;}
stats[2234]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002233;}
{struct Submit submit={5,6000,0,3,0,0,18446743524131904512ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002233;stats[0]++;stats[1]+=3;}
stats[2235]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300009216ULL)[r];unsigned b=((const unsigned*)545300009216ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002234;}
{struct Submit submit={5,6000,0,3,0,0,18446743524131906560ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002234;stats[0]++;stats[1]+=3;}
stats[2236]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300013568ULL)[r];unsigned b=((const unsigned*)545300013568ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002235;}
{struct Submit submit={5,6000,0,3,0,0,18446743524131908608ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002235;stats[0]++;stats[1]+=3;}
stats[2237]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300017920ULL,6144UL))return 2002236;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301073920ULL),((void*)545300017920ULL),6144UL);
stats[2238]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300024064ULL,6144UL))return 2002237;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301080064ULL),((void*)545300024064ULL),6144UL);
stats[2239]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300030208ULL,6144UL))return 2002238;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301086208ULL),((void*)545300030208ULL),6144UL);
stats[2240]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302142976ULL),((void*)545301073920ULL),((void*)545302489600ULL),((void*)548072480768ULL));
stats[2241]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302477312ULL),((void*)545301080064ULL),((void*)545302489856ULL),((void*)548072472576ULL));
stats[2242]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302156032ULL),((void*)545301086208ULL),((void*)545302490112ULL),((void*)548072452096ULL));
stats[2243]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545302149120ULL),((void*)545302142976ULL),((void*)545302477312ULL),((void*)545302156032ULL));
stats[2244]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545302162176ULL),((void*)545302149888ULL),((void*)545302142976ULL),((void*)545302477312ULL),((void*)545302156032ULL),((void*)545302149120ULL),((void*)545302486528ULL));
stats[2245]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545302477312ULL),((void*)545302162176ULL));
stats[2246]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302477312ULL),((void*)545302483456ULL));
stats[2247]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002246;}
stats[2248]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002247;}
{struct Submit submit={5,6000,0,3,0,0,18446743524131910656ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002247;stats[0]++;stats[1]+=3;}
stats[2249]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,1024UL))return 2002248;
stats[2250]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545302477312ULL),((void*)545300006656ULL),((void*)545302483456ULL),((void*)548072468480ULL));
stats[2251]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545302478336ULL),((void*)545302477312ULL),((void*)545302757120ULL));
stats[2252]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545300004864ULL),((void*)545302478336ULL),((void*)545302477312ULL));
stats[2253]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002252;}
stats[2254]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002253;}
{struct Submit submit={5,6000,0,3,0,0,18446743524131912704ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002253;stats[0]++;stats[1]+=3;}
stats[2255]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300005632ULL,6144UL))return 2002254;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301074688ULL),((void*)545300005632ULL),6144UL);
stats[2256]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302477568ULL),((void*)545301074688ULL),((void*)545302477312ULL),((void*)548072419328ULL));
stats[2257]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302477312ULL),((void*)545302477568ULL));
stats[2258]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545302483712ULL),((void*)545302162176ULL),((void*)545302477568ULL),((void*)545302477312ULL),((void*)545302490880ULL),((void*)545302490624ULL));
stats[2259]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302477312ULL),((void*)545302483712ULL));
stats[2260]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545302477568ULL),value0);
stats[2261]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545302477824ULL));
stats[2262]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302142976ULL),((void*)545302483712ULL),((void*)545302477312ULL),((void*)545302461184ULL));
stats[2263]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302142976ULL),((void*)545302477312ULL));
stats[2264]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002263;}
stats[2265]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002264;}
{struct Submit submit={5,6000,0,3,0,0,18446743524131914752ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002264;stats[0]++;stats[1]+=3;}
stats[2266]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,8192UL))return 2002265;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),8192UL);
stats[2267]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545302142976ULL),((void*)545301075712ULL),((void*)545302477312ULL),((void*)548072386560ULL));
stats[2268]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545302477312ULL),((void*)545302142976ULL));
stats[2269]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547757862912ULL)(((void*)545302151168ULL),((void*)545302142976ULL),((void*)545302477312ULL),((void*)545302473472ULL),((void*)545930379264ULL),value0);
stats[2270]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545302142976ULL),((void*)545302151168ULL),((void*)545963409408ULL),((void*)545302477568ULL));
stats[2271]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302151168ULL),((void*)545302142976ULL));
stats[2272]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300004864ULL),((void*)545302151168ULL),((void*)545302473472ULL));
stats[2273]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002272;}
stats[2274]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002273;}
{struct Submit submit={5,6000,0,3,0,0,18446743524131916800ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002273;stats[0]++;stats[1]+=3;}
stats[2275]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300007168ULL,6144UL))return 2002274;
stats[2276]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302142976ULL),((void*)545300007168ULL),((void*)545302473472ULL),((void*)548072378368ULL));
stats[2277]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302477312ULL),((void*)545302142976ULL));
stats[2278]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545302149120ULL),((void*)545302483712ULL),((void*)545302142976ULL),((void*)545302477312ULL),((void*)545302467328ULL));
stats[2279]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302473472ULL),((void*)545302149120ULL));
stats[2280]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302142976ULL),((void*)545302149120ULL),((void*)545302473472ULL),((void*)545302464256ULL));
stats[2281]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302142976ULL),((void*)545302477312ULL));
stats[2282]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002281;}
stats[2283]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002282;}
{struct Submit submit={5,6000,0,3,0,0,18446743524131918848ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002282;stats[0]++;stats[1]+=3;}
stats[2284]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,98304UL))return 2002283;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),98304UL);
stats[2285]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545302155264ULL),((void*)545301075712ULL),((void*)545302477312ULL),((void*)548074450944ULL));
stats[2286]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545302253568ULL),((void*)545302155264ULL));
stats[2287]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545302302720ULL),((void*)545302155264ULL));
stats[2288]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545302155264ULL),((void*)545302253568ULL),((void*)545302302720ULL),((void*)545302477824ULL));
stats[2289]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545302204416ULL),((void*)545302155264ULL));
stats[2290]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545302220800ULL),((void*)545302155264ULL));
stats[2291]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545302237184ULL),((void*)545302155264ULL));
stats[2292]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302155264ULL),((void*)545302204416ULL));
stats[2293]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302171648ULL),((void*)545302220800ULL));
stats[2294]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302188032ULL),((void*)545302237184ULL));
stats[2295]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302155264ULL),((void*)545302473472ULL));
stats[2296]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300009216ULL),((void*)545302171648ULL),((void*)545302473728ULL));
stats[2297]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300013568ULL),((void*)545302188032ULL),((void*)545302142976ULL));
stats[2298]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002297;}
stats[2299]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002298;}
stats[2300]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002299;}
stats[2301]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002300;}
{struct Submit submit={5,6000,0,3,0,0,18446743524131920896ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002300;stats[0]++;stats[1]+=3;}
stats[2302]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300009216ULL)[r];unsigned b=((const unsigned*)545300009216ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002301;}
{struct Submit submit={5,6000,0,3,0,0,18446743524131922944ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002301;stats[0]++;stats[1]+=3;}
stats[2303]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300013568ULL)[r];unsigned b=((const unsigned*)545300013568ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002302;}
{struct Submit submit={5,6000,0,3,0,0,18446743524131924992ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002302;stats[0]++;stats[1]+=3;}
stats[2304]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300017920ULL,6144UL))return 2002303;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301073920ULL),((void*)545300017920ULL),6144UL);
stats[2305]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300024064ULL,6144UL))return 2002304;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301080064ULL),((void*)545300024064ULL),6144UL);
stats[2306]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300030208ULL,6144UL))return 2002305;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301086208ULL),((void*)545300030208ULL),6144UL);
stats[2307]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302461184ULL),((void*)545301073920ULL),((void*)545302473472ULL),((void*)548072411136ULL));
stats[2308]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302155264ULL),((void*)545301080064ULL),((void*)545302473728ULL),((void*)548072402944ULL));
stats[2309]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302161408ULL),((void*)545301086208ULL),((void*)545302142976ULL),((void*)548072394752ULL));
stats[2310]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545302473472ULL),((void*)545302461184ULL),((void*)545302155264ULL),((void*)545302161408ULL));
stats[2311]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545302142976ULL),((void*)545302149120ULL),((void*)545302461184ULL),((void*)545302155264ULL),((void*)545302161408ULL),((void*)545302473472ULL),((void*)545302470400ULL));
stats[2312]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545302461184ULL),((void*)545302142976ULL));
stats[2313]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302461184ULL),((void*)545302467328ULL));
stats[2314]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002313;}
stats[2315]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002314;}
{struct Submit submit={5,6000,0,3,0,0,18446743524131927040ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002314;stats[0]++;stats[1]+=3;}
stats[2316]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,1024UL))return 2002315;
stats[2317]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545302461184ULL),((void*)545300006656ULL),((void*)545302467328ULL),((void*)548072374272ULL));
stats[2318]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545302462208ULL),((void*)545302461184ULL),((void*)545302758144ULL));
stats[2319]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545300004864ULL),((void*)545302462208ULL),((void*)545302461184ULL));
stats[2320]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002319;}
stats[2321]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002320;}
{struct Submit submit={5,6000,0,3,0,0,18446743524131929088ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002320;stats[0]++;stats[1]+=3;}
stats[2322]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300005632ULL,6144UL))return 2002321;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301074688ULL),((void*)545300005632ULL),6144UL);
stats[2323]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302461440ULL),((void*)545301074688ULL),((void*)545302461184ULL),((void*)548072366080ULL));
stats[2324]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302461184ULL),((void*)545302461440ULL));
stats[2325]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545302467584ULL),((void*)545302142976ULL),((void*)545302461440ULL),((void*)545302461184ULL),((void*)545302474240ULL),((void*)545302473984ULL));
stats[2326]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302461184ULL),((void*)545302467584ULL));
stats[2327]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545302461440ULL),value0);
stats[2328]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545302461696ULL));
stats[2329]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302142976ULL),((void*)545302467584ULL),((void*)545302461184ULL),((void*)545302445056ULL));
stats[2330]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302142976ULL),((void*)545302461184ULL));
stats[2331]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002330;}
stats[2332]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002331;}
{struct Submit submit={5,6000,0,3,0,0,18446743524133078016ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002331;stats[0]++;stats[1]+=3;}
stats[2333]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,8192UL))return 2002332;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),8192UL);
stats[2334]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545302142976ULL),((void*)545301075712ULL),((void*)545302461184ULL),((void*)548072333312ULL));
stats[2335]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545302461184ULL),((void*)545302142976ULL));
stats[2336]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547757862912ULL)(((void*)545302151168ULL),((void*)545302142976ULL),((void*)545302461184ULL),((void*)545302457344ULL),((void*)545930379264ULL),value0);
stats[2337]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545302142976ULL),((void*)545302151168ULL),((void*)545963409408ULL),((void*)545302461440ULL));
stats[2338]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302151168ULL),((void*)545302142976ULL));
stats[2339]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300004864ULL),((void*)545302151168ULL),((void*)545302457344ULL));
stats[2340]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002339;}
stats[2341]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002340;}
{struct Submit submit={5,6000,0,3,0,0,18446743524133080064ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002340;stats[0]++;stats[1]+=3;}
stats[2342]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300007168ULL,6144UL))return 2002341;
stats[2343]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302142976ULL),((void*)545300007168ULL),((void*)545302457344ULL),((void*)548072325120ULL));
stats[2344]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302461184ULL),((void*)545302142976ULL));
stats[2345]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545302149120ULL),((void*)545302467584ULL),((void*)545302142976ULL),((void*)545302461184ULL),((void*)545302451200ULL));
stats[2346]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302457344ULL),((void*)545302149120ULL));
stats[2347]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302142976ULL),((void*)545302149120ULL),((void*)545302457344ULL),((void*)545302448128ULL));
stats[2348]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302142976ULL),((void*)545302461184ULL));
stats[2349]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002348;}
stats[2350]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002349;}
{struct Submit submit={5,6000,0,3,0,0,18446743524133082112ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002349;stats[0]++;stats[1]+=3;}
stats[2351]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,98304UL))return 2002350;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),98304UL);
stats[2352]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545302155264ULL),((void*)545301075712ULL),((void*)545302461184ULL),((void*)548074352640ULL));
stats[2353]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545302253568ULL),((void*)545302155264ULL));
stats[2354]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545302302720ULL),((void*)545302155264ULL));
stats[2355]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545302155264ULL),((void*)545302253568ULL),((void*)545302302720ULL),((void*)545302461696ULL));
stats[2356]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545302204416ULL),((void*)545302155264ULL));
stats[2357]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545302220800ULL),((void*)545302155264ULL));
stats[2358]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545302237184ULL),((void*)545302155264ULL));
stats[2359]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302155264ULL),((void*)545302204416ULL));
stats[2360]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302171648ULL),((void*)545302220800ULL));
stats[2361]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302188032ULL),((void*)545302237184ULL));
stats[2362]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302155264ULL),((void*)545302457344ULL));
stats[2363]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300009216ULL),((void*)545302171648ULL),((void*)545302457600ULL));
stats[2364]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300013568ULL),((void*)545302188032ULL),((void*)545302142976ULL));
stats[2365]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002364;}
stats[2366]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002365;}
stats[2367]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002366;}
stats[2368]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002367;}
{struct Submit submit={5,6000,0,3,0,0,18446743524133084160ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002367;stats[0]++;stats[1]+=3;}
stats[2369]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300009216ULL)[r];unsigned b=((const unsigned*)545300009216ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002368;}
{struct Submit submit={5,6000,0,3,0,0,18446743524133086208ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002368;stats[0]++;stats[1]+=3;}
stats[2370]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300013568ULL)[r];unsigned b=((const unsigned*)545300013568ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002369;}
{struct Submit submit={5,6000,0,3,0,0,18446743524133088256ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002369;stats[0]++;stats[1]+=3;}
stats[2371]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300017920ULL,6144UL))return 2002370;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301073920ULL),((void*)545300017920ULL),6144UL);
stats[2372]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300024064ULL,6144UL))return 2002371;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301080064ULL),((void*)545300024064ULL),6144UL);
stats[2373]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300030208ULL,6144UL))return 2002372;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301086208ULL),((void*)545300030208ULL),6144UL);
stats[2374]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302445056ULL),((void*)545301073920ULL),((void*)545302457344ULL),((void*)548072357888ULL));
stats[2375]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302155264ULL),((void*)545301080064ULL),((void*)545302457600ULL),((void*)548072349696ULL));
stats[2376]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302161408ULL),((void*)545301086208ULL),((void*)545302142976ULL),((void*)548072341504ULL));
stats[2377]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545302457344ULL),((void*)545302445056ULL),((void*)545302155264ULL),((void*)545302161408ULL));
stats[2378]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545302142976ULL),((void*)545302149120ULL),((void*)545302445056ULL),((void*)545302155264ULL),((void*)545302161408ULL),((void*)545302457344ULL),((void*)545302454272ULL));
stats[2379]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545302445056ULL),((void*)545302142976ULL));
stats[2380]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302445056ULL),((void*)545302451200ULL));
stats[2381]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002380;}
stats[2382]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002381;}
{struct Submit submit={5,6000,0,3,0,0,18446743524133090304ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002381;stats[0]++;stats[1]+=3;}
stats[2383]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,1024UL))return 2002382;
stats[2384]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545302445056ULL),((void*)545300006656ULL),((void*)545302451200ULL),((void*)548072321024ULL));
stats[2385]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545302446080ULL),((void*)545302445056ULL),((void*)545302759168ULL));
stats[2386]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545300004864ULL),((void*)545302446080ULL),((void*)545302445056ULL));
stats[2387]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002386;}
stats[2388]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002387;}
{struct Submit submit={5,6000,0,3,0,0,18446743524133092352ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002387;stats[0]++;stats[1]+=3;}
stats[2389]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300005632ULL,6144UL))return 2002388;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301074688ULL),((void*)545300005632ULL),6144UL);
stats[2390]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302445312ULL),((void*)545301074688ULL),((void*)545302445056ULL),((void*)548072312832ULL));
stats[2391]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302445056ULL),((void*)545302445312ULL));
stats[2392]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545302451456ULL),((void*)545302142976ULL),((void*)545302445312ULL),((void*)545302445056ULL),((void*)545302458112ULL),((void*)545302457856ULL));
stats[2393]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302445056ULL),((void*)545302451456ULL));
stats[2394]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545302445312ULL),value0);
stats[2395]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545302445568ULL));
stats[2396]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302142976ULL),((void*)545302451456ULL),((void*)545302445056ULL),((void*)545302428928ULL));
stats[2397]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302142976ULL),((void*)545302445056ULL));
stats[2398]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002397;}
stats[2399]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002398;}
{struct Submit submit={5,6000,0,3,0,0,18446743524133094400ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002398;stats[0]++;stats[1]+=3;}
stats[2400]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,8192UL))return 2002399;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),8192UL);
stats[2401]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545302142976ULL),((void*)545301075712ULL),((void*)545302445056ULL),((void*)548072280064ULL));
stats[2402]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545302445056ULL),((void*)545302142976ULL));
stats[2403]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547757862912ULL)(((void*)545302151168ULL),((void*)545302142976ULL),((void*)545302445056ULL),((void*)545302441216ULL),((void*)545930379264ULL),value0);
stats[2404]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545302142976ULL),((void*)545302151168ULL),((void*)545963409408ULL),((void*)545302445312ULL));
stats[2405]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302151168ULL),((void*)545302142976ULL));
stats[2406]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300004864ULL),((void*)545302151168ULL),((void*)545302441216ULL));
stats[2407]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002406;}
stats[2408]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002407;}
{struct Submit submit={5,6000,0,3,0,0,18446743524133096448ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002407;stats[0]++;stats[1]+=3;}
stats[2409]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300007168ULL,6144UL))return 2002408;
stats[2410]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302142976ULL),((void*)545300007168ULL),((void*)545302441216ULL),((void*)548072271872ULL));
stats[2411]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302445056ULL),((void*)545302142976ULL));
stats[2412]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545302149120ULL),((void*)545302451456ULL),((void*)545302142976ULL),((void*)545302445056ULL),((void*)545302435072ULL));
stats[2413]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302441216ULL),((void*)545302149120ULL));
stats[2414]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302142976ULL),((void*)545302149120ULL),((void*)545302441216ULL),((void*)545302432000ULL));
stats[2415]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302142976ULL),((void*)545302445056ULL));
stats[2416]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002415;}
stats[2417]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002416;}
{struct Submit submit={5,6000,0,3,0,0,18446743524133098496ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002416;stats[0]++;stats[1]+=3;}
stats[2418]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,98304UL))return 2002417;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),98304UL);
stats[2419]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545302155264ULL),((void*)545301075712ULL),((void*)545302445056ULL),((void*)548074254336ULL));
stats[2420]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545302253568ULL),((void*)545302155264ULL));
stats[2421]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545302302720ULL),((void*)545302155264ULL));
stats[2422]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545302155264ULL),((void*)545302253568ULL),((void*)545302302720ULL),((void*)545302445568ULL));
stats[2423]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545302204416ULL),((void*)545302155264ULL));
stats[2424]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545302220800ULL),((void*)545302155264ULL));
stats[2425]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545302237184ULL),((void*)545302155264ULL));
stats[2426]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302155264ULL),((void*)545302204416ULL));
stats[2427]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302171648ULL),((void*)545302220800ULL));
stats[2428]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302188032ULL),((void*)545302237184ULL));
stats[2429]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302155264ULL),((void*)545302441216ULL));
stats[2430]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300009216ULL),((void*)545302171648ULL),((void*)545302441472ULL));
stats[2431]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300013568ULL),((void*)545302188032ULL),((void*)545302142976ULL));
stats[2432]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002431;}
stats[2433]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002432;}
stats[2434]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002433;}
stats[2435]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002434;}
{struct Submit submit={5,6000,0,3,0,0,18446743524133100544ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002434;stats[0]++;stats[1]+=3;}
stats[2436]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300009216ULL)[r];unsigned b=((const unsigned*)545300009216ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002435;}
{struct Submit submit={5,6000,0,3,0,0,18446743524133102592ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002435;stats[0]++;stats[1]+=3;}
stats[2437]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300013568ULL)[r];unsigned b=((const unsigned*)545300013568ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002436;}
{struct Submit submit={5,6000,0,3,0,0,18446743524133104640ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002436;stats[0]++;stats[1]+=3;}
stats[2438]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300017920ULL,6144UL))return 2002437;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301073920ULL),((void*)545300017920ULL),6144UL);
stats[2439]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300024064ULL,6144UL))return 2002438;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301080064ULL),((void*)545300024064ULL),6144UL);
stats[2440]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300030208ULL,6144UL))return 2002439;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301086208ULL),((void*)545300030208ULL),6144UL);
stats[2441]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302428928ULL),((void*)545301073920ULL),((void*)545302441216ULL),((void*)548072304640ULL));
stats[2442]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302155264ULL),((void*)545301080064ULL),((void*)545302441472ULL),((void*)548072296448ULL));
stats[2443]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302161408ULL),((void*)545301086208ULL),((void*)545302142976ULL),((void*)548072288256ULL));
stats[2444]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545302441216ULL),((void*)545302428928ULL),((void*)545302155264ULL),((void*)545302161408ULL));
stats[2445]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545302142976ULL),((void*)545302149120ULL),((void*)545302428928ULL),((void*)545302155264ULL),((void*)545302161408ULL),((void*)545302441216ULL),((void*)545302438144ULL));
stats[2446]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545302428928ULL),((void*)545302142976ULL));
stats[2447]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302428928ULL),((void*)545302435072ULL));
stats[2448]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002447;}
stats[2449]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002448;}
{struct Submit submit={5,6000,0,3,0,0,18446743524133106688ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002448;stats[0]++;stats[1]+=3;}
stats[2450]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,1024UL))return 2002449;
stats[2451]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545302428928ULL),((void*)545300006656ULL),((void*)545302435072ULL),((void*)548072267776ULL));
stats[2452]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545302429952ULL),((void*)545302428928ULL),((void*)545302760192ULL));
stats[2453]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545300004864ULL),((void*)545302429952ULL),((void*)545302428928ULL));
stats[2454]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002453;}
stats[2455]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002454;}
{struct Submit submit={5,6000,0,3,0,0,18446743524133108736ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002454;stats[0]++;stats[1]+=3;}
stats[2456]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300005632ULL,6144UL))return 2002455;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301074688ULL),((void*)545300005632ULL),6144UL);
stats[2457]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302429184ULL),((void*)545301074688ULL),((void*)545302428928ULL),((void*)548072259584ULL));
stats[2458]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302428928ULL),((void*)545302429184ULL));
stats[2459]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545302435328ULL),((void*)545302142976ULL),((void*)545302429184ULL),((void*)545302428928ULL),((void*)545302441984ULL),((void*)545302441728ULL));
stats[2460]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302428928ULL),((void*)545302435328ULL));
stats[2461]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545302429184ULL),value0);
stats[2462]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545302429440ULL));
stats[2463]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302142976ULL),((void*)545302435328ULL),((void*)545302428928ULL),((void*)545302412800ULL));
stats[2464]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302142976ULL),((void*)545302428928ULL));
stats[2465]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002464;}
stats[2466]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002465;}
{struct Submit submit={5,6000,0,3,0,0,18446743524724638720ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002465;stats[0]++;stats[1]+=3;}
stats[2467]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,8192UL))return 2002466;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),8192UL);
stats[2468]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545302142976ULL),((void*)545301075712ULL),((void*)545302428928ULL),((void*)548072226816ULL));
stats[2469]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545302428928ULL),((void*)545302142976ULL));
stats[2470]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547757862912ULL)(((void*)545302151168ULL),((void*)545302142976ULL),((void*)545302428928ULL),((void*)545302425088ULL),((void*)545930379264ULL),value0);
stats[2471]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545302142976ULL),((void*)545302151168ULL),((void*)545963409408ULL),((void*)545302429184ULL));
stats[2472]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545302151168ULL),((void*)545302142976ULL));
stats[2473]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545300004864ULL),((void*)545302151168ULL),((void*)545302425088ULL));
stats[2474]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002473;}
stats[2475]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002474;}
{struct Submit submit={5,6000,0,3,0,0,18446743524724640768ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002474;stats[0]++;stats[1]+=3;}
stats[2476]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300007168ULL,6144UL))return 2002475;
stats[2477]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302142976ULL),((void*)545300007168ULL),((void*)545302425088ULL),((void*)548072218624ULL));
stats[2478]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302428928ULL),((void*)545302142976ULL));
stats[2479]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545302149120ULL),((void*)545302435328ULL),((void*)545302142976ULL),((void*)545302428928ULL),((void*)545302418944ULL));
stats[2480]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302425088ULL),((void*)545302149120ULL));
stats[2481]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302142976ULL),((void*)545302149120ULL),((void*)545302425088ULL),((void*)545302415872ULL));
stats[2482]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302142976ULL),((void*)545302428928ULL));
stats[2483]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002482;}
stats[2484]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002483;}
{struct Submit submit={5,6000,0,3,0,0,18446743524724642816ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002483;stats[0]++;stats[1]+=3;}
stats[2485]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,98304UL))return 2002484;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),98304UL);
stats[2486]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545302155264ULL),((void*)545301075712ULL),((void*)545302428928ULL),((void*)548074156032ULL));
stats[2487]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545302253568ULL),((void*)545302155264ULL));
stats[2488]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545302302720ULL),((void*)545302155264ULL));
stats[2489]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545302155264ULL),((void*)545302253568ULL),((void*)545302302720ULL),((void*)545302429440ULL));
stats[2490]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545302204416ULL),((void*)545302155264ULL));
stats[2491]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545302220800ULL),((void*)545302155264ULL));
stats[2492]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545302237184ULL),((void*)545302155264ULL));
stats[2493]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302155264ULL),((void*)545302204416ULL));
stats[2494]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302171648ULL),((void*)545302220800ULL));
stats[2495]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302188032ULL),((void*)545302237184ULL));
stats[2496]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302155264ULL),((void*)545302425088ULL));
stats[2497]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300009216ULL),((void*)545302171648ULL),((void*)545302425344ULL));
stats[2498]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300013568ULL),((void*)545302188032ULL),((void*)545302142976ULL));
stats[2499]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002498;}
stats[2500]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002499;}
stats[2501]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002500;}
stats[2502]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002501;}
{struct Submit submit={5,6000,0,3,0,0,18446743524724644864ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002501;stats[0]++;stats[1]+=3;}
stats[2503]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300009216ULL)[r];unsigned b=((const unsigned*)545300009216ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002502;}
{struct Submit submit={5,6000,0,3,0,0,18446743524724646912ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002502;stats[0]++;stats[1]+=3;}
stats[2504]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300013568ULL)[r];unsigned b=((const unsigned*)545300013568ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002503;}
{struct Submit submit={5,6000,0,3,0,0,18446743524724648960ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002503;stats[0]++;stats[1]+=3;}
stats[2505]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300017920ULL,6144UL))return 2002504;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301073920ULL),((void*)545300017920ULL),6144UL);
stats[2506]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300024064ULL,6144UL))return 2002505;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301080064ULL),((void*)545300024064ULL),6144UL);
stats[2507]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300030208ULL,6144UL))return 2002506;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301086208ULL),((void*)545300030208ULL),6144UL);
stats[2508]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302412800ULL),((void*)545301073920ULL),((void*)545302425088ULL),((void*)548072251392ULL));
stats[2509]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302155264ULL),((void*)545301080064ULL),((void*)545302425344ULL),((void*)548072243200ULL));
stats[2510]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302161408ULL),((void*)545301086208ULL),((void*)545302142976ULL),((void*)548072235008ULL));
stats[2511]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545302425088ULL),((void*)545302412800ULL),((void*)545302155264ULL),((void*)545302161408ULL));
stats[2512]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545302142976ULL),((void*)545302149120ULL),((void*)545302412800ULL),((void*)545302155264ULL),((void*)545302161408ULL),((void*)545302425088ULL),((void*)545302422016ULL));
stats[2513]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545302412800ULL),((void*)545302142976ULL));
stats[2514]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302412800ULL),((void*)545302418944ULL));
stats[2515]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002514;}
stats[2516]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002515;}
{struct Submit submit={5,6000,0,3,0,0,18446743524724651008ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002515;stats[0]++;stats[1]+=3;}
stats[2517]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,1024UL))return 2002516;
stats[2518]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545302412800ULL),((void*)545300006656ULL),((void*)545302418944ULL),((void*)548072214528ULL));
stats[2519]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545302413824ULL),((void*)545302412800ULL),((void*)545302761216ULL));
stats[2520]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545300004864ULL),((void*)545302413824ULL),((void*)545302412800ULL));
stats[2521]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002520;}
stats[2522]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002521;}
{struct Submit submit={5,6000,0,3,0,0,18446743524724653056ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002521;stats[0]++;stats[1]+=3;}
stats[2523]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300005632ULL,6144UL))return 2002522;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301074688ULL),((void*)545300005632ULL),6144UL);
stats[2524]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302413056ULL),((void*)545301074688ULL),((void*)545302412800ULL),((void*)548072206336ULL));
stats[2525]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302412800ULL),((void*)545302413056ULL));
stats[2526]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545302419200ULL),((void*)545302142976ULL),((void*)545302413056ULL),((void*)545302412800ULL),((void*)545302425856ULL),((void*)545302425600ULL));
stats[2527]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302412800ULL),((void*)545302419200ULL));
stats[2528]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545302413056ULL),value0);
stats[2529]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545302413312ULL));
stats[2530]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302142976ULL),((void*)545302419200ULL),((void*)545302412800ULL),((void*)545302396160ULL));
stats[2531]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302142976ULL),((void*)545302412800ULL));
stats[2532]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002531;}
stats[2533]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002532;}
{struct Submit submit={5,6000,0,3,0,0,18446743524724655104ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002532;stats[0]++;stats[1]+=3;}
stats[2534]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,16384UL))return 2002533;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),16384UL);
stats[2535]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547578646528ULL)(((void*)545302142976ULL),((void*)545301075712ULL),((void*)545302412800ULL),((void*)548072165376ULL));
stats[2536]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547578642432ULL)(((void*)545302412800ULL),((void*)545302142976ULL));
stats[2537]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547578638336ULL)(((void*)545302159360ULL),((void*)545302142976ULL),((void*)545302412800ULL),((void*)545302408448ULL),((void*)545546043392ULL),value0);
stats[2538]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547788783616ULL)(((void*)545302142976ULL),((void*)545302159360ULL),((void*)545962360832ULL),((void*)545302413056ULL));
stats[2539]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302159360ULL),((void*)545302142976ULL));
stats[2540]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302159360ULL),((void*)545302412800ULL));
stats[2541]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002540;}
stats[2542]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002541;}
{struct Submit submit={5,6000,0,3,0,0,18446743524724657152ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002541;stats[0]++;stats[1]+=3;}
stats[2543]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300009216ULL,6144UL))return 2002542;
stats[2544]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302142976ULL),((void*)545300009216ULL),((void*)545302412800ULL),((void*)548072157184ULL));
stats[2545]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302412800ULL),((void*)545302142976ULL));
stats[2546]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545302149120ULL),((void*)545302419200ULL),((void*)545302142976ULL),((void*)545302412800ULL),((void*)545302402304ULL));
stats[2547]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302412800ULL),((void*)545302149120ULL));
stats[2548]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545302142976ULL),((void*)545302149120ULL),((void*)545302412800ULL),((void*)545302399232ULL));
stats[2549]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302142976ULL),((void*)545302412800ULL));
stats[2550]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002549;}
stats[2551]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002550;}
{struct Submit submit={5,6000,0,3,0,0,18446743524724659200ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002550;stats[0]++;stats[1]+=3;}
stats[2552]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,98304UL))return 2002551;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301075712ULL),((void*)545300006656ULL),98304UL);
stats[2553]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545302155264ULL),((void*)545301075712ULL),((void*)545302412800ULL),((void*)548074057728ULL));
stats[2554]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545302253568ULL),((void*)545302155264ULL));
stats[2555]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545302302720ULL),((void*)545302155264ULL));
stats[2556]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545302351872ULL),((void*)545302253568ULL),((void*)545302302720ULL),((void*)545302413312ULL));
stats[2557]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545302155264ULL),((void*)545302351872ULL));
stats[2558]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545302171648ULL),((void*)545302351872ULL));
stats[2559]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545302188032ULL),((void*)545302351872ULL));
stats[2560]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302204416ULL),((void*)545302155264ULL));
stats[2561]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302155264ULL),((void*)545302171648ULL));
stats[2562]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545302171648ULL),((void*)545302188032ULL));
stats[2563]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300004864ULL),((void*)545302204416ULL),((void*)545302408448ULL));
stats[2564]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300009216ULL),((void*)545302155264ULL),((void*)545302408704ULL));
stats[2565]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545300013568ULL),((void*)545302171648ULL),((void*)545302408960ULL));
stats[2566]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002565;}
stats[2567]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002566;}
stats[2568]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002567;}
stats[2569]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002568;}
{struct Submit submit={5,6000,0,3,0,0,18446743524724661248ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002568;stats[0]++;stats[1]+=3;}
stats[2570]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300009216ULL)[r];unsigned b=((const unsigned*)545300009216ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002569;}
{struct Submit submit={5,6000,0,3,0,0,18446743524724663296ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002569;stats[0]++;stats[1]+=3;}
stats[2571]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300013568ULL)[r];unsigned b=((const unsigned*)545300013568ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002570;}
{struct Submit submit={5,6000,0,3,0,0,18446743524724665344ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002570;stats[0]++;stats[1]+=3;}
stats[2572]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300017920ULL,6144UL))return 2002571;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301073920ULL),((void*)545300017920ULL),6144UL);
stats[2573]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300024064ULL,6144UL))return 2002572;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301080064ULL),((void*)545300024064ULL),6144UL);
stats[2574]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300030208ULL,6144UL))return 2002573;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301086208ULL),((void*)545300030208ULL),6144UL);
stats[2575]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302142976ULL),((void*)545301073920ULL),((void*)545302408448ULL),((void*)548072198144ULL));
stats[2576]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302155264ULL),((void*)545301080064ULL),((void*)545302408704ULL),((void*)548072189952ULL));
stats[2577]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302161408ULL),((void*)545301086208ULL),((void*)545302408960ULL),((void*)548072181760ULL));
stats[2578]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545302408448ULL),((void*)545302142976ULL),((void*)545302155264ULL),((void*)545302161408ULL));
stats[2579]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545302167552ULL),((void*)545302149120ULL),((void*)545302142976ULL),((void*)545302155264ULL),((void*)545302161408ULL),((void*)545302408448ULL),((void*)545302405376ULL));
stats[2580]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545302142976ULL),((void*)545302167552ULL));
stats[2581]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302142976ULL),((void*)545302149120ULL));
stats[2582]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002581;}
stats[2583]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002582;}
{struct Submit submit={5,6000,0,3,0,0,18446743524724667392ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002582;stats[0]++;stats[1]+=3;}
stats[2584]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300006656ULL,1024UL))return 2002583;
stats[2585]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545302142976ULL),((void*)545300006656ULL),((void*)545302149120ULL),((void*)548072153088ULL));
stats[2586]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545302144000ULL),((void*)545302142976ULL),((void*)545302762240ULL));
stats[2587]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545300004864ULL),((void*)545302144000ULL),((void*)545302142976ULL));
stats[2588]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002587;}
stats[2589]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002588;}
{struct Submit submit={5,6000,0,3,0,0,18446743524724669440ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002588;stats[0]++;stats[1]+=3;}
stats[2590]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300005632ULL,6144UL))return 2002589;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301074688ULL),((void*)545300005632ULL),6144UL);
stats[2591]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545302143232ULL),((void*)545301074688ULL),((void*)545302142976ULL),((void*)548072144896ULL));
stats[2592]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302142976ULL),((void*)545302143232ULL));
stats[2593]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545302149376ULL),((void*)545302167552ULL),((void*)545302143232ULL),((void*)545302142976ULL),((void*)545302409728ULL),((void*)545302409472ULL));
stats[2594]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545302142976ULL),((void*)545302149376ULL));
stats[2595]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))546498609152ULL)(((void*)545302143232ULL),((void*)545302149376ULL),((void*)545302142976ULL),((void*)538041762176ULL));
stats[2596]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300004864ULL),((void*)545302143232ULL),((void*)545302142976ULL));
stats[2597]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300006656ULL),((void*)545302143232ULL),((void*)545302149376ULL));
stats[2598]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300008448ULL),((void*)545302143232ULL),((void*)545302149632ULL));
stats[2599]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300010240ULL),((void*)545302143232ULL),((void*)545302149888ULL));
stats[2600]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300012032ULL),((void*)545302143232ULL),((void*)545302150144ULL));
stats[2601]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300013824ULL),((void*)545302143232ULL),((void*)545302150400ULL));
stats[2602]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300015616ULL),((void*)545302143232ULL),((void*)545302150656ULL));
stats[2603]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300017408ULL),((void*)545302143232ULL),((void*)545302150912ULL));
stats[2604]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300019200ULL),((void*)545302143232ULL),((void*)545302151168ULL));
stats[2605]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300020992ULL),((void*)545302143232ULL),((void*)545302151424ULL));
stats[2606]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545300022784ULL),((void*)545302143232ULL),((void*)545302151680ULL));
stats[2607]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002606;}
stats[2608]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,1792ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002607;}
stats[2609]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,3584ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002608;}
stats[2610]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,5376ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002609;}
stats[2611]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,7168ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002610;}
stats[2612]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,8960ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002611;}
stats[2613]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,10752ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002612;}
stats[2614]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,12544ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002613;}
stats[2615]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,14336ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002614;}
stats[2616]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,16128ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002615;}
stats[2617]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743525100497920ULL,17920ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002616;}
stats[2618]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300004864ULL)[r];unsigned b=((const unsigned*)545300004864ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002617;}
{struct Submit submit={5,6000,0,3,0,0,18446743524328866816ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002617;stats[0]++;stats[1]+=3;}
stats[2619]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300006656ULL)[r];unsigned b=((const unsigned*)545300006656ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002618;}
{struct Submit submit={5,6000,0,3,0,0,18446743524328868864ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002618;stats[0]++;stats[1]+=3;}
stats[2620]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300008448ULL)[r];unsigned b=((const unsigned*)545300008448ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002619;}
{struct Submit submit={5,6000,0,3,0,0,18446743524328870912ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002619;stats[0]++;stats[1]+=3;}
stats[2621]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300010240ULL)[r];unsigned b=((const unsigned*)545300010240ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002620;}
{struct Submit submit={5,6000,0,3,0,0,18446743524328872960ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002620;stats[0]++;stats[1]+=3;}
stats[2622]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300012032ULL)[r];unsigned b=((const unsigned*)545300012032ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002621;}
{struct Submit submit={5,6000,0,3,0,0,18446743524328875008ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002621;stats[0]++;stats[1]+=3;}
stats[2623]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300013824ULL)[r];unsigned b=((const unsigned*)545300013824ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002622;}
{struct Submit submit={5,6000,0,3,0,0,18446743524328877056ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002622;stats[0]++;stats[1]+=3;}
stats[2624]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300015616ULL)[r];unsigned b=((const unsigned*)545300015616ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002623;}
{struct Submit submit={5,6000,0,3,0,0,18446743524328879104ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002623;stats[0]++;stats[1]+=3;}
stats[2625]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300017408ULL)[r];unsigned b=((const unsigned*)545300017408ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002624;}
{struct Submit submit={5,6000,0,3,0,0,18446743524328881152ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002624;stats[0]++;stats[1]+=3;}
stats[2626]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300019200ULL)[r];unsigned b=((const unsigned*)545300019200ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002625;}
{struct Submit submit={5,6000,0,3,0,0,18446743524328883200ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002625;stats[0]++;stats[1]+=3;}
stats[2627]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300020992ULL)[r];unsigned b=((const unsigned*)545300020992ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002626;}
{struct Submit submit={5,6000,0,3,0,0,18446743524328885248ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002626;stats[0]++;stats[1]+=3;}
stats[2628]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545300022784ULL)[r];unsigned b=((const unsigned*)545300022784ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002627;}
{struct Submit submit={5,6000,0,3,0,0,18446743524328887296ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002627;stats[0]++;stats[1]+=3;}
stats[2629]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300024576ULL,65536UL))return 2002628;
stats[2630]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300090112ULL,98304UL))return 2002629;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301159168ULL),((void*)545300090112ULL),98304UL);
stats[2631]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300188416ULL,98304UL))return 2002630;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301257472ULL),((void*)545300188416ULL),98304UL);
stats[2632]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300286720ULL,98304UL))return 2002631;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301355776ULL),((void*)545300286720ULL),98304UL);
stats[2633]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300385024ULL,98304UL))return 2002632;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301454080ULL),((void*)545300385024ULL),98304UL);
stats[2634]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300483328ULL,98304UL))return 2002633;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301552384ULL),((void*)545300483328ULL),98304UL);
stats[2635]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300581632ULL,98304UL))return 2002634;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301650688ULL),((void*)545300581632ULL),98304UL);
stats[2636]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300679936ULL,98304UL))return 2002635;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301748992ULL),((void*)545300679936ULL),98304UL);
stats[2637]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300778240ULL,98304UL))return 2002636;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301847296ULL),((void*)545300778240ULL),98304UL);
stats[2638]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300876544ULL,98304UL))return 2002637;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545301945600ULL),((void*)545300876544ULL),98304UL);
stats[2639]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545300974848ULL,98304UL))return 2002638;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545302043904ULL),((void*)545300974848ULL),98304UL);
stats[2640]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))546423812096ULL)(((void*)545302151936ULL),((void*)545300024576ULL),((void*)545302142976ULL),((void*)548071706624ULL));
stats[2641]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545302217472ULL),((void*)545301159168ULL),((void*)545302149376ULL),((void*)548065476608ULL));
stats[2642]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545302315776ULL),((void*)545301257472ULL),((void*)545302149632ULL),((void*)548065574912ULL));
stats[2643]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545302414080ULL),((void*)545301355776ULL),((void*)545302149888ULL),((void*)548065673216ULL));
stats[2644]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545302512384ULL),((void*)545301454080ULL),((void*)545302150144ULL),((void*)548068933632ULL));
stats[2645]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545302610688ULL),((void*)545301552384ULL),((void*)545302150400ULL),((void*)548069031936ULL));
stats[2646]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545302708992ULL),((void*)545301650688ULL),((void*)545302150656ULL),((void*)548069130240ULL));
stats[2647]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545302807296ULL),((void*)545301748992ULL),((void*)545302150912ULL),((void*)548069228544ULL));
stats[2648]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545302905600ULL),((void*)545301847296ULL),((void*)545302151168ULL),((void*)548071772160ULL));
stats[2649]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545303003904ULL),((void*)545301945600ULL),((void*)545302151424ULL),((void*)548071870464ULL));
stats[2650]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545303102208ULL),((void*)545302043904ULL),((void*)545302151680ULL),((void*)548071968768ULL));
stats[2651]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*,void*,void*,void*,void*,void*))546423808000ULL)(((void*)545303200512ULL),((void*)545303102208ULL),((void*)545303003904ULL),((void*)545302905600ULL),((void*)545302807296ULL),((void*)545302708992ULL),((void*)545302610688ULL),((void*)545302512384ULL),((void*)545302414080ULL),((void*)545302315776ULL),((void*)545302217472ULL),((void*)545302151936ULL));
stats[2652]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))546398638080ULL)(((void*)545302142976ULL),((void*)545303200512ULL));
stats[2653]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))546093142016ULL)(((void*)546398633984ULL),((void*)545302142976ULL));
stats[2654]=now()-begin;}
return 0;}