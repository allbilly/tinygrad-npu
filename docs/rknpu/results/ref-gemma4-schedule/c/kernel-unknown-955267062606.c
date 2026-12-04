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
}static inline U64 now(void){long ts[2];((int(*)(int,void*))548221634704ULL)(1,ts);return (U64)ts[0]*1000000000ULL+ts[1];}int replay(void *input0,void *input1,long long value0,unsigned long long *stats) { stats[0]=stats[1]=0;
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545018408960ULL));
stats[2]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545018409216ULL));
stats[3]=now()-begin;}
{U64 begin=now();
((void(*)(void*))545055223808ULL)(((void*)545929936896ULL));
stats[4]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018409472ULL),((void*)541508294432ULL));
stats[5]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018412544ULL),((void*)541535458080ULL));
stats[6]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018415616ULL),((void*)541545909056ULL));
stats[7]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018418688ULL),((void*)541545915200ULL));
stats[8]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545018421760ULL),((void*)541514985248ULL));
stats[9]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545018422272ULL),((void*)541508293408ULL));
stats[10]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545018422784ULL),((void*)541545909024ULL));
stats[11]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018423040ULL),((void*)541545921344ULL));
stats[12]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018426112ULL),((void*)541469824768ULL));
stats[13]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018429184ULL),((void*)541496988416ULL));
stats[14]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018432256ULL),((void*)541507439392ULL));
stats[15]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018435328ULL),((void*)541507445536ULL));
stats[16]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545018438400ULL),((void*)541476515584ULL));
stats[17]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545018438912ULL),((void*)541469823744ULL));
stats[18]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545018439424ULL),((void*)541507439360ULL));
stats[19]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018439680ULL),((void*)541507451680ULL));
stats[20]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018442752ULL),((void*)541431355104ULL));
stats[21]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018445824ULL),((void*)541458518752ULL));
stats[22]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018448896ULL),((void*)541468969728ULL));
stats[23]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018451968ULL),((void*)541468975872ULL));
stats[24]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545018455040ULL),((void*)541438045920ULL));
stats[25]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545018455552ULL),((void*)541431354080ULL));
stats[26]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545018456064ULL),((void*)541468969696ULL));
stats[27]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018456320ULL),((void*)541468982016ULL));
stats[28]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018459392ULL),((void*)541392885440ULL));
stats[29]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018462464ULL),((void*)541420049088ULL));
stats[30]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018465536ULL),((void*)541430500064ULL));
stats[31]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018468608ULL),((void*)541430506208ULL));
stats[32]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545018471680ULL),((void*)541399576256ULL));
stats[33]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545018472192ULL),((void*)541392884416ULL));
stats[34]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545018472704ULL),((void*)541430500032ULL));
stats[35]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018472960ULL),((void*)541430512352ULL));
stats[36]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018476032ULL),((void*)541347312288ULL));
stats[37]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018479104ULL),((void*)541381579424ULL));
stats[38]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018482176ULL),((void*)541392030400ULL));
stats[39]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018485248ULL),((void*)541392036544ULL));
stats[40]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545018488320ULL),((void*)541360687776ULL));
stats[41]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545018489344ULL),((void*)541347310240ULL));
stats[42]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545018490368ULL),((void*)541392030368ULL));
stats[43]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018490624ULL),((void*)541392042688ULL));
stats[44]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018493696ULL),((void*)541308423808ULL));
stats[45]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018496768ULL),((void*)541335587456ULL));
stats[46]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018499840ULL),((void*)541346038432ULL));
stats[47]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018502912ULL),((void*)541346044576ULL));
stats[48]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545018505984ULL),((void*)541315114624ULL));
stats[49]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545018506496ULL),((void*)541308422784ULL));
stats[50]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545018507008ULL),((void*)541346038400ULL));
stats[51]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018507264ULL),((void*)541346050720ULL));
stats[52]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018510336ULL),((void*)541269954144ULL));
stats[53]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018513408ULL),((void*)541297117792ULL));
stats[54]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018516480ULL),((void*)541307568768ULL));
stats[55]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018519552ULL),((void*)541307574912ULL));
stats[56]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545018522624ULL),((void*)541276644960ULL));
stats[57]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545018523136ULL),((void*)541269953120ULL));
stats[58]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545018523648ULL),((void*)541307568736ULL));
stats[59]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018523904ULL),((void*)541307581056ULL));
stats[60]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018526976ULL),((void*)541231484480ULL));
stats[61]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018530048ULL),((void*)541258648128ULL));
stats[62]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018533120ULL),((void*)541269099104ULL));
stats[63]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018536192ULL),((void*)541269105248ULL));
stats[64]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545018539264ULL),((void*)541238175296ULL));
stats[65]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545018539776ULL),((void*)541231483456ULL));
stats[66]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545018540288ULL),((void*)541269099072ULL));
stats[67]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018540544ULL),((void*)541269111392ULL));
stats[68]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018543616ULL),((void*)541193014816ULL));
stats[69]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018546688ULL),((void*)541220178464ULL));
stats[70]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018549760ULL),((void*)541230629440ULL));
stats[71]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018552832ULL),((void*)541230635584ULL));
stats[72]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545018555904ULL),((void*)541199705632ULL));
stats[73]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545018556416ULL),((void*)541193013792ULL));
stats[74]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545018556928ULL),((void*)541230629408ULL));
stats[75]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018557184ULL),((void*)541230641728ULL));
stats[76]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018560256ULL),((void*)541147441664ULL));
stats[77]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018563328ULL),((void*)541181708800ULL));
stats[78]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018566400ULL),((void*)541192159776ULL));
stats[79]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018569472ULL),((void*)541192165920ULL));
stats[80]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545018572544ULL),((void*)541160817152ULL));
stats[81]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545018573568ULL),((void*)541147439616ULL));
stats[82]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545018574592ULL),((void*)541192159744ULL));
stats[83]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018574848ULL),((void*)541192172064ULL));
stats[84]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018577920ULL),((void*)541108553184ULL));
stats[85]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018580992ULL),((void*)541135716832ULL));
stats[86]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018584064ULL),((void*)541146167808ULL));
stats[87]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018587136ULL),((void*)541146173952ULL));
stats[88]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545018590208ULL),((void*)541115244000ULL));
stats[89]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545018590720ULL),((void*)541108552160ULL));
stats[90]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545018591232ULL),((void*)541146167776ULL));
stats[91]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018591488ULL),((void*)541146180096ULL));
stats[92]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018594560ULL),((void*)541070083520ULL));
stats[93]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018597632ULL),((void*)541097247168ULL));
stats[94]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018600704ULL),((void*)541107698144ULL));
stats[95]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018603776ULL),((void*)541107704288ULL));
stats[96]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545018606848ULL),((void*)541076774336ULL));
stats[97]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545018607360ULL),((void*)541070082496ULL));
stats[98]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545018607872ULL),((void*)541107698112ULL));
stats[99]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018608128ULL),((void*)541107710432ULL));
stats[100]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018611200ULL),((void*)541031613856ULL));
stats[101]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018614272ULL),((void*)541058777504ULL));
stats[102]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018617344ULL),((void*)541069228480ULL));
stats[103]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018620416ULL),((void*)541069234624ULL));
stats[104]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545018623488ULL),((void*)541038304672ULL));
stats[105]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545018624000ULL),((void*)541031612832ULL));
stats[106]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545018624512ULL),((void*)541069228448ULL));
stats[107]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018624768ULL),((void*)541069240768ULL));
stats[108]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018627840ULL),((void*)540993144192ULL));
stats[109]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018630912ULL),((void*)541020307840ULL));
stats[110]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018633984ULL),((void*)541030758816ULL));
stats[111]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018637056ULL),((void*)541030764960ULL));
stats[112]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545018640128ULL),((void*)540999835008ULL));
stats[113]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545018640640ULL),((void*)540993143168ULL));
stats[114]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545018641152ULL),((void*)541030758784ULL));
stats[115]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018641408ULL),((void*)541030771104ULL));
stats[116]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018644480ULL),((void*)541547182912ULL));
stats[117]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018647552ULL),((void*)541581450048ULL));
stats[118]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018650624ULL),((void*)541591901024ULL));
stats[119]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018653696ULL),((void*)541591907168ULL));
stats[120]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545018656768ULL),((void*)541560558400ULL));
stats[121]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545018657792ULL),((void*)541547180864ULL));
stats[122]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545018658816ULL),((void*)541591900992ULL));
stats[123]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018659072ULL),((void*)541591913312ULL));
stats[124]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018662144ULL),((void*)542918204864ULL));
stats[125]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018665216ULL),((void*)542972526016ULL));
stats[126]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018668288ULL),((void*)542993004000ULL));
stats[127]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018671360ULL),((void*)542993010144ULL));
stats[128]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545018674432ULL),((void*)542931580352ULL));
stats[129]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545018675456ULL),((void*)542993003968ULL));
stats[130]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018675712ULL),((void*)542993016288ULL));
stats[131]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018678784ULL),((void*)542849235360ULL));
stats[132]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018681856ULL),((void*)542896453024ULL));
stats[133]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018684928ULL),((void*)542916931008ULL));
stats[134]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018688000ULL),((void*)542916937152ULL));
stats[135]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545018691072ULL),((void*)542855926176ULL));
stats[136]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545018691584ULL),((void*)542916930976ULL));
stats[137]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018691840ULL),((void*)542916943296ULL));
stats[138]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018694912ULL),((void*)542780684672ULL));
stats[139]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018697984ULL),((void*)542827902336ULL));
stats[140]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018701056ULL),((void*)542848380320ULL));
stats[141]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018704128ULL),((void*)542848386464ULL));
stats[142]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545018707200ULL),((void*)542787375488ULL));
stats[143]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545018707712ULL),((void*)542848380288ULL));
stats[144]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018707968ULL),((void*)542848392608ULL));
stats[145]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018711040ULL),((void*)542712133984ULL));
stats[146]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018714112ULL),((void*)542759351648ULL));
stats[147]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018717184ULL),((void*)542779829632ULL));
stats[148]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018720256ULL),((void*)542779835776ULL));
stats[149]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545018723328ULL),((void*)542718824800ULL));
stats[150]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545018723840ULL),((void*)542779829600ULL));
stats[151]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018724096ULL),((void*)542779841920ULL));
stats[152]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018727168ULL),((void*)542643583296ULL));
stats[153]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018730240ULL),((void*)542690800960ULL));
stats[154]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018733312ULL),((void*)542711278944ULL));
stats[155]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018736384ULL),((void*)542711285088ULL));
stats[156]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545018739456ULL),((void*)542650274112ULL));
stats[157]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545018739968ULL),((void*)542711278912ULL));
stats[158]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018740224ULL),((void*)542711291232ULL));
stats[159]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018743296ULL),((void*)542567929120ULL));
stats[160]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018746368ULL),((void*)542622250272ULL));
stats[161]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018749440ULL),((void*)542642728256ULL));
stats[162]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018752512ULL),((void*)542642734400ULL));
stats[163]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545018755584ULL),((void*)542581304608ULL));
stats[164]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545018756608ULL),((void*)542642728224ULL));
stats[165]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018756864ULL),((void*)542642740544ULL));
stats[166]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018759936ULL),((void*)542498959616ULL));
stats[167]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018763008ULL),((void*)542546177280ULL));
stats[168]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018766080ULL),((void*)542566655264ULL));
stats[169]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018769152ULL),((void*)542566661408ULL));
stats[170]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545018772224ULL),((void*)542505650432ULL));
stats[171]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545018772736ULL),((void*)542566655232ULL));
stats[172]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018772992ULL),((void*)542566667552ULL));
stats[173]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018776064ULL),((void*)542430408928ULL));
stats[174]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018779136ULL),((void*)542477626592ULL));
stats[175]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018782208ULL),((void*)542498104576ULL));
stats[176]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018785280ULL),((void*)542498110720ULL));
stats[177]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545018788352ULL),((void*)542437099744ULL));
stats[178]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545018788864ULL),((void*)542498104544ULL));
stats[179]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018789120ULL),((void*)542498116864ULL));
stats[180]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018792192ULL),((void*)542361858240ULL));
stats[181]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018795264ULL),((void*)542409075904ULL));
stats[182]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018798336ULL),((void*)542429553888ULL));
stats[183]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018801408ULL),((void*)542429560032ULL));
stats[184]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545018804480ULL),((void*)542368549056ULL));
stats[185]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545018804992ULL),((void*)542429553856ULL));
stats[186]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018805248ULL),((void*)542429566176ULL));
stats[187]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018808320ULL),((void*)542293307552ULL));
stats[188]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018811392ULL),((void*)542340525216ULL));
stats[189]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018814464ULL),((void*)542361003200ULL));
stats[190]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018817536ULL),((void*)542361009344ULL));
stats[191]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545018820608ULL),((void*)542299998368ULL));
stats[192]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545018821120ULL),((void*)542361003168ULL));
stats[193]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018821376ULL),((void*)542361015488ULL));
stats[194]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018824448ULL),((void*)542217653376ULL));
stats[195]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018827520ULL),((void*)542271974528ULL));
stats[196]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018830592ULL),((void*)542292452512ULL));
stats[197]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018833664ULL),((void*)542292458656ULL));
stats[198]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545018836736ULL),((void*)542231028864ULL));
stats[199]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545018837760ULL),((void*)542292452480ULL));
stats[200]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018838016ULL),((void*)542292464800ULL));
stats[201]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018841088ULL),((void*)542148683872ULL));
stats[202]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018844160ULL),((void*)542195901536ULL));
stats[203]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018847232ULL),((void*)542216379520ULL));
stats[204]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018850304ULL),((void*)542216385664ULL));
stats[205]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545018853376ULL),((void*)542155374688ULL));
stats[206]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545018853888ULL),((void*)542216379488ULL));
stats[207]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018854144ULL),((void*)542216391808ULL));
stats[208]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018857216ULL),((void*)542080133184ULL));
stats[209]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018860288ULL),((void*)542127350848ULL));
stats[210]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018863360ULL),((void*)542147828832ULL));
stats[211]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018866432ULL),((void*)542147834976ULL));
stats[212]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545018869504ULL),((void*)542086824000ULL));
stats[213]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545018870016ULL),((void*)542147828800ULL));
stats[214]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018870272ULL),((void*)542147841120ULL));
stats[215]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018873344ULL),((void*)542011582496ULL));
stats[216]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018876416ULL),((void*)542058800160ULL));
stats[217]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018879488ULL),((void*)542079278144ULL));
stats[218]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018882560ULL),((void*)542079284288ULL));
stats[219]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545018885632ULL),((void*)542018273312ULL));
stats[220]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545018886144ULL),((void*)542079278112ULL));
stats[221]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018886400ULL),((void*)542079290432ULL));
stats[222]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018889472ULL),((void*)541943031808ULL));
stats[223]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018892544ULL),((void*)541990249472ULL));
stats[224]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018895616ULL),((void*)542010727456ULL));
stats[225]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018898688ULL),((void*)542010733600ULL));
stats[226]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545018901760ULL),((void*)541949722624ULL));
stats[227]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545018902272ULL),((void*)542010727424ULL));
stats[228]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018902528ULL),((void*)542010739744ULL));
stats[229]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018905600ULL),((void*)541867377632ULL));
stats[230]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018908672ULL),((void*)541921698784ULL));
stats[231]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018911744ULL),((void*)541942176768ULL));
stats[232]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018914816ULL),((void*)541942182912ULL));
stats[233]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064227328ULL)(((void*)545018917888ULL),((void*)541880753120ULL));
stats[234]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545018918912ULL),((void*)541942176736ULL));
stats[235]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018919168ULL),((void*)541942189056ULL));
stats[236]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018922240ULL),((void*)541798408128ULL));
stats[237]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018925312ULL),((void*)541845625792ULL));
stats[238]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018928384ULL),((void*)541866103776ULL));
stats[239]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018931456ULL),((void*)541866109920ULL));
stats[240]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545018934528ULL),((void*)541805098944ULL));
stats[241]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545018935040ULL),((void*)541866103744ULL));
stats[242]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018935296ULL),((void*)541866116064ULL));
stats[243]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018938368ULL),((void*)541729857440ULL));
stats[244]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018941440ULL),((void*)541777075104ULL));
stats[245]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018944512ULL),((void*)541797553088ULL));
stats[246]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018947584ULL),((void*)541797559232ULL));
stats[247]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545018950656ULL),((void*)541736548256ULL));
stats[248]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545018951168ULL),((void*)541797553056ULL));
stats[249]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018951424ULL),((void*)541797565376ULL));
stats[250]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018954496ULL),((void*)541661306752ULL));
stats[251]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018957568ULL),((void*)541708524416ULL));
stats[252]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018960640ULL),((void*)541729002400ULL));
stats[253]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018963712ULL),((void*)541729008544ULL));
stats[254]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545018966784ULL),((void*)541667997568ULL));
stats[255]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545018967296ULL),((void*)541729002368ULL));
stats[256]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018967552ULL),((void*)541729014688ULL));
stats[257]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018970624ULL),((void*)541592756064ULL));
stats[258]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018973696ULL),((void*)541639973728ULL));
stats[259]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018976768ULL),((void*)541660451712ULL));
stats[260]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018979840ULL),((void*)541660457856ULL));
stats[261]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064235520ULL)(((void*)545018982912ULL),((void*)541599446880ULL));
stats[262]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064231424ULL)(((void*)545018983424ULL),((void*)541660451680ULL));
stats[263]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548064239616ULL)(((void*)545018983680ULL),((void*)541660464000ULL));
stats[264]=now()-begin;}
{U64 begin=now();
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017339904ULL),((void*)548224057344ULL),8UL);
stats[265]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))548064219136ULL)(((void*)545018986752ULL),((void*)530611818880ULL),((char*)input0+0),((void*)545018408960ULL));
stats[266]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))548064194560ULL)(((void*)545018989824ULL),((void*)523148709248ULL),((char*)input0+0),((void*)545018409216ULL));
stats[267]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))545054171136ULL)(((void*)545019007744ULL),((void*)545929936896ULL),((void*)545017339904ULL));
stats[268]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061827072ULL)(((void*)545020056320ULL),((void*)545018986752ULL));
stats[269]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061827072ULL)(((void*)545020062464ULL),((void*)545018986752ULL));
stats[270]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545018408960ULL));
stats[271]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000270;}
stats[272]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000271;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762253312ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000271;stats[0]++;stats[1]+=3;}
stats[273]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,35840UL))return 2000272;
stats[274]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))548061622272ULL)(((void*)545020068608ULL),((void*)545016272640ULL),((void*)545018408960ULL),((void*)548065439744ULL));
stats[275]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061618176ULL)(((void*)545018408960ULL),((void*)545020068608ULL));
stats[276]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))548061614080ULL)(((void*)545020104448ULL),((void*)545020068608ULL),((void*)545018408960ULL),((void*)538069293440ULL),((void*)545018989824ULL));
stats[277]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061609984ULL)(((void*)545020056320ULL),((void*)545020104448ULL));
stats[278]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061605888ULL)(((void*)545020057344ULL),((void*)545020104448ULL));
stats[279]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061601792ULL)(((void*)545020058368ULL),((void*)545020104448ULL));
stats[280]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061597696ULL)(((void*)545020059392ULL),((void*)545020104448ULL));
stats[281]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061593600ULL)(((void*)545020060416ULL),((void*)545020104448ULL));
stats[282]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061589504ULL)(((void*)545020061440ULL),((void*)545020104448ULL));
stats[283]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061585408ULL)(((void*)545018986752ULL),((void*)545020104448ULL));
stats[284]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061581312ULL)(((void*)545018987776ULL),((void*)545020104448ULL));
stats[285]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061577216ULL)(((void*)545018988800ULL),((void*)545020104448ULL));
stats[286]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061573120ULL)(((void*)545018989824ULL),((void*)545020104448ULL));
stats[287]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061569024ULL)(((void*)545018990848ULL),((void*)545020104448ULL));
stats[288]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061564928ULL)(((void*)545018991872ULL),((void*)545020104448ULL));
stats[289]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061560832ULL)(((void*)545018992896ULL),((void*)545020104448ULL));
stats[290]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061556736ULL)(((void*)545018993920ULL),((void*)545020104448ULL));
stats[291]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061552640ULL)(((void*)545018994944ULL),((void*)545020104448ULL));
stats[292]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061548544ULL)(((void*)545018995968ULL),((void*)545020104448ULL));
stats[293]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061544448ULL)(((void*)545018996992ULL),((void*)545020104448ULL));
stats[294]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061540352ULL)(((void*)545018998016ULL),((void*)545020104448ULL));
stats[295]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061536256ULL)(((void*)545018999040ULL),((void*)545020104448ULL));
stats[296]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061532160ULL)(((void*)545019000064ULL),((void*)545020104448ULL));
stats[297]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061528064ULL)(((void*)545019001088ULL),((void*)545020104448ULL));
stats[298]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061523968ULL)(((void*)545019002112ULL),((void*)545020104448ULL));
stats[299]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061519872ULL)(((void*)545019003136ULL),((void*)545020104448ULL));
stats[300]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061515776ULL)(((void*)545019004160ULL),((void*)545020104448ULL));
stats[301]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061511680ULL)(((void*)545019005184ULL),((void*)545020104448ULL));
stats[302]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061507584ULL)(((void*)545019006208ULL),((void*)545020104448ULL));
stats[303]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061503488ULL)(((void*)545020068608ULL),((void*)545020104448ULL));
stats[304]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061499392ULL)(((void*)545020069632ULL),((void*)545020104448ULL));
stats[305]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061495296ULL)(((void*)545020070656ULL),((void*)545020104448ULL));
stats[306]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061491200ULL)(((void*)545020071680ULL),((void*)545020104448ULL));
stats[307]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061487104ULL)(((void*)545020072704ULL),((void*)545020104448ULL));
stats[308]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061483008ULL)(((void*)545020073728ULL),((void*)545020104448ULL));
stats[309]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061478912ULL)(((void*)545020074752ULL),((void*)545020104448ULL));
stats[310]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061474816ULL)(((void*)545020075776ULL),((void*)545020104448ULL));
stats[311]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061470720ULL)(((void*)545020076800ULL),((void*)545020104448ULL));
stats[312]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018408960ULL),((void*)545020062464ULL));
stats[313]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545018409216ULL),value0);
stats[314]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545019007232ULL));
stats[315]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020077824ULL),((void*)545020062464ULL),((void*)545018408960ULL),((void*)545018627840ULL));
stats[316]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020077824ULL),((void*)545019007488ULL));
stats[317]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000316;}
stats[318]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000317;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762255360ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000317;stats[0]++;stats[1]+=3;}
stats[319]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,10240UL))return 2000318;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),10240UL);
stats[320]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789144064ULL)(((void*)545020077824ULL),((void*)545017341696ULL),((void*)545019007488ULL),((void*)548223934464ULL));
stats[321]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789139968ULL)(((void*)545018408960ULL),((void*)545020077824ULL));
stats[322]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789135872ULL)(((void*)545019007488ULL),((void*)545020077824ULL));
stats[323]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789131776ULL)(((void*)545018627840ULL),((void*)545020077824ULL));
stats[324]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547789127680ULL)(((void*)545020088064ULL),((void*)545020077824ULL),((void*)545018408960ULL),((void*)545018640128ULL),((void*)545930379264ULL),value0);
stats[325]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))547789123584ULL)(((void*)547496861696ULL),((void*)545020077824ULL),((void*)545019007488ULL),((void*)545018640640ULL),((void*)545930379264ULL),((void*)545018627840ULL),value0);
stats[326]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545020077824ULL),((void*)545020088064ULL),((void*)547496861696ULL),((void*)545018409216ULL));
stats[327]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545020086016ULL),((void*)545020077824ULL));
stats[328]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016270848ULL),((void*)545020086016ULL),((void*)545019007488ULL));
stats[329]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000328;}
stats[330]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000329;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762257408ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000329;stats[0]++;stats[1]+=3;}
stats[331]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016273152ULL,6144UL))return 2000330;
stats[332]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020077824ULL),((void*)545016273152ULL),((void*)545019007488ULL),((void*)548208164864ULL));
stats[333]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007488ULL),((void*)545020077824ULL));
stats[334]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545020083968ULL),((void*)545020062464ULL),((void*)545020077824ULL),((void*)545019007488ULL),((void*)545018633984ULL));
stats[335]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007488ULL),((void*)545020083968ULL));
stats[336]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020062464ULL),((void*)545020083968ULL),((void*)545019007488ULL),((void*)545018630912ULL));
stats[337]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020062464ULL),((void*)545019007488ULL));
stats[338]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000337;}
stats[339]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000338;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762259456ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000338;stats[0]++;stats[1]+=3;}
stats[340]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,49152UL))return 2000339;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),49152UL);
stats[341]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545020090112ULL),((void*)545017341696ULL),((void*)545019007488ULL),((void*)548223664128ULL));
stats[342]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545020139264ULL),((void*)545020090112ULL));
stats[343]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545020163840ULL),((void*)545020090112ULL));
stats[344]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545020090112ULL),((void*)545020139264ULL),((void*)545020163840ULL),((void*)545019007232ULL));
stats[345]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545020114688ULL),((void*)545020090112ULL));
stats[346]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545018627840ULL),((void*)545020090112ULL));
stats[347]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545020090112ULL),((void*)545020114688ULL));
stats[348]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545020106496ULL),((void*)545018627840ULL));
stats[349]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545020090112ULL),((void*)545018408960ULL));
stats[350]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016275200ULL),((void*)545020106496ULL),((void*)545018409216ULL));
stats[351]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000350;}
stats[352]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000351;}
stats[353]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000352;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762261504ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000352;stats[0]++;stats[1]+=3;}
stats[354]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016275200ULL)[r];unsigned b=((const unsigned*)545016275200ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000353;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762263552ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000353;stats[0]++;stats[1]+=3;}
stats[355]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016277504ULL,6144UL))return 2000354;
stats[356]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016283648ULL,6144UL))return 2000355;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017339904ULL),((void*)545016283648ULL),6144UL);
stats[357]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020077824ULL),((void*)545016277504ULL),((void*)545018408960ULL),((void*)548208558080ULL));
stats[358]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020062464ULL),((void*)545017339904ULL),((void*)545018409216ULL),((void*)548208336896ULL));
stats[359]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545019007232ULL),((void*)545020077824ULL),((void*)545020062464ULL));
stats[360]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545018627840ULL),((void*)545020083968ULL),((void*)545020077824ULL),((void*)545020062464ULL),((void*)545019007232ULL),((void*)545018637056ULL));
stats[361]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545020062464ULL),((void*)545018627840ULL));
stats[362]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020062464ULL),((void*)545018408960ULL));
stats[363]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000362;}
stats[364]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000363;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762265600ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000363;stats[0]++;stats[1]+=3;}
stats[365]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,1024UL))return 2000364;
stats[366]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545020062464ULL),((void*)545016272640ULL),((void*)545018408960ULL),((void*)548208156672ULL));
stats[367]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545020063488ULL),((void*)545020062464ULL),((void*)545020056320ULL));
stats[368]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545016270848ULL),((void*)545020063488ULL),((void*)545019007232ULL));
stats[369]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000368;}
stats[370]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000369;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762267648ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000369;stats[0]++;stats[1]+=3;}
stats[371]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016271616ULL,6144UL))return 2000370;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017340672ULL),((void*)545016271616ULL),6144UL);
stats[372]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020062464ULL),((void*)545017340672ULL),((void*)545019007232ULL),((void*)548113764352ULL));
stats[373]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018408960ULL),((void*)545020062464ULL));
stats[374]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545018633984ULL),((void*)545018627840ULL),((void*)545020062464ULL),((void*)545018408960ULL),((void*)545018641408ULL),((void*)545018641152ULL));
stats[375]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545018633984ULL));
stats[376]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545019007488ULL),value0);
stats[377]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545018408960ULL));
stats[378]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545018627840ULL),((void*)545018633984ULL),((void*)545019007232ULL),((void*)545018611200ULL));
stats[379]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545018627840ULL),((void*)545018409216ULL));
stats[380]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000379;}
stats[381]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000380;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762269696ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000380;stats[0]++;stats[1]+=3;}
stats[382]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,10240UL))return 2000381;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),10240UL);
stats[383]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789144064ULL)(((void*)545020077824ULL),((void*)545017341696ULL),((void*)545018409216ULL),((void*)548223791104ULL));
stats[384]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789139968ULL)(((void*)545019007232ULL),((void*)545020077824ULL));
stats[385]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789135872ULL)(((void*)545018409216ULL),((void*)545020077824ULL));
stats[386]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789131776ULL)(((void*)545020056320ULL),((void*)545020077824ULL));
stats[387]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547789127680ULL)(((void*)545020088064ULL),((void*)545020077824ULL),((void*)545019007232ULL),((void*)545018623488ULL),((void*)545930379264ULL),value0);
stats[388]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))547789123584ULL)(((void*)547400916992ULL),((void*)545020077824ULL),((void*)545018409216ULL),((void*)545018624000ULL),((void*)545930379264ULL),((void*)545020056320ULL),value0);
stats[389]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545020077824ULL),((void*)545020088064ULL),((void*)547400916992ULL),((void*)545019007488ULL));
stats[390]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545020086016ULL),((void*)545020077824ULL));
stats[391]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016270848ULL),((void*)545020086016ULL),((void*)545018409216ULL));
stats[392]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000391;}
stats[393]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000392;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762271744ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000392;stats[0]++;stats[1]+=3;}
stats[394]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016273152ULL,6144UL))return 2000393;
stats[395]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020062464ULL),((void*)545016273152ULL),((void*)545018409216ULL),((void*)548112867328ULL));
stats[396]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018409216ULL),((void*)545020062464ULL));
stats[397]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545018627840ULL),((void*)545018633984ULL),((void*)545020062464ULL),((void*)545018409216ULL),((void*)545018617344ULL));
stats[398]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018409216ULL),((void*)545018627840ULL));
stats[399]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020062464ULL),((void*)545018627840ULL),((void*)545018409216ULL),((void*)545018614272ULL));
stats[400]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020062464ULL),((void*)545018409216ULL));
stats[401]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000400;}
stats[402]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000401;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762273792ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000401;stats[0]++;stats[1]+=3;}
stats[403]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,49152UL))return 2000402;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),49152UL);
stats[404]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545020077824ULL),((void*)545017341696ULL),((void*)545018409216ULL),((void*)548223533056ULL));
stats[405]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545020126976ULL),((void*)545020077824ULL));
stats[406]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545020151552ULL),((void*)545020077824ULL));
stats[407]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545020077824ULL),((void*)545020126976ULL),((void*)545020151552ULL),((void*)545018408960ULL));
stats[408]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545020102400ULL),((void*)545020077824ULL));
stats[409]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545018611200ULL),((void*)545020077824ULL));
stats[410]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545020077824ULL),((void*)545020102400ULL));
stats[411]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545018633984ULL),((void*)545018611200ULL));
stats[412]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545020077824ULL),((void*)545019007232ULL));
stats[413]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016275200ULL),((void*)545018633984ULL),((void*)545019007488ULL));
stats[414]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000413;}
stats[415]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000414;}
stats[416]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000415;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762275840ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000415;stats[0]++;stats[1]+=3;}
stats[417]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016275200ULL)[r];unsigned b=((const unsigned*)545016275200ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000416;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762277888ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000416;stats[0]++;stats[1]+=3;}
stats[418]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016277504ULL,6144UL))return 2000417;
stats[419]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016283648ULL,6144UL))return 2000418;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017339904ULL),((void*)545016283648ULL),6144UL);
stats[420]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020062464ULL),((void*)545016277504ULL),((void*)545019007232ULL),((void*)548112883712ULL));
stats[421]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018611200ULL),((void*)545017339904ULL),((void*)545019007488ULL),((void*)548112875520ULL));
stats[422]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545018408960ULL),((void*)545020062464ULL),((void*)545018611200ULL));
stats[423]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545018633984ULL),((void*)545018627840ULL),((void*)545020062464ULL),((void*)545018611200ULL),((void*)545018408960ULL),((void*)545018620416ULL));
stats[424]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545018627840ULL),((void*)545018633984ULL));
stats[425]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545018627840ULL),((void*)545019007232ULL));
stats[426]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000425;}
stats[427]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000426;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762279936ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000426;stats[0]++;stats[1]+=3;}
stats[428]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,1024UL))return 2000427;
stats[429]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545020056320ULL),((void*)545016272640ULL),((void*)545019007232ULL),((void*)548112863232ULL));
stats[430]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545018640128ULL),((void*)545020056320ULL),((void*)545020057344ULL));
stats[431]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545016270848ULL),((void*)545018640128ULL),((void*)545018408960ULL));
stats[432]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000431;}
stats[433]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000432;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762281984ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000432;stats[0]++;stats[1]+=3;}
stats[434]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016271616ULL,6144UL))return 2000433;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017340672ULL),((void*)545016271616ULL),6144UL);
stats[435]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020062464ULL),((void*)545017340672ULL),((void*)545018408960ULL),((void*)548112855040ULL));
stats[436]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545020062464ULL));
stats[437]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545018627840ULL),((void*)545018633984ULL),((void*)545020062464ULL),((void*)545019007232ULL),((void*)545018624768ULL),((void*)545018624512ULL));
stats[438]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018408960ULL),((void*)545018627840ULL));
stats[439]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545018409216ULL),value0);
stats[440]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545019007232ULL));
stats[441]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020062464ULL),((void*)545018627840ULL),((void*)545018408960ULL),((void*)545018594560ULL));
stats[442]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020062464ULL),((void*)545019007488ULL));
stats[443]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000442;}
stats[444]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000443;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762284032ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000443;stats[0]++;stats[1]+=3;}
stats[445]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,10240UL))return 2000444;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),10240UL);
stats[446]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789144064ULL)(((void*)545018633984ULL),((void*)545017341696ULL),((void*)545019007488ULL),((void*)548223438848ULL));
stats[447]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789139968ULL)(((void*)545018408960ULL),((void*)545018633984ULL));
stats[448]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789135872ULL)(((void*)545018644224ULL),((void*)545018633984ULL));
stats[449]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789131776ULL)(((void*)545019007488ULL),((void*)545018633984ULL));
stats[450]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547789127680ULL)(((void*)545018611200ULL),((void*)545018633984ULL),((void*)545018408960ULL),((void*)545018606848ULL),((void*)545930379264ULL),value0);
stats[451]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))547789123584ULL)(((void*)546498789376ULL),((void*)545018633984ULL),((void*)545018644224ULL),((void*)545018607360ULL),((void*)545930379264ULL),((void*)545019007488ULL),value0);
stats[452]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545018619392ULL),((void*)545018611200ULL),((void*)546498789376ULL),((void*)545018409216ULL));
stats[453]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545018611200ULL),((void*)545018619392ULL));
stats[454]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016270848ULL),((void*)545018611200ULL),((void*)545019007488ULL));
stats[455]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000454;}
stats[456]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000455;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762286080ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000455;stats[0]++;stats[1]+=3;}
stats[457]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016273152ULL,6144UL))return 2000456;
stats[458]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020062464ULL),((void*)545016273152ULL),((void*)545019007488ULL),((void*)548112830464ULL));
stats[459]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007488ULL),((void*)545020062464ULL));
stats[460]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545018633984ULL),((void*)545018627840ULL),((void*)545020062464ULL),((void*)545019007488ULL),((void*)545018600704ULL));
stats[461]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007488ULL),((void*)545018633984ULL));
stats[462]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020062464ULL),((void*)545018633984ULL),((void*)545019007488ULL),((void*)545018597632ULL));
stats[463]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020062464ULL),((void*)545019007488ULL));
stats[464]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000463;}
stats[465]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000464;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762288128ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000464;stats[0]++;stats[1]+=3;}
stats[466]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,49152UL))return 2000465;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),49152UL);
stats[467]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545020077824ULL),((void*)545017341696ULL),((void*)545019007488ULL),((void*)548214247424ULL));
stats[468]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545020126976ULL),((void*)545020077824ULL));
stats[469]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545020151552ULL),((void*)545020077824ULL));
stats[470]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545020077824ULL),((void*)545020126976ULL),((void*)545020151552ULL),((void*)545019007232ULL));
stats[471]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545018611200ULL),((void*)545020077824ULL));
stats[472]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545018594560ULL),((void*)545020077824ULL));
stats[473]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545020077824ULL),((void*)545018611200ULL));
stats[474]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545018611200ULL),((void*)545018594560ULL));
stats[475]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545020077824ULL),((void*)545018408960ULL));
stats[476]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016275200ULL),((void*)545018611200ULL),((void*)545018409216ULL));
stats[477]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000476;}
stats[478]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000477;}
stats[479]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000478;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762290176ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000478;stats[0]++;stats[1]+=3;}
stats[480]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016275200ULL)[r];unsigned b=((const unsigned*)545016275200ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000479;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762292224ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000479;stats[0]++;stats[1]+=3;}
stats[481]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016277504ULL,6144UL))return 2000480;
stats[482]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016283648ULL,6144UL))return 2000481;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017339904ULL),((void*)545016283648ULL),6144UL);
stats[483]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020062464ULL),((void*)545016277504ULL),((void*)545018408960ULL),((void*)548112846848ULL));
stats[484]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018594560ULL),((void*)545017339904ULL),((void*)545018409216ULL),((void*)548112838656ULL));
stats[485]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545019007232ULL),((void*)545020062464ULL),((void*)545018594560ULL));
stats[486]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545018611200ULL),((void*)545018633984ULL),((void*)545020062464ULL),((void*)545018594560ULL),((void*)545019007232ULL),((void*)545018603776ULL));
stats[487]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545020062464ULL),((void*)545018611200ULL));
stats[488]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020062464ULL),((void*)545018408960ULL));
stats[489]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000488;}
stats[490]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000489;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762294272ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000489;stats[0]++;stats[1]+=3;}
stats[491]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,1024UL))return 2000490;
stats[492]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545020056320ULL),((void*)545016272640ULL),((void*)545018408960ULL),((void*)548112826368ULL));
stats[493]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545020057344ULL),((void*)545020056320ULL),((void*)545020058368ULL));
stats[494]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545016270848ULL),((void*)545020057344ULL),((void*)545019007232ULL));
stats[495]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000494;}
stats[496]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000495;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762296320ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000495;stats[0]++;stats[1]+=3;}
stats[497]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016271616ULL,6144UL))return 2000496;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017340672ULL),((void*)545016271616ULL),6144UL);
stats[498]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020062464ULL),((void*)545017340672ULL),((void*)545019007232ULL),((void*)548112818176ULL));
stats[499]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018408960ULL),((void*)545020062464ULL));
stats[500]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545018594560ULL),((void*)545018611200ULL),((void*)545020062464ULL),((void*)545018408960ULL),((void*)545018608128ULL),((void*)545018607872ULL));
stats[501]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545018594560ULL));
stats[502]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545019007488ULL),value0);
stats[503]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545018408960ULL));
stats[504]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020062464ULL),((void*)545018594560ULL),((void*)545019007232ULL),((void*)545018577920ULL));
stats[505]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020062464ULL),((void*)545018409216ULL));
stats[506]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000505;}
stats[507]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000506;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762298368ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000506;stats[0]++;stats[1]+=3;}
stats[508]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,10240UL))return 2000507;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),10240UL);
stats[509]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789144064ULL)(((void*)545018600704ULL),((void*)545017341696ULL),((void*)545018409216ULL),((void*)548223426560ULL));
stats[510]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789139968ULL)(((void*)545019007232ULL),((void*)545018600704ULL));
stats[511]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789135872ULL)(((void*)545018409216ULL),((void*)545018600704ULL));
stats[512]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789131776ULL)(((void*)545020056320ULL),((void*)545018600704ULL));
stats[513]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547789127680ULL)(((void*)545018610944ULL),((void*)545018600704ULL),((void*)545019007232ULL),((void*)545018590208ULL),((void*)545930379264ULL),value0);
stats[514]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))547789123584ULL)(((void*)546486992896ULL),((void*)545018600704ULL),((void*)545018409216ULL),((void*)545018590720ULL),((void*)545930379264ULL),((void*)545020056320ULL),value0);
stats[515]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545018600704ULL),((void*)545018610944ULL),((void*)546486992896ULL),((void*)545019007488ULL));
stats[516]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545018608896ULL),((void*)545018600704ULL));
stats[517]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016270848ULL),((void*)545018608896ULL),((void*)545018409216ULL));
stats[518]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000517;}
stats[519]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000518;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762300416ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000518;stats[0]++;stats[1]+=3;}
stats[520]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016273152ULL,6144UL))return 2000519;
stats[521]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020062464ULL),((void*)545016273152ULL),((void*)545018409216ULL),((void*)548111745024ULL));
stats[522]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018409216ULL),((void*)545020062464ULL));
stats[523]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545018600704ULL),((void*)545018594560ULL),((void*)545020062464ULL),((void*)545018409216ULL),((void*)545018584064ULL));
stats[524]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018409216ULL),((void*)545018600704ULL));
stats[525]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545018594560ULL),((void*)545018600704ULL),((void*)545018409216ULL),((void*)545018580992ULL));
stats[526]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545018594560ULL),((void*)545018409216ULL));
stats[527]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000526;}
stats[528]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000527;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762302464ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000527;stats[0]++;stats[1]+=3;}
stats[529]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,49152UL))return 2000528;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),49152UL);
stats[530]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545020077824ULL),((void*)545017341696ULL),((void*)545018409216ULL),((void*)548214198272ULL));
stats[531]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545018606848ULL),((void*)545020077824ULL));
stats[532]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545020126976ULL),((void*)545020077824ULL));
stats[533]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545020077824ULL),((void*)545018606848ULL),((void*)545020126976ULL),((void*)545018408960ULL));
stats[534]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545018606848ULL),((void*)545020077824ULL));
stats[535]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545018577920ULL),((void*)545020077824ULL));
stats[536]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018623232ULL),((void*)545018606848ULL));
stats[537]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545018606848ULL),((void*)545018577920ULL));
stats[538]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545018623232ULL),((void*)545019007232ULL));
stats[539]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016275200ULL),((void*)545018606848ULL),((void*)545019007488ULL));
stats[540]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000539;}
stats[541]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000540;}
stats[542]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000541;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762304512ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000541;stats[0]++;stats[1]+=3;}
stats[543]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016275200ULL)[r];unsigned b=((const unsigned*)545016275200ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000542;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762306560ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000542;stats[0]++;stats[1]+=3;}
stats[544]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016277504ULL,6144UL))return 2000543;
stats[545]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016283648ULL,6144UL))return 2000544;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017339904ULL),((void*)545016283648ULL),6144UL);
stats[546]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020062464ULL),((void*)545016277504ULL),((void*)545019007232ULL),((void*)548112809984ULL));
stats[547]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018594560ULL),((void*)545017339904ULL),((void*)545019007488ULL),((void*)548111753216ULL));
stats[548]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545018408960ULL),((void*)545020062464ULL),((void*)545018594560ULL));
stats[549]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545018577920ULL),((void*)545018600704ULL),((void*)545020062464ULL),((void*)545018594560ULL),((void*)545018408960ULL),((void*)545018587136ULL));
stats[550]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545020062464ULL),((void*)545018577920ULL));
stats[551]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020062464ULL),((void*)545019007232ULL));
stats[552]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000551;}
stats[553]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000552;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762308608ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000552;stats[0]++;stats[1]+=3;}
stats[554]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,1024UL))return 2000553;
stats[555]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545020056320ULL),((void*)545016272640ULL),((void*)545019007232ULL),((void*)548111740928ULL));
stats[556]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545020057344ULL),((void*)545020056320ULL),((void*)545020059392ULL));
stats[557]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545016270848ULL),((void*)545020057344ULL),((void*)545018408960ULL));
stats[558]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000557;}
stats[559]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000558;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762310656ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000558;stats[0]++;stats[1]+=3;}
stats[560]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016271616ULL,6144UL))return 2000559;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017340672ULL),((void*)545016271616ULL),6144UL);
stats[561]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020062464ULL),((void*)545017340672ULL),((void*)545018408960ULL),((void*)548111732736ULL));
stats[562]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545020062464ULL));
stats[563]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545018584064ULL),((void*)545018577920ULL),((void*)545020062464ULL),((void*)545019007232ULL),((void*)545018591488ULL),((void*)545018591232ULL));
stats[564]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018408960ULL),((void*)545018584064ULL));
stats[565]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545018409216ULL),value0);
stats[566]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545019007232ULL));
stats[567]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545018577920ULL),((void*)545018584064ULL),((void*)545018408960ULL),((void*)545018560256ULL));
stats[568]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545018577920ULL),((void*)545019007488ULL));
stats[569]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000568;}
stats[570]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000569;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762312704ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000569;stats[0]++;stats[1]+=3;}
stats[571]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,20480UL))return 2000570;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),20480UL);
stats[572]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547788808192ULL)(((void*)545018590208ULL),((void*)545017341696ULL),((void*)545019007488ULL),((void*)548223406080ULL));
stats[573]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547788804096ULL)(((void*)545018408960ULL),((void*)545018590208ULL));
stats[574]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547788800000ULL)(((void*)545019007488ULL),((void*)545018590208ULL));
stats[575]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547788795904ULL)(((void*)545018560256ULL),((void*)545018590208ULL));
stats[576]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547788791808ULL)(((void*)545018610688ULL),((void*)545018590208ULL),((void*)545018408960ULL),((void*)545018572544ULL),((void*)545546043392ULL),value0);
stats[577]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))547788787712ULL)(((void*)545997291520ULL),((void*)545018590208ULL),((void*)545019007488ULL),((void*)545018573568ULL),((void*)545546043392ULL),((void*)545018560256ULL),value0);
stats[578]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547788783616ULL)(((void*)545018627072ULL),((void*)545018610688ULL),((void*)545997291520ULL),((void*)545018409216ULL));
stats[579]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018590208ULL),((void*)545018627072ULL));
stats[580]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545018590208ULL),((void*)545019007488ULL));
stats[581]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000580;}
stats[582]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000581;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762314752ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000581;stats[0]++;stats[1]+=3;}
stats[583]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016275200ULL,6144UL))return 2000582;
stats[584]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020062464ULL),((void*)545016275200ULL),((void*)545019007488ULL),((void*)548074041344ULL));
stats[585]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007488ULL),((void*)545020062464ULL));
stats[586]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545018577920ULL),((void*)545018584064ULL),((void*)545020062464ULL),((void*)545019007488ULL),((void*)545018566400ULL));
stats[587]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007488ULL),((void*)545018577920ULL));
stats[588]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020062464ULL),((void*)545018577920ULL),((void*)545019007488ULL),((void*)545018563328ULL));
stats[589]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020062464ULL),((void*)545019007488ULL));
stats[590]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000589;}
stats[591]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000590;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762316800ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000590;stats[0]++;stats[1]+=3;}
stats[592]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,49152UL))return 2000591;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),49152UL);
stats[593]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545018584064ULL),((void*)545017341696ULL),((void*)545019007488ULL),((void*)548212785152ULL));
stats[594]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545020077824ULL),((void*)545018584064ULL));
stats[595]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545020102400ULL),((void*)545018584064ULL));
stats[596]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545018584064ULL),((void*)545020077824ULL),((void*)545020102400ULL),((void*)545019007232ULL));
stats[597]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545018608640ULL),((void*)545018584064ULL));
stats[598]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545018560256ULL),((void*)545018584064ULL));
stats[599]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018625024ULL),((void*)545018608640ULL));
stats[600]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545018584064ULL),((void*)545018560256ULL));
stats[601]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545018625024ULL),((void*)545018408960ULL));
stats[602]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016275200ULL),((void*)545018584064ULL),((void*)545018409216ULL));
stats[603]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000602;}
stats[604]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000603;}
stats[605]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000604;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762318848ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000604;stats[0]++;stats[1]+=3;}
stats[606]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016275200ULL)[r];unsigned b=((const unsigned*)545016275200ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000605;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762320896ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000605;stats[0]++;stats[1]+=3;}
stats[607]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016277504ULL,6144UL))return 2000606;
stats[608]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016283648ULL,6144UL))return 2000607;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017339904ULL),((void*)545016283648ULL),6144UL);
stats[609]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020062464ULL),((void*)545016277504ULL),((void*)545018408960ULL),((void*)548111724544ULL));
stats[610]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018560256ULL),((void*)545017339904ULL),((void*)545018409216ULL),((void*)548074049536ULL));
stats[611]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545019007232ULL),((void*)545020062464ULL),((void*)545018560256ULL));
stats[612]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545018584064ULL),((void*)545018577920ULL),((void*)545020062464ULL),((void*)545018560256ULL),((void*)545019007232ULL),((void*)545018569472ULL));
stats[613]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545018577920ULL),((void*)545018584064ULL));
stats[614]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545018577920ULL),((void*)545018408960ULL));
stats[615]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000614;}
stats[616]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000615;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762322944ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000615;stats[0]++;stats[1]+=3;}
stats[617]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,1024UL))return 2000616;
stats[618]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545020056320ULL),((void*)545016272640ULL),((void*)545018408960ULL),((void*)548072067072ULL));
stats[619]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545020057344ULL),((void*)545020056320ULL),((void*)545020060416ULL));
stats[620]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545016270848ULL),((void*)545020057344ULL),((void*)545019007232ULL));
stats[621]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000620;}
stats[622]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000621;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762324992ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000621;stats[0]++;stats[1]+=3;}
stats[623]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016271616ULL,6144UL))return 2000622;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017340672ULL),((void*)545016271616ULL),6144UL);
stats[624]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020062464ULL),((void*)545017340672ULL),((void*)545019007232ULL),((void*)548072460288ULL));
stats[625]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018408960ULL),((void*)545020062464ULL));
stats[626]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545018577920ULL),((void*)545018584064ULL),((void*)545020062464ULL),((void*)545018408960ULL),((void*)545018574848ULL),((void*)545018574592ULL));
stats[627]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545018577920ULL));
stats[628]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545019007488ULL),value0);
stats[629]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545018408960ULL));
stats[630]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020062464ULL),((void*)545018577920ULL),((void*)545019007232ULL),((void*)545018543616ULL));
stats[631]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020062464ULL),((void*)545018409216ULL));
stats[632]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000631;}
stats[633]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000632;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762327040ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000632;stats[0]++;stats[1]+=3;}
stats[634]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,10240UL))return 2000633;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),10240UL);
stats[635]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789144064ULL)(((void*)545018560256ULL),((void*)545017341696ULL),((void*)545018409216ULL),((void*)548223393792ULL));
stats[636]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789139968ULL)(((void*)545019007232ULL),((void*)545018560256ULL));
stats[637]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789135872ULL)(((void*)545018409216ULL),((void*)545018560256ULL));
stats[638]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789131776ULL)(((void*)545018543616ULL),((void*)545018560256ULL));
stats[639]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547789127680ULL)(((void*)545018584064ULL),((void*)545018560256ULL),((void*)545019007232ULL),((void*)545018555904ULL),((void*)545930379264ULL),value0);
stats[640]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))547789123584ULL)(((void*)545996767232ULL),((void*)545018560256ULL),((void*)545018409216ULL),((void*)545018556416ULL),((void*)545930379264ULL),((void*)545018543616ULL),value0);
stats[641]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545018560256ULL),((void*)545018584064ULL),((void*)545996767232ULL),((void*)545019007488ULL));
stats[642]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545018568448ULL),((void*)545018560256ULL));
stats[643]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016270848ULL),((void*)545018568448ULL),((void*)545018409216ULL));
stats[644]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000643;}
stats[645]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000644;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762329088ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000644;stats[0]++;stats[1]+=3;}
stats[646]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016273152ULL,6144UL))return 2000645;
stats[647]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020062464ULL),((void*)545016273152ULL),((void*)545018409216ULL),((void*)548074016768ULL));
stats[648]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018409216ULL),((void*)545020062464ULL));
stats[649]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545018560256ULL),((void*)545018577920ULL),((void*)545020062464ULL),((void*)545018409216ULL),((void*)545018549760ULL));
stats[650]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018409216ULL),((void*)545018560256ULL));
stats[651]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020062464ULL),((void*)545018560256ULL),((void*)545018409216ULL),((void*)545018546688ULL));
stats[652]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020062464ULL),((void*)545018409216ULL));
stats[653]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000652;}
stats[654]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000653;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762331136ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000653;stats[0]++;stats[1]+=3;}
stats[655]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,49152UL))return 2000654;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),49152UL);
stats[656]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545018566400ULL),((void*)545017341696ULL),((void*)545018409216ULL),((void*)548113629184ULL));
stats[657]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545018615552ULL),((void*)545018566400ULL));
stats[658]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545020077824ULL),((void*)545018566400ULL));
stats[659]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545018566400ULL),((void*)545018615552ULL),((void*)545020077824ULL),((void*)545018408960ULL));
stats[660]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545018590976ULL),((void*)545018566400ULL));
stats[661]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545018543616ULL),((void*)545018566400ULL));
stats[662]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018566400ULL),((void*)545018590976ULL));
stats[663]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545018582784ULL),((void*)545018543616ULL));
stats[664]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545018566400ULL),((void*)545019007232ULL));
stats[665]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016275200ULL),((void*)545018582784ULL),((void*)545019007488ULL));
stats[666]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000665;}
stats[667]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000666;}
stats[668]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000667;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762333184ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000667;stats[0]++;stats[1]+=3;}
stats[669]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016275200ULL)[r];unsigned b=((const unsigned*)545016275200ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000668;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762335232ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000668;stats[0]++;stats[1]+=3;}
stats[670]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016277504ULL,6144UL))return 2000669;
stats[671]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016283648ULL,6144UL))return 2000670;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017339904ULL),((void*)545016283648ULL),6144UL);
stats[672]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020062464ULL),((void*)545016277504ULL),((void*)545019007232ULL),((void*)548074033152ULL));
stats[673]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018543616ULL),((void*)545017339904ULL),((void*)545019007488ULL),((void*)548074024960ULL));
stats[674]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545018408960ULL),((void*)545020062464ULL),((void*)545018543616ULL));
stats[675]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545018566400ULL),((void*)545018560256ULL),((void*)545020062464ULL),((void*)545018543616ULL),((void*)545018408960ULL),((void*)545018552832ULL));
stats[676]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545018560256ULL),((void*)545018566400ULL));
stats[677]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545018560256ULL),((void*)545019007232ULL));
stats[678]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000677;}
stats[679]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000678;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762337280ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000678;stats[0]++;stats[1]+=3;}
stats[680]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,1024UL))return 2000679;
stats[681]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545020056320ULL),((void*)545016272640ULL),((void*)545019007232ULL),((void*)548073615360ULL));
stats[682]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545020057344ULL),((void*)545020056320ULL),((void*)545020061440ULL));
stats[683]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545016270848ULL),((void*)545020057344ULL),((void*)545018408960ULL));
stats[684]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000683;}
stats[685]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000684;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762339328ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000684;stats[0]++;stats[1]+=3;}
stats[686]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016271616ULL,6144UL))return 2000685;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017340672ULL),((void*)545016271616ULL),6144UL);
stats[687]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018560256ULL),((void*)545017340672ULL),((void*)545018408960ULL),((void*)548074008576ULL));
stats[688]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545018560256ULL));
stats[689]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545020056320ULL),((void*)545018566400ULL),((void*)545018560256ULL),((void*)545019007232ULL),((void*)545018557184ULL),((void*)545018556928ULL));
stats[690]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018408960ULL),((void*)545020056320ULL));
stats[691]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545018409216ULL),value0);
stats[692]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545019007232ULL));
stats[693]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020062464ULL),((void*)545020056320ULL),((void*)545018408960ULL),((void*)545018526976ULL));
stats[694]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020062464ULL),((void*)545019007488ULL));
stats[695]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000694;}
stats[696]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000695;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762341376ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000695;stats[0]++;stats[1]+=3;}
stats[697]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,10240UL))return 2000696;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),10240UL);
stats[698]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789144064ULL)(((void*)545018543616ULL),((void*)545017341696ULL),((void*)545019007488ULL),((void*)548223307776ULL));
stats[699]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789139968ULL)(((void*)545018408960ULL),((void*)545018543616ULL));
stats[700]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789135872ULL)(((void*)545019007488ULL),((void*)545018543616ULL));
stats[701]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789131776ULL)(((void*)545018526976ULL),((void*)545018543616ULL));
stats[702]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547789127680ULL)(((void*)545018553856ULL),((void*)545018543616ULL),((void*)545018408960ULL),((void*)545018539264ULL),((void*)545930379264ULL),value0);
stats[703]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))547789123584ULL)(((void*)545995194368ULL),((void*)545018543616ULL),((void*)545019007488ULL),((void*)545018539776ULL),((void*)545930379264ULL),((void*)545018526976ULL),value0);
stats[704]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545018543616ULL),((void*)545018553856ULL),((void*)545995194368ULL),((void*)545018409216ULL));
stats[705]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545018551808ULL),((void*)545018543616ULL));
stats[706]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016270848ULL),((void*)545018551808ULL),((void*)545019007488ULL));
stats[707]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000706;}
stats[708]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000707;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762343424ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000707;stats[0]++;stats[1]+=3;}
stats[709]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016273152ULL,6144UL))return 2000708;
stats[710]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020062464ULL),((void*)545016273152ULL),((void*)545019007488ULL),((void*)548073984000ULL));
stats[711]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007488ULL),((void*)545020062464ULL));
stats[712]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545018543616ULL),((void*)545020056320ULL),((void*)545020062464ULL),((void*)545019007488ULL),((void*)545018533120ULL));
stats[713]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007488ULL),((void*)545018543616ULL));
stats[714]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056320ULL),((void*)545018543616ULL),((void*)545019007488ULL),((void*)545018530048ULL));
stats[715]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545019007488ULL));
stats[716]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000715;}
stats[717]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000716;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762345472ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000716;stats[0]++;stats[1]+=3;}
stats[718]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,49152UL))return 2000717;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),49152UL);
stats[719]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545018549760ULL),((void*)545017341696ULL),((void*)545019007488ULL),((void*)548113580032ULL));
stats[720]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545018598912ULL),((void*)545018549760ULL));
stats[721]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545020077824ULL),((void*)545018549760ULL));
stats[722]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545018549760ULL),((void*)545018598912ULL),((void*)545020077824ULL),((void*)545019007232ULL));
stats[723]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545018574336ULL),((void*)545018549760ULL));
stats[724]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545018526976ULL),((void*)545018549760ULL));
stats[725]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018549760ULL),((void*)545018574336ULL));
stats[726]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545020056320ULL),((void*)545018526976ULL));
stats[727]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545018549760ULL),((void*)545018408960ULL));
stats[728]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016275200ULL),((void*)545020056320ULL),((void*)545018409216ULL));
stats[729]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000728;}
stats[730]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000729;}
stats[731]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000730;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762347520ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000730;stats[0]++;stats[1]+=3;}
stats[732]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016275200ULL)[r];unsigned b=((const unsigned*)545016275200ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000731;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762349568ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000731;stats[0]++;stats[1]+=3;}
stats[733]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016277504ULL,6144UL))return 2000732;
stats[734]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016283648ULL,6144UL))return 2000733;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017339904ULL),((void*)545016283648ULL),6144UL);
stats[735]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018526976ULL),((void*)545016277504ULL),((void*)545018408960ULL),((void*)548074000384ULL));
stats[736]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545017339904ULL),((void*)545018409216ULL),((void*)548073992192ULL));
stats[737]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545019007232ULL),((void*)545018526976ULL),((void*)545020056320ULL));
stats[738]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545020062464ULL),((void*)545018543616ULL),((void*)545018526976ULL),((void*)545020056320ULL),((void*)545019007232ULL),((void*)545018536192ULL));
stats[739]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545020056320ULL),((void*)545020062464ULL));
stats[740]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545018408960ULL));
stats[741]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000740;}
stats[742]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000741;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762351616ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000741;stats[0]++;stats[1]+=3;}
stats[743]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,1024UL))return 2000742;
stats[744]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545020056320ULL),((void*)545016272640ULL),((void*)545018408960ULL),((void*)548073979904ULL));
stats[745]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545020057344ULL),((void*)545020056320ULL),((void*)545018986752ULL));
stats[746]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545016270848ULL),((void*)545020057344ULL),((void*)545019007232ULL));
stats[747]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000746;}
stats[748]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000747;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762353664ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000747;stats[0]++;stats[1]+=3;}
stats[749]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016271616ULL,6144UL))return 2000748;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017340672ULL),((void*)545016271616ULL),6144UL);
stats[750]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545017340672ULL),((void*)545019007232ULL),((void*)548073971712ULL));
stats[751]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018408960ULL),((void*)545020056320ULL));
stats[752]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545018526976ULL),((void*)545020062464ULL),((void*)545020056320ULL),((void*)545018408960ULL),((void*)545018540544ULL),((void*)545018540288ULL));
stats[753]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545018526976ULL));
stats[754]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545019007488ULL),value0);
stats[755]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545018408960ULL));
stats[756]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056320ULL),((void*)545018526976ULL),((void*)545019007232ULL),((void*)545018510336ULL));
stats[757]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545018409216ULL));
stats[758]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000757;}
stats[759]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000758;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762355712ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000758;stats[0]++;stats[1]+=3;}
stats[760]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,10240UL))return 2000759;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),10240UL);
stats[761]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789144064ULL)(((void*)545020056320ULL),((void*)545017341696ULL),((void*)545018409216ULL),((void*)548223295488ULL));
stats[762]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789139968ULL)(((void*)545019007232ULL),((void*)545020056320ULL));
stats[763]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789135872ULL)(((void*)545018409216ULL),((void*)545020056320ULL));
stats[764]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789131776ULL)(((void*)545018986752ULL),((void*)545020056320ULL));
stats[765]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547789127680ULL)(((void*)545018533120ULL),((void*)545020056320ULL),((void*)545019007232ULL),((void*)545018522624ULL),((void*)545930379264ULL),value0);
stats[766]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))547789123584ULL)(((void*)545994670080ULL),((void*)545020056320ULL),((void*)545018409216ULL),((void*)545018523136ULL),((void*)545930379264ULL),((void*)545018986752ULL),value0);
stats[767]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545020056320ULL),((void*)545018533120ULL),((void*)545994670080ULL),((void*)545019007488ULL));
stats[768]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545018533120ULL),((void*)545020056320ULL));
stats[769]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016270848ULL),((void*)545018533120ULL),((void*)545018409216ULL));
stats[770]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000769;}
stats[771]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000770;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762357760ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000770;stats[0]++;stats[1]+=3;}
stats[772]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016273152ULL,6144UL))return 2000771;
stats[773]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545016273152ULL),((void*)545018409216ULL),((void*)548073947136ULL));
stats[774]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018409216ULL),((void*)545020056320ULL));
stats[775]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545020062464ULL),((void*)545018526976ULL),((void*)545020056320ULL),((void*)545018409216ULL),((void*)545018516480ULL));
stats[776]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018409216ULL),((void*)545020062464ULL));
stats[777]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056320ULL),((void*)545020062464ULL),((void*)545018409216ULL),((void*)545018513408ULL));
stats[778]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545018409216ULL));
stats[779]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000778;}
stats[780]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000779;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762359808ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000779;stats[0]++;stats[1]+=3;}
stats[781]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,49152UL))return 2000780;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),49152UL);
stats[782]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545018526976ULL),((void*)545017341696ULL),((void*)545018409216ULL),((void*)548113530880ULL));
stats[783]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545018576128ULL),((void*)545018526976ULL));
stats[784]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545018600704ULL),((void*)545018526976ULL));
stats[785]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545018526976ULL),((void*)545018576128ULL),((void*)545018600704ULL),((void*)545018408960ULL));
stats[786]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545018551552ULL),((void*)545018526976ULL));
stats[787]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545018510336ULL),((void*)545018526976ULL));
stats[788]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018526976ULL),((void*)545018551552ULL));
stats[789]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545018543360ULL),((void*)545018510336ULL));
stats[790]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545018526976ULL),((void*)545019007232ULL));
stats[791]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016275200ULL),((void*)545018543360ULL),((void*)545019007488ULL));
stats[792]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000791;}
stats[793]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000792;}
stats[794]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000793;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762361856ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000793;stats[0]++;stats[1]+=3;}
stats[795]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016275200ULL)[r];unsigned b=((const unsigned*)545016275200ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000794;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762363904ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000794;stats[0]++;stats[1]+=3;}
stats[796]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016277504ULL,6144UL))return 2000795;
stats[797]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016283648ULL,6144UL))return 2000796;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017339904ULL),((void*)545016283648ULL),6144UL);
stats[798]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545016277504ULL),((void*)545019007232ULL),((void*)548073963520ULL));
stats[799]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018510336ULL),((void*)545017339904ULL),((void*)545019007488ULL),((void*)548073955328ULL));
stats[800]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545018408960ULL),((void*)545020056320ULL),((void*)545018510336ULL));
stats[801]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545018526976ULL),((void*)545020062464ULL),((void*)545020056320ULL),((void*)545018510336ULL),((void*)545018408960ULL),((void*)545018519552ULL));
stats[802]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545020056320ULL),((void*)545018526976ULL));
stats[803]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545019007232ULL));
stats[804]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000803;}
stats[805]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000804;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762365952ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000804;stats[0]++;stats[1]+=3;}
stats[806]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,1024UL))return 2000805;
stats[807]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545018986752ULL),((void*)545016272640ULL),((void*)545019007232ULL),((void*)548073943040ULL));
stats[808]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545020056320ULL),((void*)545018986752ULL),((void*)545018987776ULL));
stats[809]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545018408960ULL));
stats[810]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000809;}
stats[811]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000810;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762368000ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000810;stats[0]++;stats[1]+=3;}
stats[812]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016271616ULL,6144UL))return 2000811;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017340672ULL),((void*)545016271616ULL),6144UL);
stats[813]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545017340672ULL),((void*)545018408960ULL),((void*)548073934848ULL));
stats[814]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545020056320ULL));
stats[815]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545020062464ULL),((void*)545018526976ULL),((void*)545020056320ULL),((void*)545019007232ULL),((void*)545018523904ULL),((void*)545018523648ULL));
stats[816]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018408960ULL),((void*)545020062464ULL));
stats[817]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545018409216ULL),value0);
stats[818]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545019007232ULL));
stats[819]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056320ULL),((void*)545020062464ULL),((void*)545018408960ULL),((void*)545018493696ULL));
stats[820]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545019007488ULL));
stats[821]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000820;}
stats[822]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000821;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762370048ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000821;stats[0]++;stats[1]+=3;}
stats[823]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,10240UL))return 2000822;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),10240UL);
stats[824]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789144064ULL)(((void*)545018510336ULL),((void*)545017341696ULL),((void*)545019007488ULL),((void*)548223283200ULL));
stats[825]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789139968ULL)(((void*)545018408960ULL),((void*)545018510336ULL));
stats[826]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789135872ULL)(((void*)545019007488ULL),((void*)545018510336ULL));
stats[827]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789131776ULL)(((void*)545018986752ULL),((void*)545018510336ULL));
stats[828]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547789127680ULL)(((void*)545018520576ULL),((void*)545018510336ULL),((void*)545018408960ULL),((void*)545018505984ULL),((void*)545930379264ULL),value0);
stats[829]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))547789123584ULL)(((void*)545994145792ULL),((void*)545018510336ULL),((void*)545019007488ULL),((void*)545018506496ULL),((void*)545930379264ULL),((void*)545018986752ULL),value0);
stats[830]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545018510336ULL),((void*)545018520576ULL),((void*)545994145792ULL),((void*)545018409216ULL));
stats[831]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545018518528ULL),((void*)545018510336ULL));
stats[832]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016270848ULL),((void*)545018518528ULL),((void*)545019007488ULL));
stats[833]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000832;}
stats[834]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000833;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762372096ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000833;stats[0]++;stats[1]+=3;}
stats[835]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016273152ULL,6144UL))return 2000834;
stats[836]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545016273152ULL),((void*)545019007488ULL),((void*)548073910272ULL));
stats[837]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007488ULL),((void*)545020056320ULL));
stats[838]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545018510336ULL),((void*)545020062464ULL),((void*)545020056320ULL),((void*)545019007488ULL),((void*)545018499840ULL));
stats[839]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007488ULL),((void*)545018510336ULL));
stats[840]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056320ULL),((void*)545018510336ULL),((void*)545019007488ULL),((void*)545018496768ULL));
stats[841]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545019007488ULL));
stats[842]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000841;}
stats[843]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000842;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762374144ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000842;stats[0]++;stats[1]+=3;}
stats[844]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,49152UL))return 2000843;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),49152UL);
stats[845]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545018516480ULL),((void*)545017341696ULL),((void*)545019007488ULL),((void*)548113481728ULL));
stats[846]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545018565632ULL),((void*)545018516480ULL));
stats[847]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545018590208ULL),((void*)545018516480ULL));
stats[848]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545018614784ULL),((void*)545018565632ULL),((void*)545018590208ULL),((void*)545019007232ULL));
stats[849]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545018516480ULL),((void*)545018614784ULL));
stats[850]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545018493696ULL),((void*)545018614784ULL));
stats[851]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018532864ULL),((void*)545018516480ULL));
stats[852]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545020056320ULL),((void*)545018493696ULL));
stats[853]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545018532864ULL),((void*)545018408960ULL));
stats[854]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016275200ULL),((void*)545020056320ULL),((void*)545018409216ULL));
stats[855]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000854;}
stats[856]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000855;}
stats[857]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000856;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762376192ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000856;stats[0]++;stats[1]+=3;}
stats[858]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016275200ULL)[r];unsigned b=((const unsigned*)545016275200ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000857;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762378240ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000857;stats[0]++;stats[1]+=3;}
stats[859]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016277504ULL,6144UL))return 2000858;
stats[860]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016283648ULL,6144UL))return 2000859;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017339904ULL),((void*)545016283648ULL),6144UL);
stats[861]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018493696ULL),((void*)545016277504ULL),((void*)545018408960ULL),((void*)548073926656ULL));
stats[862]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545017339904ULL),((void*)545018409216ULL),((void*)548073918464ULL));
stats[863]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545019007232ULL),((void*)545018493696ULL),((void*)545020056320ULL));
stats[864]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545020062464ULL),((void*)545018510336ULL),((void*)545018493696ULL),((void*)545020056320ULL),((void*)545019007232ULL),((void*)545018502912ULL));
stats[865]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545020056320ULL),((void*)545020062464ULL));
stats[866]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545018408960ULL));
stats[867]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000866;}
stats[868]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000867;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762380288ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000867;stats[0]++;stats[1]+=3;}
stats[869]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,1024UL))return 2000868;
stats[870]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545018986752ULL),((void*)545016272640ULL),((void*)545018408960ULL),((void*)548073906176ULL));
stats[871]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545018987776ULL),((void*)545018986752ULL),((void*)545018988800ULL));
stats[872]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545016270848ULL),((void*)545018987776ULL),((void*)545019007232ULL));
stats[873]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000872;}
stats[874]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000873;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762382336ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000873;stats[0]++;stats[1]+=3;}
stats[875]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016271616ULL,6144UL))return 2000874;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017340672ULL),((void*)545016271616ULL),6144UL);
stats[876]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545017340672ULL),((void*)545019007232ULL),((void*)548073897984ULL));
stats[877]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018408960ULL),((void*)545020056320ULL));
stats[878]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545018493696ULL),((void*)545020062464ULL),((void*)545020056320ULL),((void*)545018408960ULL),((void*)545018507264ULL),((void*)545018507008ULL));
stats[879]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545018493696ULL));
stats[880]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545019007488ULL),value0);
stats[881]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545018408960ULL));
stats[882]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056320ULL),((void*)545018493696ULL),((void*)545019007232ULL),((void*)545018476032ULL));
stats[883]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545018409216ULL));
stats[884]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000883;}
stats[885]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000884;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762384384ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000884;stats[0]++;stats[1]+=3;}
stats[886]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,20480UL))return 2000885;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),20480UL);
stats[887]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547788808192ULL)(((void*)545018499840ULL),((void*)545017341696ULL),((void*)545018409216ULL),((void*)548214177792ULL));
stats[888]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547788804096ULL)(((void*)545019007232ULL),((void*)545018499840ULL));
stats[889]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547788800000ULL)(((void*)545018409216ULL),((void*)545018499840ULL));
stats[890]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547788795904ULL)(((void*)545018986752ULL),((void*)545018499840ULL));
stats[891]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547788791808ULL)(((void*)545018520320ULL),((void*)545018499840ULL),((void*)545019007232ULL),((void*)545018488320ULL),((void*)545546043392ULL),value0);
stats[892]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))547788787712ULL)(((void*)545966555136ULL),((void*)545018499840ULL),((void*)545018409216ULL),((void*)545018489344ULL),((void*)545546043392ULL),((void*)545018986752ULL),value0);
stats[893]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547788783616ULL)(((void*)545018499840ULL),((void*)545018520320ULL),((void*)545966555136ULL),((void*)545019007488ULL));
stats[894]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018516224ULL),((void*)545018499840ULL));
stats[895]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545018516224ULL),((void*)545018409216ULL));
stats[896]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000895;}
stats[897]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000896;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762386432ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000896;stats[0]++;stats[1]+=3;}
stats[898]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016275200ULL,6144UL))return 2000897;
stats[899]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545016275200ULL),((void*)545018409216ULL),((void*)548073873408ULL));
stats[900]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018409216ULL),((void*)545020056320ULL));
stats[901]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545020062464ULL),((void*)545018493696ULL),((void*)545020056320ULL),((void*)545018409216ULL),((void*)545018482176ULL));
stats[902]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018409216ULL),((void*)545020062464ULL));
stats[903]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056320ULL),((void*)545020062464ULL),((void*)545018409216ULL),((void*)545018479104ULL));
stats[904]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545018409216ULL));
stats[905]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000904;}
stats[906]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000905;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762388480ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000905;stats[0]++;stats[1]+=3;}
stats[907]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,49152UL))return 2000906;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),49152UL);
stats[908]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545018493696ULL),((void*)545017341696ULL),((void*)545018409216ULL),((void*)548113432576ULL));
stats[909]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545018542848ULL),((void*)545018493696ULL));
stats[910]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545018567424ULL),((void*)545018493696ULL));
stats[911]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545018493696ULL),((void*)545018542848ULL),((void*)545018567424ULL),((void*)545018408960ULL));
stats[912]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545018518272ULL),((void*)545018493696ULL));
stats[913]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545018476032ULL),((void*)545018493696ULL));
stats[914]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018493696ULL),((void*)545018518272ULL));
stats[915]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545018510080ULL),((void*)545018476032ULL));
stats[916]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545018493696ULL),((void*)545019007232ULL));
stats[917]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016275200ULL),((void*)545018510080ULL),((void*)545019007488ULL));
stats[918]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000917;}
stats[919]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000918;}
stats[920]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000919;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762390528ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000919;stats[0]++;stats[1]+=3;}
stats[921]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016275200ULL)[r];unsigned b=((const unsigned*)545016275200ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000920;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762392576ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000920;stats[0]++;stats[1]+=3;}
stats[922]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016277504ULL,6144UL))return 2000921;
stats[923]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016283648ULL,6144UL))return 2000922;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017339904ULL),((void*)545016283648ULL),6144UL);
stats[924]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545016277504ULL),((void*)545019007232ULL),((void*)548073889792ULL));
stats[925]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018476032ULL),((void*)545017339904ULL),((void*)545019007488ULL),((void*)548073881600ULL));
stats[926]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545018408960ULL),((void*)545020056320ULL),((void*)545018476032ULL));
stats[927]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545018493696ULL),((void*)545020062464ULL),((void*)545020056320ULL),((void*)545018476032ULL),((void*)545018408960ULL),((void*)545018485248ULL));
stats[928]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545020056320ULL),((void*)545018493696ULL));
stats[929]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545019007232ULL));
stats[930]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000929;}
stats[931]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000930;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762394624ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000930;stats[0]++;stats[1]+=3;}
stats[932]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,1024UL))return 2000931;
stats[933]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545018986752ULL),((void*)545016272640ULL),((void*)545019007232ULL),((void*)548073869312ULL));
stats[934]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545018987776ULL),((void*)545018986752ULL),((void*)545018989824ULL));
stats[935]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545016270848ULL),((void*)545018987776ULL),((void*)545018408960ULL));
stats[936]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000935;}
stats[937]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000936;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762396672ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000936;stats[0]++;stats[1]+=3;}
stats[938]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016271616ULL,6144UL))return 2000937;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017340672ULL),((void*)545016271616ULL),6144UL);
stats[939]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545017340672ULL),((void*)545018408960ULL),((void*)548073861120ULL));
stats[940]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545020056320ULL));
stats[941]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545020062464ULL),((void*)545018493696ULL),((void*)545020056320ULL),((void*)545019007232ULL),((void*)545018490624ULL),((void*)545018490368ULL));
stats[942]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018408960ULL),((void*)545020062464ULL));
stats[943]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545018409216ULL),value0);
stats[944]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545019007232ULL));
stats[945]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056320ULL),((void*)545020062464ULL),((void*)545018408960ULL),((void*)545018459392ULL));
stats[946]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545019007488ULL));
stats[947]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000946;}
stats[948]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000947;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762398720ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000947;stats[0]++;stats[1]+=3;}
stats[949]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,10240UL))return 2000948;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),10240UL);
stats[950]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789144064ULL)(((void*)545018476032ULL),((void*)545017341696ULL),((void*)545019007488ULL),((void*)548214165504ULL));
stats[951]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789139968ULL)(((void*)545018408960ULL),((void*)545018476032ULL));
stats[952]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789135872ULL)(((void*)545019007488ULL),((void*)545018476032ULL));
stats[953]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789131776ULL)(((void*)545018459392ULL),((void*)545018476032ULL));
stats[954]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547789127680ULL)(((void*)545018486272ULL),((void*)545018476032ULL),((void*)545018408960ULL),((void*)545018471680ULL),((void*)545930379264ULL),value0);
stats[955]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))547789123584ULL)(((void*)545966030848ULL),((void*)545018476032ULL),((void*)545019007488ULL),((void*)545018472192ULL),((void*)545930379264ULL),((void*)545018459392ULL),value0);
stats[956]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545018476032ULL),((void*)545018486272ULL),((void*)545966030848ULL),((void*)545018409216ULL));
stats[957]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545018484224ULL),((void*)545018476032ULL));
stats[958]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016270848ULL),((void*)545018484224ULL),((void*)545019007488ULL));
stats[959]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000958;}
stats[960]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000959;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762400768ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000959;stats[0]++;stats[1]+=3;}
stats[961]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016273152ULL,6144UL))return 2000960;
stats[962]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545016273152ULL),((void*)545019007488ULL),((void*)548073836544ULL));
stats[963]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007488ULL),((void*)545020056320ULL));
stats[964]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545018476032ULL),((void*)545020062464ULL),((void*)545020056320ULL),((void*)545019007488ULL),((void*)545018465536ULL));
stats[965]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007488ULL),((void*)545018476032ULL));
stats[966]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056320ULL),((void*)545018476032ULL),((void*)545019007488ULL),((void*)545018462464ULL));
stats[967]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545019007488ULL));
stats[968]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000967;}
stats[969]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000968;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762402816ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000968;stats[0]++;stats[1]+=3;}
stats[970]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,49152UL))return 2000969;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),49152UL);
stats[971]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545018482176ULL),((void*)545017341696ULL),((void*)545019007488ULL),((void*)548113383424ULL));
stats[972]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545018531328ULL),((void*)545018482176ULL));
stats[973]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545018555904ULL),((void*)545018482176ULL));
stats[974]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545018482176ULL),((void*)545018531328ULL),((void*)545018555904ULL),((void*)545019007232ULL));
stats[975]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545018506752ULL),((void*)545018482176ULL));
stats[976]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545018459392ULL),((void*)545018482176ULL));
stats[977]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018482176ULL),((void*)545018506752ULL));
stats[978]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545020056320ULL),((void*)545018459392ULL));
stats[979]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545018482176ULL),((void*)545018408960ULL));
stats[980]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016275200ULL),((void*)545020056320ULL),((void*)545018409216ULL));
stats[981]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000980;}
stats[982]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000981;}
stats[983]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000982;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762404864ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000982;stats[0]++;stats[1]+=3;}
stats[984]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016275200ULL)[r];unsigned b=((const unsigned*)545016275200ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000983;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762406912ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000983;stats[0]++;stats[1]+=3;}
stats[985]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016277504ULL,6144UL))return 2000984;
stats[986]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016283648ULL,6144UL))return 2000985;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017339904ULL),((void*)545016283648ULL),6144UL);
stats[987]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018459392ULL),((void*)545016277504ULL),((void*)545018408960ULL),((void*)548073852928ULL));
stats[988]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545017339904ULL),((void*)545018409216ULL),((void*)548073844736ULL));
stats[989]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545019007232ULL),((void*)545018459392ULL),((void*)545020056320ULL));
stats[990]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545020062464ULL),((void*)545018476032ULL),((void*)545018459392ULL),((void*)545020056320ULL),((void*)545019007232ULL),((void*)545018468608ULL));
stats[991]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545020056320ULL),((void*)545020062464ULL));
stats[992]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545018408960ULL));
stats[993]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000992;}
stats[994]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000993;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762408960ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000993;stats[0]++;stats[1]+=3;}
stats[995]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,1024UL))return 2000994;
stats[996]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545018986752ULL),((void*)545016272640ULL),((void*)545018408960ULL),((void*)548073832448ULL));
stats[997]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545018987776ULL),((void*)545018986752ULL),((void*)545018990848ULL));
stats[998]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545016270848ULL),((void*)545018987776ULL),((void*)545019007232ULL));
stats[999]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2000998;}
stats[1000]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1000999;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762411008ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2000999;stats[0]++;stats[1]+=3;}
stats[1001]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016271616ULL,6144UL))return 2001000;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017340672ULL),((void*)545016271616ULL),6144UL);
stats[1002]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545017340672ULL),((void*)545019007232ULL),((void*)548073824256ULL));
stats[1003]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018408960ULL),((void*)545020056320ULL));
stats[1004]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545018459392ULL),((void*)545020062464ULL),((void*)545020056320ULL),((void*)545018408960ULL),((void*)545018472960ULL),((void*)545018472704ULL));
stats[1005]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545018459392ULL));
stats[1006]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545019007488ULL),value0);
stats[1007]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545018408960ULL));
stats[1008]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056320ULL),((void*)545018459392ULL),((void*)545019007232ULL),((void*)545018442752ULL));
stats[1009]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545018409216ULL));
stats[1010]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001009;}
stats[1011]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001010;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762413056ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001010;stats[0]++;stats[1]+=3;}
stats[1012]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,10240UL))return 2001011;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),10240UL);
stats[1013]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789144064ULL)(((void*)545020056320ULL),((void*)545017341696ULL),((void*)545018409216ULL),((void*)548213100544ULL));
stats[1014]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789139968ULL)(((void*)545019007232ULL),((void*)545020056320ULL));
stats[1015]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789135872ULL)(((void*)545018409216ULL),((void*)545020056320ULL));
stats[1016]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789131776ULL)(((void*)545020066560ULL),((void*)545020056320ULL));
stats[1017]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547789127680ULL)(((void*)545018465536ULL),((void*)545020056320ULL),((void*)545019007232ULL),((void*)545018455040ULL),((void*)545930379264ULL),value0);
stats[1018]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))547789123584ULL)(((void*)545965506560ULL),((void*)545020056320ULL),((void*)545018409216ULL),((void*)545018455552ULL),((void*)545930379264ULL),((void*)545020066560ULL),value0);
stats[1019]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545020056320ULL),((void*)545018465536ULL),((void*)545965506560ULL),((void*)545019007488ULL));
stats[1020]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545018465536ULL),((void*)545020056320ULL));
stats[1021]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016270848ULL),((void*)545018465536ULL),((void*)545018409216ULL));
stats[1022]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001021;}
stats[1023]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001022;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762415104ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001022;stats[0]++;stats[1]+=3;}
stats[1024]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016273152ULL,6144UL))return 2001023;
stats[1025]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545016273152ULL),((void*)545018409216ULL),((void*)548073799680ULL));
stats[1026]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018409216ULL),((void*)545020056320ULL));
stats[1027]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545020062464ULL),((void*)545018459392ULL),((void*)545020056320ULL),((void*)545018409216ULL),((void*)545018448896ULL));
stats[1028]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018409216ULL),((void*)545020062464ULL));
stats[1029]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056320ULL),((void*)545020062464ULL),((void*)545018409216ULL),((void*)545018445824ULL));
stats[1030]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545018409216ULL));
stats[1031]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001030;}
stats[1032]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001031;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762417152ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001031;stats[0]++;stats[1]+=3;}
stats[1033]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,49152UL))return 2001032;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),49152UL);
stats[1034]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545018459392ULL),((void*)545017341696ULL),((void*)545018409216ULL),((void*)548113334272ULL));
stats[1035]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545018508544ULL),((void*)545018459392ULL));
stats[1036]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545018533120ULL),((void*)545018459392ULL));
stats[1037]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545018459392ULL),((void*)545018508544ULL),((void*)545018533120ULL),((void*)545018408960ULL));
stats[1038]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545018483968ULL),((void*)545018459392ULL));
stats[1039]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545018442752ULL),((void*)545018459392ULL));
stats[1040]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018459392ULL),((void*)545018483968ULL));
stats[1041]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545018475776ULL),((void*)545018442752ULL));
stats[1042]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545018459392ULL),((void*)545019007232ULL));
stats[1043]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016275200ULL),((void*)545018475776ULL),((void*)545019007488ULL));
stats[1044]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001043;}
stats[1045]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001044;}
stats[1046]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001045;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762419200ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001045;stats[0]++;stats[1]+=3;}
stats[1047]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016275200ULL)[r];unsigned b=((const unsigned*)545016275200ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001046;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762421248ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001046;stats[0]++;stats[1]+=3;}
stats[1048]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016277504ULL,6144UL))return 2001047;
stats[1049]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016283648ULL,6144UL))return 2001048;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017339904ULL),((void*)545016283648ULL),6144UL);
stats[1050]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545016277504ULL),((void*)545019007232ULL),((void*)548073816064ULL));
stats[1051]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018442752ULL),((void*)545017339904ULL),((void*)545019007488ULL),((void*)548073807872ULL));
stats[1052]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545018408960ULL),((void*)545020056320ULL),((void*)545018442752ULL));
stats[1053]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545018459392ULL),((void*)545020062464ULL),((void*)545020056320ULL),((void*)545018442752ULL),((void*)545018408960ULL),((void*)545018451968ULL));
stats[1054]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545020056320ULL),((void*)545018459392ULL));
stats[1055]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545019007232ULL));
stats[1056]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001055;}
stats[1057]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001056;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762423296ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001056;stats[0]++;stats[1]+=3;}
stats[1058]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,1024UL))return 2001057;
stats[1059]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545018986752ULL),((void*)545016272640ULL),((void*)545019007232ULL),((void*)548073795584ULL));
stats[1060]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545018987776ULL),((void*)545018986752ULL),((void*)545018991872ULL));
stats[1061]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545016270848ULL),((void*)545018987776ULL),((void*)545018408960ULL));
stats[1062]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001061;}
stats[1063]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001062;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762425344ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001062;stats[0]++;stats[1]+=3;}
stats[1064]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016271616ULL,6144UL))return 2001063;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017340672ULL),((void*)545016271616ULL),6144UL);
stats[1065]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018986752ULL),((void*)545017340672ULL),((void*)545018408960ULL),((void*)548073787392ULL));
stats[1066]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545018986752ULL));
stats[1067]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545020056320ULL),((void*)545018459392ULL),((void*)545018986752ULL),((void*)545019007232ULL),((void*)545018456320ULL),((void*)545018456064ULL));
stats[1068]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018408960ULL),((void*)545020056320ULL));
stats[1069]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545018409216ULL),value0);
stats[1070]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545019007232ULL));
stats[1071]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020062464ULL),((void*)545020056320ULL),((void*)545018408960ULL),((void*)545018426112ULL));
stats[1072]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020062464ULL),((void*)545019007488ULL));
stats[1073]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001072;}
stats[1074]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001073;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762427392ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001073;stats[0]++;stats[1]+=3;}
stats[1075]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,10240UL))return 2001074;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),10240UL);
stats[1076]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789144064ULL)(((void*)545018442752ULL),((void*)545017341696ULL),((void*)545019007488ULL),((void*)548212772864ULL));
stats[1077]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789139968ULL)(((void*)545018408960ULL),((void*)545018442752ULL));
stats[1078]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789135872ULL)(((void*)545019007488ULL),((void*)545018442752ULL));
stats[1079]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789131776ULL)(((void*)545018426112ULL),((void*)545018442752ULL));
stats[1080]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547789127680ULL)(((void*)545018452992ULL),((void*)545018442752ULL),((void*)545018408960ULL),((void*)545018438400ULL),((void*)545930379264ULL),value0);
stats[1081]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))547789123584ULL)(((void*)545964982272ULL),((void*)545018442752ULL),((void*)545019007488ULL),((void*)545018438912ULL),((void*)545930379264ULL),((void*)545018426112ULL),value0);
stats[1082]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545018442752ULL),((void*)545018452992ULL),((void*)545964982272ULL),((void*)545018409216ULL));
stats[1083]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545018450944ULL),((void*)545018442752ULL));
stats[1084]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016270848ULL),((void*)545018450944ULL),((void*)545019007488ULL));
stats[1085]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001084;}
stats[1086]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001085;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762429440ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001085;stats[0]++;stats[1]+=3;}
stats[1087]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016273152ULL,6144UL))return 2001086;
stats[1088]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018986752ULL),((void*)545016273152ULL),((void*)545019007488ULL),((void*)548073762816ULL));
stats[1089]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007488ULL),((void*)545018986752ULL));
stats[1090]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545020062464ULL),((void*)545020056320ULL),((void*)545018986752ULL),((void*)545019007488ULL),((void*)545018432256ULL));
stats[1091]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007488ULL),((void*)545020062464ULL));
stats[1092]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056320ULL),((void*)545020062464ULL),((void*)545019007488ULL),((void*)545018429184ULL));
stats[1093]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545019007488ULL));
stats[1094]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001093;}
stats[1095]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001094;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762431488ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001094;stats[0]++;stats[1]+=3;}
stats[1096]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,49152UL))return 2001095;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),49152UL);
stats[1097]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545018442752ULL),((void*)545017341696ULL),((void*)545019007488ULL),((void*)548113285120ULL));
stats[1098]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545018491904ULL),((void*)545018442752ULL));
stats[1099]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545018516480ULL),((void*)545018442752ULL));
stats[1100]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545018442752ULL),((void*)545018491904ULL),((void*)545018516480ULL),((void*)545019007232ULL));
stats[1101]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545018467328ULL),((void*)545018442752ULL));
stats[1102]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545018426112ULL),((void*)545018442752ULL));
stats[1103]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018442752ULL),((void*)545018467328ULL));
stats[1104]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545018459136ULL),((void*)545018426112ULL));
stats[1105]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545018442752ULL),((void*)545018408960ULL));
stats[1106]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016275200ULL),((void*)545018459136ULL),((void*)545018409216ULL));
stats[1107]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001106;}
stats[1108]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001107;}
stats[1109]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001108;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762433536ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001108;stats[0]++;stats[1]+=3;}
stats[1110]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016275200ULL)[r];unsigned b=((const unsigned*)545016275200ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001109;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762435584ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001109;stats[0]++;stats[1]+=3;}
stats[1111]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016277504ULL,6144UL))return 2001110;
stats[1112]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016283648ULL,6144UL))return 2001111;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017339904ULL),((void*)545016283648ULL),6144UL);
stats[1113]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018986752ULL),((void*)545016277504ULL),((void*)545018408960ULL),((void*)548073779200ULL));
stats[1114]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545017339904ULL),((void*)545018409216ULL),((void*)548073771008ULL));
stats[1115]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545019007232ULL),((void*)545018986752ULL),((void*)545020056320ULL));
stats[1116]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545018426112ULL),((void*)545020062464ULL),((void*)545018986752ULL),((void*)545020056320ULL),((void*)545019007232ULL),((void*)545018435328ULL));
stats[1117]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545018986752ULL),((void*)545018426112ULL));
stats[1118]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545018986752ULL),((void*)545018408960ULL));
stats[1119]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001118;}
stats[1120]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001119;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762437632ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001119;stats[0]++;stats[1]+=3;}
stats[1121]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,1024UL))return 2001120;
stats[1122]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545018986752ULL),((void*)545016272640ULL),((void*)545018408960ULL),((void*)548073758720ULL));
stats[1123]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545018987776ULL),((void*)545018986752ULL),((void*)545018992896ULL));
stats[1124]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545016270848ULL),((void*)545018987776ULL),((void*)545019007232ULL));
stats[1125]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001124;}
stats[1126]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001125;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762439680ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001125;stats[0]++;stats[1]+=3;}
stats[1127]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016271616ULL,6144UL))return 2001126;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017340672ULL),((void*)545016271616ULL),6144UL);
stats[1128]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018432256ULL),((void*)545017340672ULL),((void*)545019007232ULL),((void*)548073750528ULL));
stats[1129]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018408960ULL),((void*)545018432256ULL));
stats[1130]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545018986752ULL),((void*)545018426112ULL),((void*)545018432256ULL),((void*)545018408960ULL),((void*)545018439680ULL),((void*)545018439424ULL));
stats[1131]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545018986752ULL));
stats[1132]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545019007488ULL),value0);
stats[1133]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545018408960ULL));
stats[1134]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056320ULL),((void*)545018986752ULL),((void*)545019007232ULL),((void*)545018409472ULL));
stats[1135]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545019007232ULL));
stats[1136]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001135;}
stats[1137]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001136;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762441728ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001136;stats[0]++;stats[1]+=3;}
stats[1138]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,10240UL))return 2001137;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),10240UL);
stats[1139]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789144064ULL)(((void*)545020056320ULL),((void*)545017341696ULL),((void*)545019007232ULL),((void*)548212760576ULL));
stats[1140]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789139968ULL)(((void*)545019007232ULL),((void*)545020056320ULL));
stats[1141]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789135872ULL)(((void*)545018992896ULL),((void*)545020056320ULL));
stats[1142]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789131776ULL)(((void*)545018993152ULL),((void*)545020056320ULL));
stats[1143]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547789127680ULL)(((void*)545018426112ULL),((void*)545020056320ULL),((void*)545019007232ULL),((void*)545018421760ULL),((void*)545930379264ULL),value0);
stats[1144]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))547789123584ULL)(((void*)545963409408ULL),((void*)545020056320ULL),((void*)545018992896ULL),((void*)545018422272ULL),((void*)545930379264ULL),((void*)545018993152ULL),value0);
stats[1145]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545020056320ULL),((void*)545018426112ULL),((void*)545963409408ULL),((void*)545019007488ULL));
stats[1146]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545018426112ULL),((void*)545020056320ULL));
stats[1147]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016270848ULL),((void*)545018426112ULL),((void*)545019007232ULL));
stats[1148]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001147;}
stats[1149]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001148;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762443776ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001148;stats[0]++;stats[1]+=3;}
stats[1150]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016273152ULL,6144UL))return 2001149;
stats[1151]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545016273152ULL),((void*)545019007232ULL),((void*)548073725952ULL));
stats[1152]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545020056320ULL));
stats[1153]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545020062464ULL),((void*)545018986752ULL),((void*)545020056320ULL),((void*)545019007232ULL),((void*)545018415616ULL));
stats[1154]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545020062464ULL));
stats[1155]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056320ULL),((void*)545020062464ULL),((void*)545019007232ULL),((void*)545018412544ULL));
stats[1156]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545019007232ULL));
stats[1157]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001156;}
stats[1158]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001157;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762445824ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001157;stats[0]++;stats[1]+=3;}
stats[1159]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,49152UL))return 2001158;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),49152UL);
stats[1160]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545018426112ULL),((void*)545017341696ULL),((void*)545019007232ULL),((void*)548113235968ULL));
stats[1161]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545018475264ULL),((void*)545018426112ULL));
stats[1162]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545018499840ULL),((void*)545018426112ULL));
stats[1163]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545018426112ULL),((void*)545018475264ULL),((void*)545018499840ULL),((void*)545018408960ULL));
stats[1164]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545018450688ULL),((void*)545018426112ULL));
stats[1165]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545018408960ULL),((void*)545018426112ULL));
stats[1166]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018426112ULL),((void*)545018450688ULL));
stats[1167]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545018442496ULL),((void*)545018408960ULL));
stats[1168]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545018426112ULL),((void*)545019007232ULL));
stats[1169]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016275200ULL),((void*)545018442496ULL),((void*)545019007488ULL));
stats[1170]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001169;}
stats[1171]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001170;}
stats[1172]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001171;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762447872ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001171;stats[0]++;stats[1]+=3;}
stats[1173]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016275200ULL)[r];unsigned b=((const unsigned*)545016275200ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001172;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762449920ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001172;stats[0]++;stats[1]+=3;}
stats[1174]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016277504ULL,6144UL))return 2001173;
stats[1175]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016283648ULL,6144UL))return 2001174;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017339904ULL),((void*)545016283648ULL),6144UL);
stats[1176]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545016277504ULL),((void*)545019007232ULL),((void*)548073742336ULL));
stats[1177]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018986752ULL),((void*)545017339904ULL),((void*)545019007488ULL),((void*)548073734144ULL));
stats[1178]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545019007232ULL),((void*)545020056320ULL),((void*)545018986752ULL));
stats[1179]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545018408960ULL),((void*)545020062464ULL),((void*)545020056320ULL),((void*)545018986752ULL),((void*)545019007232ULL),((void*)545018418688ULL));
stats[1180]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545018986752ULL),((void*)545018408960ULL));
stats[1181]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545018986752ULL),((void*)545019007232ULL));
stats[1182]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001181;}
stats[1183]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001182;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762451968ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001182;stats[0]++;stats[1]+=3;}
stats[1184]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,1024UL))return 2001183;
stats[1185]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545018986752ULL),((void*)545016272640ULL),((void*)545019007232ULL),((void*)548073721856ULL));
stats[1186]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545018987776ULL),((void*)545018986752ULL),((void*)545018993920ULL));
stats[1187]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545016270848ULL),((void*)545018987776ULL),((void*)545019007232ULL));
stats[1188]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001187;}
stats[1189]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001188;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762454016ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001188;stats[0]++;stats[1]+=3;}
stats[1190]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016271616ULL,6144UL))return 2001189;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017340672ULL),((void*)545016271616ULL),6144UL);
stats[1191]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018415104ULL),((void*)545017340672ULL),((void*)545019007232ULL),((void*)548073713664ULL));
stats[1192]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545018415104ULL));
stats[1193]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545018986752ULL),((void*)545018408960ULL),((void*)545018415104ULL),((void*)545019007232ULL),((void*)545018423040ULL),((void*)545018422784ULL));
stats[1194]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545018986752ULL));
stats[1195]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545019007488ULL),value0);
stats[1196]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545018992896ULL));
stats[1197]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056320ULL),((void*)545018986752ULL),((void*)545019007232ULL),((void*)545018644480ULL));
stats[1198]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545019007232ULL));
stats[1199]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001198;}
stats[1200]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001199;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762456064ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001199;stats[0]++;stats[1]+=3;}
stats[1201]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,20480UL))return 2001200;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),20480UL);
stats[1202]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547788808192ULL)(((void*)545018408960ULL),((void*)545017341696ULL),((void*)545019007232ULL),((void*)548208357376ULL));
stats[1203]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547788804096ULL)(((void*)545019007232ULL),((void*)545018408960ULL));
stats[1204]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547788800000ULL)(((void*)545018993152ULL),((void*)545018408960ULL));
stats[1205]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547788795904ULL)(((void*)545018993408ULL),((void*)545018408960ULL));
stats[1206]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547788791808ULL)(((void*)545018429440ULL),((void*)545018408960ULL),((void*)545019007232ULL),((void*)545018656768ULL),((void*)545546043392ULL),value0);
stats[1207]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,long long))547788787712ULL)(((void*)545962360832ULL),((void*)545018408960ULL),((void*)545018993152ULL),((void*)545018657792ULL),((void*)545546043392ULL),((void*)545018993408ULL),value0);
stats[1208]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547788783616ULL)(((void*)545018408960ULL),((void*)545018429440ULL),((void*)545962360832ULL),((void*)545019007488ULL));
stats[1209]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018425344ULL),((void*)545018408960ULL));
stats[1210]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545018425344ULL),((void*)545019007232ULL));
stats[1211]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001210;}
stats[1212]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001211;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762458112ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001211;stats[0]++;stats[1]+=3;}
stats[1213]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016275200ULL,6144UL))return 2001212;
stats[1214]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545016275200ULL),((void*)545019007232ULL),((void*)548073689088ULL));
stats[1215]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545020056320ULL));
stats[1216]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545020062464ULL),((void*)545018986752ULL),((void*)545020056320ULL),((void*)545019007232ULL),((void*)545018650624ULL));
stats[1217]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545020062464ULL));
stats[1218]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545018986752ULL),((void*)545020062464ULL),((void*)545019007232ULL),((void*)545018647552ULL));
stats[1219]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545018986752ULL),((void*)545019007232ULL));
stats[1220]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001219;}
stats[1221]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001220;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762460160ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001220;stats[0]++;stats[1]+=3;}
stats[1222]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,49152UL))return 2001221;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),49152UL);
stats[1223]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789082624ULL)(((void*)545018408960ULL),((void*)545017341696ULL),((void*)545019007232ULL),((void*)548113186816ULL));
stats[1224]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789078528ULL)(((void*)545018458112ULL),((void*)545018408960ULL));
stats[1225]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789074432ULL)(((void*)545018482688ULL),((void*)545018408960ULL));
stats[1226]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789070336ULL)(((void*)545018408960ULL),((void*)545018458112ULL),((void*)545018482688ULL),((void*)545018992896ULL));
stats[1227]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789066240ULL)(((void*)545018433536ULL),((void*)545018408960ULL));
stats[1228]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789062144ULL)(((void*)545018986752ULL),((void*)545018408960ULL));
stats[1229]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018408960ULL),((void*)545018433536ULL));
stats[1230]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545018425344ULL),((void*)545018986752ULL));
stats[1231]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545018408960ULL),((void*)545019007232ULL));
stats[1232]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016275200ULL),((void*)545018425344ULL),((void*)545019007488ULL));
stats[1233]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001232;}
stats[1234]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,4352ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001233;}
stats[1235]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001234;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762462208ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001234;stats[0]++;stats[1]+=3;}
stats[1236]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016275200ULL)[r];unsigned b=((const unsigned*)545016275200ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001235;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762464256ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001235;stats[0]++;stats[1]+=3;}
stats[1237]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016277504ULL,6144UL))return 2001236;
stats[1238]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016283648ULL,6144UL))return 2001237;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017339904ULL),((void*)545016283648ULL),6144UL);
stats[1239]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545016277504ULL),((void*)545019007232ULL),((void*)548073705472ULL));
stats[1240]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018986752ULL),((void*)545017339904ULL),((void*)545019007488ULL),((void*)548073697280ULL));
stats[1241]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789033472ULL)(((void*)545019007232ULL),((void*)545020056320ULL),((void*)545018986752ULL));
stats[1242]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547789029376ULL)(((void*)545018408960ULL),((void*)545020062464ULL),((void*)545020056320ULL),((void*)545018986752ULL),((void*)545019007232ULL),((void*)545018653696ULL));
stats[1243]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545018986752ULL),((void*)545018408960ULL));
stats[1244]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545018986752ULL),((void*)545019007232ULL));
stats[1245]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001244;}
stats[1246]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001245;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762466304ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001245;stats[0]++;stats[1]+=3;}
stats[1247]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,1024UL))return 2001246;
stats[1248]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545018986752ULL),((void*)545016272640ULL),((void*)545019007232ULL),((void*)548073684992ULL));
stats[1249]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545018987776ULL),((void*)545018986752ULL),((void*)545018994944ULL));
stats[1250]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545016270848ULL),((void*)545018987776ULL),((void*)545019007232ULL));
stats[1251]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001250;}
stats[1252]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001251;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762468352ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001251;stats[0]++;stats[1]+=3;}
stats[1253]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016271616ULL,6144UL))return 2001252;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017340672ULL),((void*)545016271616ULL),6144UL);
stats[1254]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018986752ULL),((void*)545017340672ULL),((void*)545019007232ULL),((void*)548073676800ULL));
stats[1255]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545018986752ULL));
stats[1256]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545020056320ULL),((void*)545018408960ULL),((void*)545018986752ULL),((void*)545019007232ULL),((void*)545018659072ULL),((void*)545018658816ULL));
stats[1257]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545020056320ULL));
stats[1258]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545019007488ULL),value0);
stats[1259]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545020062464ULL));
stats[1260]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545018986752ULL),((void*)545020056320ULL),((void*)545019007232ULL),((void*)545018970624ULL));
stats[1261]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545018986752ULL),((void*)545019007232ULL));
stats[1262]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001261;}
stats[1263]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001262;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762470400ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001262;stats[0]++;stats[1]+=3;}
stats[1264]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,8192UL))return 2001263;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),8192UL);
stats[1265]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545018986752ULL),((void*)545017341696ULL),((void*)545019007232ULL),((void*)548073631744ULL));
stats[1266]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545019007232ULL),((void*)545018986752ULL));
stats[1267]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547757862912ULL)(((void*)545018408960ULL),((void*)545018986752ULL),((void*)545019007232ULL),((void*)545018982912ULL),((void*)545930379264ULL),value0);
stats[1268]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545018986752ULL),((void*)545018408960ULL),((void*)545963409408ULL),((void*)545019007488ULL));
stats[1269]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545018408960ULL),((void*)545018986752ULL));
stats[1270]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016270848ULL),((void*)545018408960ULL),((void*)545018982912ULL));
stats[1271]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001270;}
stats[1272]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001271;}
{struct Submit submit={5,6000,0,3,0,0,18446743528762472448ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001271;stats[0]++;stats[1]+=3;}
stats[1273]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016273152ULL,6144UL))return 2001272;
stats[1274]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018986752ULL),((void*)545016273152ULL),((void*)545018982912ULL),((void*)548073607168ULL));
stats[1275]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545018986752ULL));
stats[1276]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545018408960ULL),((void*)545020056320ULL),((void*)545018986752ULL),((void*)545019007232ULL),((void*)545018976768ULL));
stats[1277]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018982912ULL),((void*)545018408960ULL));
stats[1278]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056320ULL),((void*)545018408960ULL),((void*)545018982912ULL),((void*)545018973696ULL));
stats[1279]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545019007232ULL));
stats[1280]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001279;}
stats[1281]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001280;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344668672ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001280;stats[0]++;stats[1]+=3;}
stats[1282]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,98304UL))return 2001281;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),98304UL);
stats[1283]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545018415104ULL),((void*)545017341696ULL),((void*)545019007232ULL),((void*)548113088512ULL));
stats[1284]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545018513408ULL),((void*)545018415104ULL));
stats[1285]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545018562560ULL),((void*)545018415104ULL));
stats[1286]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545018611712ULL),((void*)545018513408ULL),((void*)545018562560ULL),((void*)545020062464ULL));
stats[1287]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545018415104ULL),((void*)545018611712ULL));
stats[1288]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545018431488ULL),((void*)545018611712ULL));
stats[1289]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545018447872ULL),((void*)545018611712ULL));
stats[1290]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018464256ULL),((void*)545018415104ULL));
stats[1291]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018415104ULL),((void*)545018431488ULL));
stats[1292]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018431488ULL),((void*)545018447872ULL));
stats[1293]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545018464256ULL),((void*)545018982912ULL));
stats[1294]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016275200ULL),((void*)545018415104ULL),((void*)545018983168ULL));
stats[1295]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016279552ULL),((void*)545018431488ULL),((void*)545019007232ULL));
stats[1296]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001295;}
stats[1297]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001296;}
stats[1298]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001297;}
stats[1299]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001298;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344670720ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001298;stats[0]++;stats[1]+=3;}
stats[1300]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016275200ULL)[r];unsigned b=((const unsigned*)545016275200ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001299;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344672768ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001299;stats[0]++;stats[1]+=3;}
stats[1301]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016279552ULL)[r];unsigned b=((const unsigned*)545016279552ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001300;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344674816ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001300;stats[0]++;stats[1]+=3;}
stats[1302]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016283904ULL,6144UL))return 2001301;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017339904ULL),((void*)545016283904ULL),6144UL);
stats[1303]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016290048ULL,6144UL))return 2001302;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017346048ULL),((void*)545016290048ULL),6144UL);
stats[1304]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016296192ULL,6144UL))return 2001303;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017352192ULL),((void*)545016296192ULL),6144UL);
stats[1305]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018986752ULL),((void*)545017339904ULL),((void*)545018982912ULL),((void*)548073664512ULL));
stats[1306]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018970624ULL),((void*)545017346048ULL),((void*)545018983168ULL),((void*)548073652224ULL));
stats[1307]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545017352192ULL),((void*)545019007232ULL),((void*)548073639936ULL));
stats[1308]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545018982912ULL),((void*)545018986752ULL),((void*)545018970624ULL),((void*)545020056320ULL));
stats[1309]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545020062464ULL),((void*)545018408960ULL),((void*)545018986752ULL),((void*)545018970624ULL),((void*)545020056320ULL),((void*)545018982912ULL),((void*)545018979840ULL));
stats[1310]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545020056320ULL),((void*)545020062464ULL));
stats[1311]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545019007232ULL));
stats[1312]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001311;}
stats[1313]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001312;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344676864ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001312;stats[0]++;stats[1]+=3;}
stats[1314]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,1024UL))return 2001313;
stats[1315]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545020056320ULL),((void*)545016272640ULL),((void*)545019007232ULL),((void*)548073619456ULL));
stats[1316]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545020057344ULL),((void*)545020056320ULL),((void*)545018995968ULL));
stats[1317]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545016270848ULL),((void*)545020057344ULL),((void*)545019007232ULL));
stats[1318]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001317;}
stats[1319]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001318;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344678912ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001318;stats[0]++;stats[1]+=3;}
stats[1320]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016271616ULL,6144UL))return 2001319;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017340672ULL),((void*)545016271616ULL),6144UL);
stats[1321]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545017340672ULL),((void*)545019007232ULL),((void*)548073598976ULL));
stats[1322]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545020056320ULL));
stats[1323]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545018986752ULL),((void*)545020062464ULL),((void*)545020056320ULL),((void*)545019007232ULL),((void*)545018983680ULL),((void*)545018983424ULL));
stats[1324]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545018986752ULL));
stats[1325]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545019007488ULL),value0);
stats[1326]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545018992896ULL));
stats[1327]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056320ULL),((void*)545018986752ULL),((void*)545019007232ULL),((void*)545018954496ULL));
stats[1328]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545019007232ULL));
stats[1329]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001328;}
stats[1330]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001329;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344680960ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001329;stats[0]++;stats[1]+=3;}
stats[1331]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,8192UL))return 2001330;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),8192UL);
stats[1332]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545020056320ULL),((void*)545017341696ULL),((void*)545019007232ULL),((void*)548073566208ULL));
stats[1333]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545019007232ULL),((void*)545020056320ULL));
stats[1334]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547757862912ULL)(((void*)545018970624ULL),((void*)545020056320ULL),((void*)545019007232ULL),((void*)545018966784ULL),((void*)545930379264ULL),value0);
stats[1335]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545020056320ULL),((void*)545018970624ULL),((void*)545963409408ULL),((void*)545019007488ULL));
stats[1336]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545018970624ULL),((void*)545020056320ULL));
stats[1337]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016270848ULL),((void*)545018970624ULL),((void*)545018966784ULL));
stats[1338]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001337;}
stats[1339]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001338;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344683008ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001338;stats[0]++;stats[1]+=3;}
stats[1340]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016273152ULL,6144UL))return 2001339;
stats[1341]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545016273152ULL),((void*)545018966784ULL),((void*)548073558016ULL));
stats[1342]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545020056320ULL));
stats[1343]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545020062464ULL),((void*)545018986752ULL),((void*)545020056320ULL),((void*)545019007232ULL),((void*)545018960640ULL));
stats[1344]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018966784ULL),((void*)545020062464ULL));
stats[1345]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056320ULL),((void*)545020062464ULL),((void*)545018966784ULL),((void*)545018957568ULL));
stats[1346]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545019007232ULL));
stats[1347]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001346;}
stats[1348]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001347;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344685056ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001347;stats[0]++;stats[1]+=3;}
stats[1349]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,98304UL))return 2001348;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),98304UL);
stats[1350]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545018408960ULL),((void*)545017341696ULL),((void*)545019007232ULL),((void*)548112990208ULL));
stats[1351]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545018507264ULL),((void*)545018408960ULL));
stats[1352]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545018556416ULL),((void*)545018408960ULL));
stats[1353]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545018605568ULL),((void*)545018507264ULL),((void*)545018556416ULL),((void*)545018992896ULL));
stats[1354]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545018970624ULL),((void*)545018605568ULL));
stats[1355]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545018408960ULL),((void*)545018605568ULL));
stats[1356]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545018425344ULL),((void*)545018605568ULL));
stats[1357]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018441728ULL),((void*)545018970624ULL));
stats[1358]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018970624ULL),((void*)545018408960ULL));
stats[1359]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018408960ULL),((void*)545018425344ULL));
stats[1360]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545018441728ULL),((void*)545018966784ULL));
stats[1361]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016275200ULL),((void*)545018970624ULL),((void*)545018967040ULL));
stats[1362]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016279552ULL),((void*)545018408960ULL),((void*)545019007232ULL));
stats[1363]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001362;}
stats[1364]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001363;}
stats[1365]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001364;}
stats[1366]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001365;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344687104ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001365;stats[0]++;stats[1]+=3;}
stats[1367]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016275200ULL)[r];unsigned b=((const unsigned*)545016275200ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001366;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344689152ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001366;stats[0]++;stats[1]+=3;}
stats[1368]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016279552ULL)[r];unsigned b=((const unsigned*)545016279552ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001367;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344691200ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001367;stats[0]++;stats[1]+=3;}
stats[1369]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016283904ULL,6144UL))return 2001368;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017339904ULL),((void*)545016283904ULL),6144UL);
stats[1370]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016290048ULL,6144UL))return 2001369;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017346048ULL),((void*)545016290048ULL),6144UL);
stats[1371]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016296192ULL,6144UL))return 2001370;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017352192ULL),((void*)545016296192ULL),6144UL);
stats[1372]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545017339904ULL),((void*)545018966784ULL),((void*)548073590784ULL));
stats[1373]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018954496ULL),((void*)545017346048ULL),((void*)545018967040ULL),((void*)548073582592ULL));
stats[1374]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018970624ULL),((void*)545017352192ULL),((void*)545019007232ULL),((void*)548073574400ULL));
stats[1375]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545018966784ULL),((void*)545020056320ULL),((void*)545018954496ULL),((void*)545018970624ULL));
stats[1376]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545018976768ULL),((void*)545020062464ULL),((void*)545020056320ULL),((void*)545018954496ULL),((void*)545018970624ULL),((void*)545018966784ULL),((void*)545018963712ULL));
stats[1377]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545018970624ULL),((void*)545018976768ULL));
stats[1378]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545018970624ULL),((void*)545019007232ULL));
stats[1379]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001378;}
stats[1380]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001379;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344693248ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001379;stats[0]++;stats[1]+=3;}
stats[1381]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,1024UL))return 2001380;
stats[1382]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545018970624ULL),((void*)545016272640ULL),((void*)545019007232ULL),((void*)548073553920ULL));
stats[1383]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545018971648ULL),((void*)545018970624ULL),((void*)545018996992ULL));
stats[1384]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545016270848ULL),((void*)545018971648ULL),((void*)545019007232ULL));
stats[1385]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001384;}
stats[1386]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001385;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344695296ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001385;stats[0]++;stats[1]+=3;}
stats[1387]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016271616ULL,6144UL))return 2001386;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017340672ULL),((void*)545016271616ULL),6144UL);
stats[1388]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018970624ULL),((void*)545017340672ULL),((void*)545019007232ULL),((void*)548073545728ULL));
stats[1389]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545018970624ULL));
stats[1390]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545020056320ULL),((void*)545018976768ULL),((void*)545018970624ULL),((void*)545019007232ULL),((void*)545018967552ULL),((void*)545018967296ULL));
stats[1391]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545020056320ULL));
stats[1392]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545019007488ULL),value0);
stats[1393]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545020062464ULL));
stats[1394]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545018954496ULL),((void*)545020056320ULL),((void*)545019007232ULL),((void*)545018938368ULL));
stats[1395]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545018954496ULL),((void*)545019007232ULL));
stats[1396]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001395;}
stats[1397]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001396;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344697344ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001396;stats[0]++;stats[1]+=3;}
stats[1398]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,8192UL))return 2001397;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),8192UL);
stats[1399]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545018954496ULL),((void*)545017341696ULL),((void*)545019007232ULL),((void*)548073512960ULL));
stats[1400]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545019007232ULL),((void*)545018954496ULL));
stats[1401]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547757862912ULL)(((void*)545018962688ULL),((void*)545018954496ULL),((void*)545019007232ULL),((void*)545018950656ULL),((void*)545930379264ULL),value0);
stats[1402]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545018954496ULL),((void*)545018962688ULL),((void*)545963409408ULL),((void*)545019007488ULL));
stats[1403]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545018962688ULL),((void*)545018954496ULL));
stats[1404]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016270848ULL),((void*)545018962688ULL),((void*)545018950656ULL));
stats[1405]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001404;}
stats[1406]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001405;}
{struct Submit submit={5,6000,0,3,0,0,18446743527344699392ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001405;stats[0]++;stats[1]+=3;}
stats[1407]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016273152ULL,6144UL))return 2001406;
stats[1408]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018954496ULL),((void*)545016273152ULL),((void*)545018950656ULL),((void*)548073504768ULL));
stats[1409]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545018954496ULL));
stats[1410]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545018960640ULL),((void*)545020056320ULL),((void*)545018954496ULL),((void*)545019007232ULL),((void*)545018944512ULL));
stats[1411]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018950656ULL),((void*)545018960640ULL));
stats[1412]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056320ULL),((void*)545018960640ULL),((void*)545018950656ULL),((void*)545018941440ULL));
stats[1413]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545019007232ULL));
stats[1414]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001413;}
stats[1415]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001414;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204412928ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001414;stats[0]++;stats[1]+=3;}
stats[1416]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,98304UL))return 2001415;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),98304UL);
stats[1417]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545018408960ULL),((void*)545017341696ULL),((void*)545019007232ULL),((void*)548112891904ULL));
stats[1418]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545018507264ULL),((void*)545018408960ULL));
stats[1419]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545018556416ULL),((void*)545018408960ULL));
stats[1420]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545018605568ULL),((void*)545018507264ULL),((void*)545018556416ULL),((void*)545020062464ULL));
stats[1421]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545018966784ULL),((void*)545018605568ULL));
stats[1422]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545018408960ULL),((void*)545018605568ULL));
stats[1423]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545018425344ULL),((void*)545018605568ULL));
stats[1424]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018441728ULL),((void*)545018966784ULL));
stats[1425]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018966784ULL),((void*)545018408960ULL));
stats[1426]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018408960ULL),((void*)545018425344ULL));
stats[1427]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545018441728ULL),((void*)545018950656ULL));
stats[1428]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016275200ULL),((void*)545018966784ULL),((void*)545018950912ULL));
stats[1429]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016279552ULL),((void*)545018408960ULL),((void*)545019007232ULL));
stats[1430]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001429;}
stats[1431]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001430;}
stats[1432]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001431;}
stats[1433]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001432;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204414976ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001432;stats[0]++;stats[1]+=3;}
stats[1434]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016275200ULL)[r];unsigned b=((const unsigned*)545016275200ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001433;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204417024ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001433;stats[0]++;stats[1]+=3;}
stats[1435]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016279552ULL)[r];unsigned b=((const unsigned*)545016279552ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001434;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204419072ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001434;stats[0]++;stats[1]+=3;}
stats[1436]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016283904ULL,6144UL))return 2001435;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017339904ULL),((void*)545016283904ULL),6144UL);
stats[1437]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016290048ULL,6144UL))return 2001436;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017346048ULL),((void*)545016290048ULL),6144UL);
stats[1438]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016296192ULL,6144UL))return 2001437;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017352192ULL),((void*)545016296192ULL),6144UL);
stats[1439]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018954496ULL),((void*)545017339904ULL),((void*)545018950656ULL),((void*)548073537536ULL));
stats[1440]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018938368ULL),((void*)545017346048ULL),((void*)545018950912ULL),((void*)548073529344ULL));
stats[1441]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545017352192ULL),((void*)545019007232ULL),((void*)548073521152ULL));
stats[1442]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545018950656ULL),((void*)545018954496ULL),((void*)545018938368ULL),((void*)545020056320ULL));
stats[1443]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545020062464ULL),((void*)545018960640ULL),((void*)545018954496ULL),((void*)545018938368ULL),((void*)545020056320ULL),((void*)545018950656ULL),((void*)545018947584ULL));
stats[1444]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545020056320ULL),((void*)545020062464ULL));
stats[1445]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545019007232ULL));
stats[1446]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001445;}
stats[1447]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001446;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204421120ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001446;stats[0]++;stats[1]+=3;}
stats[1448]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,1024UL))return 2001447;
stats[1449]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545020056320ULL),((void*)545016272640ULL),((void*)545019007232ULL),((void*)548073500672ULL));
stats[1450]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545020057344ULL),((void*)545020056320ULL),((void*)545018998016ULL));
stats[1451]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545016270848ULL),((void*)545020057344ULL),((void*)545019007232ULL));
stats[1452]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001451;}
stats[1453]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001452;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204423168ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001452;stats[0]++;stats[1]+=3;}
stats[1454]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016271616ULL,6144UL))return 2001453;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017340672ULL),((void*)545016271616ULL),6144UL);
stats[1455]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545017340672ULL),((void*)545019007232ULL),((void*)548073492480ULL));
stats[1456]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545020056320ULL));
stats[1457]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545018938368ULL),((void*)545020062464ULL),((void*)545020056320ULL),((void*)545019007232ULL),((void*)545018951424ULL),((void*)545018951168ULL));
stats[1458]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545018938368ULL));
stats[1459]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545019007488ULL),value0);
stats[1460]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545020056320ULL));
stats[1461]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056576ULL),((void*)545018938368ULL),((void*)545019007232ULL),((void*)545018922240ULL));
stats[1462]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056576ULL),((void*)545019007232ULL));
stats[1463]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001462;}
stats[1464]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001463;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204425216ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001463;stats[0]++;stats[1]+=3;}
stats[1465]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,8192UL))return 2001464;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),8192UL);
stats[1466]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545020056576ULL),((void*)545017341696ULL),((void*)545019007232ULL),((void*)548073459712ULL));
stats[1467]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545019007232ULL),((void*)545020056576ULL));
stats[1468]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547757862912ULL)(((void*)545018944512ULL),((void*)545020056576ULL),((void*)545019007232ULL),((void*)545018934528ULL),((void*)545930379264ULL),value0);
stats[1469]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545020056576ULL),((void*)545018944512ULL),((void*)545963409408ULL),((void*)545019007488ULL));
stats[1470]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545018944512ULL),((void*)545020056576ULL));
stats[1471]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016270848ULL),((void*)545018944512ULL),((void*)545018934528ULL));
stats[1472]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001471;}
stats[1473]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001472;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204427264ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001472;stats[0]++;stats[1]+=3;}
stats[1474]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016273152ULL,6144UL))return 2001473;
stats[1475]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056576ULL),((void*)545016273152ULL),((void*)545018934528ULL),((void*)548073451520ULL));
stats[1476]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545020056576ULL));
stats[1477]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545018944512ULL),((void*)545018938368ULL),((void*)545020056576ULL),((void*)545019007232ULL),((void*)545018928384ULL));
stats[1478]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018934528ULL),((void*)545018944512ULL));
stats[1479]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545018938368ULL),((void*)545018944512ULL),((void*)545018934528ULL),((void*)545018925312ULL));
stats[1480]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545018938368ULL),((void*)545019007232ULL));
stats[1481]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001480;}
stats[1482]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001481;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204429312ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001481;stats[0]++;stats[1]+=3;}
stats[1483]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,98304UL))return 2001482;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),98304UL);
stats[1484]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545018408960ULL),((void*)545017341696ULL),((void*)545019007232ULL),((void*)548111548416ULL));
stats[1485]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545018507264ULL),((void*)545018408960ULL));
stats[1486]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545018556416ULL),((void*)545018408960ULL));
stats[1487]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545018605568ULL),((void*)545018507264ULL),((void*)545018556416ULL),((void*)545020056320ULL));
stats[1488]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545018950656ULL),((void*)545018605568ULL));
stats[1489]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545018967040ULL),((void*)545018605568ULL));
stats[1490]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545018408960ULL),((void*)545018605568ULL));
stats[1491]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018425344ULL),((void*)545018950656ULL));
stats[1492]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018950656ULL),((void*)545018967040ULL));
stats[1493]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018967040ULL),((void*)545018408960ULL));
stats[1494]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545018425344ULL),((void*)545018934528ULL));
stats[1495]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016275200ULL),((void*)545018950656ULL),((void*)545018934784ULL));
stats[1496]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016279552ULL),((void*)545018967040ULL),((void*)545019007232ULL));
stats[1497]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001496;}
stats[1498]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001497;}
stats[1499]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001498;}
stats[1500]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001499;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204431360ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001499;stats[0]++;stats[1]+=3;}
stats[1501]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016275200ULL)[r];unsigned b=((const unsigned*)545016275200ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001500;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204433408ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001500;stats[0]++;stats[1]+=3;}
stats[1502]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016279552ULL)[r];unsigned b=((const unsigned*)545016279552ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001501;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204435456ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001501;stats[0]++;stats[1]+=3;}
stats[1503]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016283904ULL,6144UL))return 2001502;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017339904ULL),((void*)545016283904ULL),6144UL);
stats[1504]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016290048ULL,6144UL))return 2001503;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017346048ULL),((void*)545016290048ULL),6144UL);
stats[1505]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016296192ULL,6144UL))return 2001504;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017352192ULL),((void*)545016296192ULL),6144UL);
stats[1506]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018938368ULL),((void*)545017339904ULL),((void*)545018934528ULL),((void*)548073484288ULL));
stats[1507]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018922240ULL),((void*)545017346048ULL),((void*)545018934784ULL),((void*)548073476096ULL));
stats[1508]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545017352192ULL),((void*)545019007232ULL),((void*)548073467904ULL));
stats[1509]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545018934528ULL),((void*)545018938368ULL),((void*)545018922240ULL),((void*)545020056320ULL));
stats[1510]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545020062464ULL),((void*)545018944512ULL),((void*)545018938368ULL),((void*)545018922240ULL),((void*)545020056320ULL),((void*)545018934528ULL),((void*)545018931456ULL));
stats[1511]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545020056320ULL),((void*)545020062464ULL));
stats[1512]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545019007232ULL));
stats[1513]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001512;}
stats[1514]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001513;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204437504ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001513;stats[0]++;stats[1]+=3;}
stats[1515]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,1024UL))return 2001514;
stats[1516]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545020056320ULL),((void*)545016272640ULL),((void*)545019007232ULL),((void*)548073447424ULL));
stats[1517]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545020057344ULL),((void*)545020056320ULL),((void*)545018999040ULL));
stats[1518]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545016270848ULL),((void*)545020057344ULL),((void*)545019007232ULL));
stats[1519]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001518;}
stats[1520]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001519;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204439552ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001519;stats[0]++;stats[1]+=3;}
stats[1521]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016271616ULL,6144UL))return 2001520;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017340672ULL),((void*)545016271616ULL),6144UL);
stats[1522]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545017340672ULL),((void*)545019007232ULL),((void*)548073439232ULL));
stats[1523]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545020056320ULL));
stats[1524]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545018922240ULL),((void*)545020062464ULL),((void*)545020056320ULL),((void*)545019007232ULL),((void*)545018935296ULL),((void*)545018935040ULL));
stats[1525]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545018922240ULL));
stats[1526]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545019007488ULL),value0);
stats[1527]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545020056320ULL));
stats[1528]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056576ULL),((void*)545018922240ULL),((void*)545019007232ULL),((void*)545018905600ULL));
stats[1529]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056576ULL),((void*)545019007232ULL));
stats[1530]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001529;}
stats[1531]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001530;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204441600ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001530;stats[0]++;stats[1]+=3;}
stats[1532]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,16384UL))return 2001531;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),16384UL);
stats[1533]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547578646528ULL)(((void*)545018928384ULL),((void*)545017341696ULL),((void*)545019007232ULL),((void*)548073398272ULL));
stats[1534]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547578642432ULL)(((void*)545019007232ULL),((void*)545018928384ULL));
stats[1535]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547578638336ULL)(((void*)545018944768ULL),((void*)545018928384ULL),((void*)545019007232ULL),((void*)545018917888ULL),((void*)545546043392ULL),value0);
stats[1536]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547788783616ULL)(((void*)545018928384ULL),((void*)545018944768ULL),((void*)545962360832ULL),((void*)545019007488ULL));
stats[1537]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018944768ULL),((void*)545018928384ULL));
stats[1538]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545018944768ULL),((void*)545019007232ULL));
stats[1539]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001538;}
stats[1540]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001539;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204443648ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001539;stats[0]++;stats[1]+=3;}
stats[1541]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016275200ULL,6144UL))return 2001540;
stats[1542]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056576ULL),((void*)545016275200ULL),((void*)545019007232ULL),((void*)548073381888ULL));
stats[1543]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545020056576ULL));
stats[1544]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545018928384ULL),((void*)545018922240ULL),((void*)545020056576ULL),((void*)545019007232ULL),((void*)545018911744ULL));
stats[1545]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545018928384ULL));
stats[1546]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545018922240ULL),((void*)545018928384ULL),((void*)545019007232ULL),((void*)545018908672ULL));
stats[1547]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545018922240ULL),((void*)545019007232ULL));
stats[1548]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001547;}
stats[1549]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001548;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204445696ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001548;stats[0]++;stats[1]+=3;}
stats[1550]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,98304UL))return 2001549;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),98304UL);
stats[1551]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545018408960ULL),((void*)545017341696ULL),((void*)545019007232ULL),((void*)548111450112ULL));
stats[1552]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545018934528ULL),((void*)545018408960ULL));
stats[1553]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545018507264ULL),((void*)545018408960ULL));
stats[1554]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545018408960ULL),((void*)545018934528ULL),((void*)545018507264ULL),((void*)545020056320ULL));
stats[1555]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545018934528ULL),((void*)545018408960ULL));
stats[1556]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545018950912ULL),((void*)545018408960ULL));
stats[1557]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545018967296ULL),((void*)545018408960ULL));
stats[1558]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018983680ULL),((void*)545018934528ULL));
stats[1559]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018934528ULL),((void*)545018950912ULL));
stats[1560]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018950912ULL),((void*)545018967296ULL));
stats[1561]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545018983680ULL),((void*)545019007232ULL));
stats[1562]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016275200ULL),((void*)545018934528ULL),((void*)545019007488ULL));
stats[1563]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016279552ULL),((void*)545018950912ULL),((void*)545018917888ULL));
stats[1564]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001563;}
stats[1565]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001564;}
stats[1566]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001565;}
stats[1567]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001566;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204447744ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001566;stats[0]++;stats[1]+=3;}
stats[1568]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016275200ULL)[r];unsigned b=((const unsigned*)545016275200ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001567;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204449792ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001567;stats[0]++;stats[1]+=3;}
stats[1569]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016279552ULL)[r];unsigned b=((const unsigned*)545016279552ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001568;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204451840ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001568;stats[0]++;stats[1]+=3;}
stats[1570]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016283904ULL,6144UL))return 2001569;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017339904ULL),((void*)545016283904ULL),6144UL);
stats[1571]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016290048ULL,6144UL))return 2001570;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017346048ULL),((void*)545016290048ULL),6144UL);
stats[1572]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016296192ULL,6144UL))return 2001571;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017352192ULL),((void*)545016296192ULL),6144UL);
stats[1573]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018922240ULL),((void*)545017339904ULL),((void*)545019007232ULL),((void*)548073431040ULL));
stats[1574]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018905600ULL),((void*)545017346048ULL),((void*)545019007488ULL),((void*)548073422848ULL));
stats[1575]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545017352192ULL),((void*)545018917888ULL),((void*)548073414656ULL));
stats[1576]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545019007232ULL),((void*)545018922240ULL),((void*)545018905600ULL),((void*)545020056320ULL));
stats[1577]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545020062464ULL),((void*)545018928384ULL),((void*)545018922240ULL),((void*)545018905600ULL),((void*)545020056320ULL),((void*)545019007232ULL),((void*)545018914816ULL));
stats[1578]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545020056320ULL),((void*)545020062464ULL));
stats[1579]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545019007232ULL));
stats[1580]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001579;}
stats[1581]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001580;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204453888ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001580;stats[0]++;stats[1]+=3;}
stats[1582]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,1024UL))return 2001581;
stats[1583]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545020056320ULL),((void*)545016272640ULL),((void*)545019007232ULL),((void*)548073377792ULL));
stats[1584]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545020057344ULL),((void*)545020056320ULL),((void*)545019000064ULL));
stats[1585]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545016270848ULL),((void*)545020057344ULL),((void*)545019007232ULL));
stats[1586]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001585;}
stats[1587]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001586;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204455936ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001586;stats[0]++;stats[1]+=3;}
stats[1588]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016271616ULL,6144UL))return 2001587;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017340672ULL),((void*)545016271616ULL),6144UL);
stats[1589]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545017340672ULL),((void*)545019007232ULL),((void*)548073369600ULL));
stats[1590]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545020056320ULL));
stats[1591]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545018905600ULL),((void*)545020062464ULL),((void*)545020056320ULL),((void*)545019007232ULL),((void*)545018919168ULL),((void*)545018918912ULL));
stats[1592]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545018905600ULL));
stats[1593]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545019007488ULL),value0);
stats[1594]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545020056320ULL));
stats[1595]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056576ULL),((void*)545018905600ULL),((void*)545019007232ULL),((void*)545018889472ULL));
stats[1596]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056576ULL),((void*)545019007232ULL));
stats[1597]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001596;}
stats[1598]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001597;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204457984ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001597;stats[0]++;stats[1]+=3;}
stats[1599]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,8192UL))return 2001598;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),8192UL);
stats[1600]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545020056576ULL),((void*)545017341696ULL),((void*)545019007232ULL),((void*)548073336832ULL));
stats[1601]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545019007232ULL),((void*)545020056576ULL));
stats[1602]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547757862912ULL)(((void*)545018911744ULL),((void*)545020056576ULL),((void*)545019007232ULL),((void*)545018901760ULL),((void*)545930379264ULL),value0);
stats[1603]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545020056576ULL),((void*)545018911744ULL),((void*)545963409408ULL),((void*)545019007488ULL));
stats[1604]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545018911744ULL),((void*)545020056576ULL));
stats[1605]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016270848ULL),((void*)545018911744ULL),((void*)545018901760ULL));
stats[1606]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001605;}
stats[1607]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001606;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204460032ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001606;stats[0]++;stats[1]+=3;}
stats[1608]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016273152ULL,6144UL))return 2001607;
stats[1609]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056576ULL),((void*)545016273152ULL),((void*)545018901760ULL),((void*)548073328640ULL));
stats[1610]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545020056576ULL));
stats[1611]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545018911744ULL),((void*)545018905600ULL),((void*)545020056576ULL),((void*)545019007232ULL),((void*)545018895616ULL));
stats[1612]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018901760ULL),((void*)545018911744ULL));
stats[1613]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545018905600ULL),((void*)545018911744ULL),((void*)545018901760ULL),((void*)545018892544ULL));
stats[1614]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545018905600ULL),((void*)545019007232ULL));
stats[1615]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001614;}
stats[1616]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001615;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204462080ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001615;stats[0]++;stats[1]+=3;}
stats[1617]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,98304UL))return 2001616;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),98304UL);
stats[1618]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545018408960ULL),((void*)545017341696ULL),((void*)545019007232ULL),((void*)548111351808ULL));
stats[1619]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545018917888ULL),((void*)545018408960ULL));
stats[1620]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545018507264ULL),((void*)545018408960ULL));
stats[1621]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545018408960ULL),((void*)545018917888ULL),((void*)545018507264ULL),((void*)545020056320ULL));
stats[1622]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545018917888ULL),((void*)545018408960ULL));
stats[1623]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545018934272ULL),((void*)545018408960ULL));
stats[1624]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545018950656ULL),((void*)545018408960ULL));
stats[1625]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018967040ULL),((void*)545018917888ULL));
stats[1626]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018917888ULL),((void*)545018934272ULL));
stats[1627]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018934272ULL),((void*)545018950656ULL));
stats[1628]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545018967040ULL),((void*)545018901760ULL));
stats[1629]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016275200ULL),((void*)545018917888ULL),((void*)545018902016ULL));
stats[1630]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016279552ULL),((void*)545018934272ULL),((void*)545019007232ULL));
stats[1631]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001630;}
stats[1632]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001631;}
stats[1633]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001632;}
stats[1634]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001633;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204464128ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001633;stats[0]++;stats[1]+=3;}
stats[1635]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016275200ULL)[r];unsigned b=((const unsigned*)545016275200ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001634;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204466176ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001634;stats[0]++;stats[1]+=3;}
stats[1636]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016279552ULL)[r];unsigned b=((const unsigned*)545016279552ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001635;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204468224ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001635;stats[0]++;stats[1]+=3;}
stats[1637]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016283904ULL,6144UL))return 2001636;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017339904ULL),((void*)545016283904ULL),6144UL);
stats[1638]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016290048ULL,6144UL))return 2001637;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017346048ULL),((void*)545016290048ULL),6144UL);
stats[1639]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016296192ULL,6144UL))return 2001638;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017352192ULL),((void*)545016296192ULL),6144UL);
stats[1640]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018905600ULL),((void*)545017339904ULL),((void*)545018901760ULL),((void*)548073361408ULL));
stats[1641]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018889472ULL),((void*)545017346048ULL),((void*)545018902016ULL),((void*)548073353216ULL));
stats[1642]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545017352192ULL),((void*)545019007232ULL),((void*)548073345024ULL));
stats[1643]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545018901760ULL),((void*)545018905600ULL),((void*)545018889472ULL),((void*)545020056320ULL));
stats[1644]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545020062464ULL),((void*)545018911744ULL),((void*)545018905600ULL),((void*)545018889472ULL),((void*)545020056320ULL),((void*)545018901760ULL),((void*)545018898688ULL));
stats[1645]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545020056320ULL),((void*)545020062464ULL));
stats[1646]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545019007232ULL));
stats[1647]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001646;}
stats[1648]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001647;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204470272ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001647;stats[0]++;stats[1]+=3;}
stats[1649]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,1024UL))return 2001648;
stats[1650]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545020056320ULL),((void*)545016272640ULL),((void*)545019007232ULL),((void*)548073324544ULL));
stats[1651]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545020057344ULL),((void*)545020056320ULL),((void*)545019001088ULL));
stats[1652]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545016270848ULL),((void*)545020057344ULL),((void*)545019007232ULL));
stats[1653]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001652;}
stats[1654]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001653;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204472320ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001653;stats[0]++;stats[1]+=3;}
stats[1655]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016271616ULL,6144UL))return 2001654;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017340672ULL),((void*)545016271616ULL),6144UL);
stats[1656]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545017340672ULL),((void*)545019007232ULL),((void*)548073316352ULL));
stats[1657]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545020056320ULL));
stats[1658]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545018889472ULL),((void*)545020062464ULL),((void*)545020056320ULL),((void*)545019007232ULL),((void*)545018902528ULL),((void*)545018902272ULL));
stats[1659]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545018889472ULL));
stats[1660]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545019007488ULL),value0);
stats[1661]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545020056320ULL));
stats[1662]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056576ULL),((void*)545018889472ULL),((void*)545019007232ULL),((void*)545018873344ULL));
stats[1663]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056576ULL),((void*)545019007232ULL));
stats[1664]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001663;}
stats[1665]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001664;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204474368ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001664;stats[0]++;stats[1]+=3;}
stats[1666]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,8192UL))return 2001665;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),8192UL);
stats[1667]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545020056576ULL),((void*)545017341696ULL),((void*)545019007232ULL),((void*)548073283584ULL));
stats[1668]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545019007232ULL),((void*)545020056576ULL));
stats[1669]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547757862912ULL)(((void*)545018895616ULL),((void*)545020056576ULL),((void*)545019007232ULL),((void*)545018885632ULL),((void*)545930379264ULL),value0);
stats[1670]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545020056576ULL),((void*)545018895616ULL),((void*)545963409408ULL),((void*)545019007488ULL));
stats[1671]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545018895616ULL),((void*)545020056576ULL));
stats[1672]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016270848ULL),((void*)545018895616ULL),((void*)545018885632ULL));
stats[1673]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001672;}
stats[1674]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001673;}
{struct Submit submit={5,6000,0,3,0,0,18446743524204476416ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001673;stats[0]++;stats[1]+=3;}
stats[1675]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016273152ULL,6144UL))return 2001674;
stats[1676]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056576ULL),((void*)545016273152ULL),((void*)545018885632ULL),((void*)548073275392ULL));
stats[1677]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545020056576ULL));
stats[1678]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545018895616ULL),((void*)545018889472ULL),((void*)545020056576ULL),((void*)545019007232ULL),((void*)545018879488ULL));
stats[1679]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018885632ULL),((void*)545018895616ULL));
stats[1680]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545018889472ULL),((void*)545018895616ULL),((void*)545018885632ULL),((void*)545018876416ULL));
stats[1681]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545018889472ULL),((void*)545019007232ULL));
stats[1682]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001681;}
stats[1683]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001682;}
{struct Submit submit={5,6000,0,3,0,0,18446743526432505856ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001682;stats[0]++;stats[1]+=3;}
stats[1684]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,98304UL))return 2001683;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),98304UL);
stats[1685]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545018901760ULL),((void*)545017341696ULL),((void*)545019007232ULL),((void*)548111253504ULL));
stats[1686]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545018408960ULL),((void*)545018901760ULL));
stats[1687]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545018458112ULL),((void*)545018901760ULL));
stats[1688]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545018901760ULL),((void*)545018408960ULL),((void*)545018458112ULL),((void*)545020056320ULL));
stats[1689]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545018950912ULL),((void*)545018901760ULL));
stats[1690]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545018967296ULL),((void*)545018901760ULL));
stats[1691]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545018983680ULL),((void*)545018901760ULL));
stats[1692]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018901760ULL),((void*)545018950912ULL));
stats[1693]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018918144ULL),((void*)545018967296ULL));
stats[1694]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018934528ULL),((void*)545018983680ULL));
stats[1695]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545018901760ULL),((void*)545018885632ULL));
stats[1696]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016275200ULL),((void*)545018918144ULL),((void*)545018885888ULL));
stats[1697]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016279552ULL),((void*)545018934528ULL),((void*)545019007232ULL));
stats[1698]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001697;}
stats[1699]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001698;}
stats[1700]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001699;}
stats[1701]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001700;}
{struct Submit submit={5,6000,0,3,0,0,18446743526432507904ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001700;stats[0]++;stats[1]+=3;}
stats[1702]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016275200ULL)[r];unsigned b=((const unsigned*)545016275200ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001701;}
{struct Submit submit={5,6000,0,3,0,0,18446743526432509952ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001701;stats[0]++;stats[1]+=3;}
stats[1703]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016279552ULL)[r];unsigned b=((const unsigned*)545016279552ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001702;}
{struct Submit submit={5,6000,0,3,0,0,18446743526432512000ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001702;stats[0]++;stats[1]+=3;}
stats[1704]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016283904ULL,6144UL))return 2001703;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017339904ULL),((void*)545016283904ULL),6144UL);
stats[1705]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016290048ULL,6144UL))return 2001704;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017346048ULL),((void*)545016290048ULL),6144UL);
stats[1706]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016296192ULL,6144UL))return 2001705;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017352192ULL),((void*)545016296192ULL),6144UL);
stats[1707]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018889472ULL),((void*)545017339904ULL),((void*)545018885632ULL),((void*)548073308160ULL));
stats[1708]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018873344ULL),((void*)545017346048ULL),((void*)545018885888ULL),((void*)548073299968ULL));
stats[1709]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545017352192ULL),((void*)545019007232ULL),((void*)548073291776ULL));
stats[1710]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545018885632ULL),((void*)545018889472ULL),((void*)545018873344ULL),((void*)545020056320ULL));
stats[1711]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545020062464ULL),((void*)545018895616ULL),((void*)545018889472ULL),((void*)545018873344ULL),((void*)545020056320ULL),((void*)545018885632ULL),((void*)545018882560ULL));
stats[1712]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545020056320ULL),((void*)545020062464ULL));
stats[1713]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545019007232ULL));
stats[1714]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001713;}
stats[1715]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001714;}
{struct Submit submit={5,6000,0,3,0,0,18446743526432514048ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001714;stats[0]++;stats[1]+=3;}
stats[1716]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,1024UL))return 2001715;
stats[1717]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545020056320ULL),((void*)545016272640ULL),((void*)545019007232ULL),((void*)548073271296ULL));
stats[1718]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545020057344ULL),((void*)545020056320ULL),((void*)545019002112ULL));
stats[1719]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545016270848ULL),((void*)545020057344ULL),((void*)545019007232ULL));
stats[1720]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001719;}
stats[1721]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001720;}
{struct Submit submit={5,6000,0,3,0,0,18446743526432516096ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001720;stats[0]++;stats[1]+=3;}
stats[1722]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016271616ULL,6144UL))return 2001721;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017340672ULL),((void*)545016271616ULL),6144UL);
stats[1723]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545017340672ULL),((void*)545019007232ULL),((void*)548073263104ULL));
stats[1724]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545020056320ULL));
stats[1725]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545018873344ULL),((void*)545020062464ULL),((void*)545020056320ULL),((void*)545019007232ULL),((void*)545018886400ULL),((void*)545018886144ULL));
stats[1726]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545018873344ULL));
stats[1727]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545019007488ULL),value0);
stats[1728]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545020056320ULL));
stats[1729]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056576ULL),((void*)545018873344ULL),((void*)545019007232ULL),((void*)545018857216ULL));
stats[1730]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056576ULL),((void*)545019007232ULL));
stats[1731]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001730;}
stats[1732]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001731;}
{struct Submit submit={5,6000,0,3,0,0,18446743526432518144ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001731;stats[0]++;stats[1]+=3;}
stats[1733]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,8192UL))return 2001732;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),8192UL);
stats[1734]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545020056576ULL),((void*)545017341696ULL),((void*)545019007232ULL),((void*)548073230336ULL));
stats[1735]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545019007232ULL),((void*)545020056576ULL));
stats[1736]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547757862912ULL)(((void*)545018879488ULL),((void*)545020056576ULL),((void*)545019007232ULL),((void*)545018869504ULL),((void*)545930379264ULL),value0);
stats[1737]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545020056576ULL),((void*)545018879488ULL),((void*)545963409408ULL),((void*)545019007488ULL));
stats[1738]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545018879488ULL),((void*)545020056576ULL));
stats[1739]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016270848ULL),((void*)545018879488ULL),((void*)545018869504ULL));
stats[1740]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001739;}
stats[1741]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001740;}
{struct Submit submit={5,6000,0,3,0,0,18446743526432520192ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001740;stats[0]++;stats[1]+=3;}
stats[1742]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016273152ULL,6144UL))return 2001741;
stats[1743]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056576ULL),((void*)545016273152ULL),((void*)545018869504ULL),((void*)548073222144ULL));
stats[1744]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545020056576ULL));
stats[1745]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545018879488ULL),((void*)545018873344ULL),((void*)545020056576ULL),((void*)545019007232ULL),((void*)545018863360ULL));
stats[1746]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018869504ULL),((void*)545018879488ULL));
stats[1747]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545018873344ULL),((void*)545018879488ULL),((void*)545018869504ULL),((void*)545018860288ULL));
stats[1748]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545018873344ULL),((void*)545019007232ULL));
stats[1749]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001748;}
stats[1750]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001749;}
{struct Submit submit={5,6000,0,3,0,0,18446743526432522240ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001749;stats[0]++;stats[1]+=3;}
stats[1751]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,98304UL))return 2001750;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),98304UL);
stats[1752]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545018885632ULL),((void*)545017341696ULL),((void*)545019007232ULL),((void*)548111155200ULL));
stats[1753]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545018408960ULL),((void*)545018885632ULL));
stats[1754]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545018458112ULL),((void*)545018885632ULL));
stats[1755]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545018885632ULL),((void*)545018408960ULL),((void*)545018458112ULL),((void*)545020056320ULL));
stats[1756]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545018934784ULL),((void*)545018885632ULL));
stats[1757]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545018951168ULL),((void*)545018885632ULL));
stats[1758]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545018967552ULL),((void*)545018885632ULL));
stats[1759]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018983936ULL),((void*)545018934784ULL));
stats[1760]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018885632ULL),((void*)545018951168ULL));
stats[1761]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018902016ULL),((void*)545018967552ULL));
stats[1762]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545018983936ULL),((void*)545018869504ULL));
stats[1763]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016275200ULL),((void*)545018885632ULL),((void*)545018869760ULL));
stats[1764]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016279552ULL),((void*)545018902016ULL),((void*)545019007232ULL));
stats[1765]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001764;}
stats[1766]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001765;}
stats[1767]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001766;}
stats[1768]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001767;}
{struct Submit submit={5,6000,0,3,0,0,18446743526432524288ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001767;stats[0]++;stats[1]+=3;}
stats[1769]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016275200ULL)[r];unsigned b=((const unsigned*)545016275200ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001768;}
{struct Submit submit={5,6000,0,3,0,0,18446743526432526336ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001768;stats[0]++;stats[1]+=3;}
stats[1770]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016279552ULL)[r];unsigned b=((const unsigned*)545016279552ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001769;}
{struct Submit submit={5,6000,0,3,0,0,18446743526432528384ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001769;stats[0]++;stats[1]+=3;}
stats[1771]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016283904ULL,6144UL))return 2001770;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017339904ULL),((void*)545016283904ULL),6144UL);
stats[1772]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016290048ULL,6144UL))return 2001771;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017346048ULL),((void*)545016290048ULL),6144UL);
stats[1773]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016296192ULL,6144UL))return 2001772;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017352192ULL),((void*)545016296192ULL),6144UL);
stats[1774]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018873344ULL),((void*)545017339904ULL),((void*)545018869504ULL),((void*)548073254912ULL));
stats[1775]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018857216ULL),((void*)545017346048ULL),((void*)545018869760ULL),((void*)548073246720ULL));
stats[1776]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545017352192ULL),((void*)545019007232ULL),((void*)548073238528ULL));
stats[1777]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545018869504ULL),((void*)545018873344ULL),((void*)545018857216ULL),((void*)545020056320ULL));
stats[1778]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545020062464ULL),((void*)545018879488ULL),((void*)545018873344ULL),((void*)545018857216ULL),((void*)545020056320ULL),((void*)545018869504ULL),((void*)545018866432ULL));
stats[1779]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545020056320ULL),((void*)545020062464ULL));
stats[1780]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545019007232ULL));
stats[1781]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001780;}
stats[1782]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001781;}
{struct Submit submit={5,6000,0,3,0,0,18446743526432530432ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001781;stats[0]++;stats[1]+=3;}
stats[1783]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,1024UL))return 2001782;
stats[1784]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545020056320ULL),((void*)545016272640ULL),((void*)545019007232ULL),((void*)548072824832ULL));
stats[1785]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545020057344ULL),((void*)545020056320ULL),((void*)545019003136ULL));
stats[1786]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545016270848ULL),((void*)545020057344ULL),((void*)545019007232ULL));
stats[1787]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001786;}
stats[1788]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001787;}
{struct Submit submit={5,6000,0,3,0,0,18446743526432532480ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001787;stats[0]++;stats[1]+=3;}
stats[1789]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016271616ULL,6144UL))return 2001788;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017340672ULL),((void*)545016271616ULL),6144UL);
stats[1790]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545017340672ULL),((void*)545019007232ULL),((void*)548072816640ULL));
stats[1791]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545020056320ULL));
stats[1792]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545018857216ULL),((void*)545020062464ULL),((void*)545020056320ULL),((void*)545019007232ULL),((void*)545018870272ULL),((void*)545018870016ULL));
stats[1793]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545018857216ULL));
stats[1794]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545019007488ULL),value0);
stats[1795]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545020056320ULL));
stats[1796]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056576ULL),((void*)545018857216ULL),((void*)545019007232ULL),((void*)545018841088ULL));
stats[1797]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056576ULL),((void*)545019007232ULL));
stats[1798]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001797;}
stats[1799]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001798;}
{struct Submit submit={5,6000,0,3,0,0,18446743526432534528ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001798;stats[0]++;stats[1]+=3;}
stats[1800]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,8192UL))return 2001799;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),8192UL);
stats[1801]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545020056576ULL),((void*)545017341696ULL),((void*)545019007232ULL),((void*)548072783872ULL));
stats[1802]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545019007232ULL),((void*)545020056576ULL));
stats[1803]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547757862912ULL)(((void*)545018863360ULL),((void*)545020056576ULL),((void*)545019007232ULL),((void*)545018853376ULL),((void*)545930379264ULL),value0);
stats[1804]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545020056576ULL),((void*)545018863360ULL),((void*)545963409408ULL),((void*)545019007488ULL));
stats[1805]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545018863360ULL),((void*)545020056576ULL));
stats[1806]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016270848ULL),((void*)545018863360ULL),((void*)545018853376ULL));
stats[1807]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001806;}
stats[1808]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001807;}
{struct Submit submit={5,6000,0,3,0,0,18446743526432536576ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001807;stats[0]++;stats[1]+=3;}
stats[1809]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016273152ULL,6144UL))return 2001808;
stats[1810]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056576ULL),((void*)545016273152ULL),((void*)545018853376ULL),((void*)548072775680ULL));
stats[1811]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545020056576ULL));
stats[1812]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545018863360ULL),((void*)545018857216ULL),((void*)545020056576ULL),((void*)545019007232ULL),((void*)545018847232ULL));
stats[1813]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018853376ULL),((void*)545018863360ULL));
stats[1814]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545018857216ULL),((void*)545018863360ULL),((void*)545018853376ULL),((void*)545018844160ULL));
stats[1815]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545018857216ULL),((void*)545019007232ULL));
stats[1816]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001815;}
stats[1817]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001816;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739383296ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001816;stats[0]++;stats[1]+=3;}
stats[1818]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,98304UL))return 2001817;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),98304UL);
stats[1819]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545018869504ULL),((void*)545017341696ULL),((void*)545019007232ULL),((void*)548111056896ULL));
stats[1820]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545018408960ULL),((void*)545018869504ULL));
stats[1821]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545018458112ULL),((void*)545018869504ULL));
stats[1822]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545018869504ULL),((void*)545018408960ULL),((void*)545018458112ULL),((void*)545020056320ULL));
stats[1823]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545018918656ULL),((void*)545018869504ULL));
stats[1824]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545018935040ULL),((void*)545018869504ULL));
stats[1825]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545018951424ULL),((void*)545018869504ULL));
stats[1826]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018967808ULL),((void*)545018918656ULL));
stats[1827]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018984192ULL),((void*)545018935040ULL));
stats[1828]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018869504ULL),((void*)545018951424ULL));
stats[1829]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545018967808ULL),((void*)545018853376ULL));
stats[1830]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016275200ULL),((void*)545018984192ULL),((void*)545018853632ULL));
stats[1831]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016279552ULL),((void*)545018869504ULL),((void*)545019007232ULL));
stats[1832]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001831;}
stats[1833]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001832;}
stats[1834]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001833;}
stats[1835]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001834;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739385344ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001834;stats[0]++;stats[1]+=3;}
stats[1836]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016275200ULL)[r];unsigned b=((const unsigned*)545016275200ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001835;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739387392ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001835;stats[0]++;stats[1]+=3;}
stats[1837]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016279552ULL)[r];unsigned b=((const unsigned*)545016279552ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001836;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739389440ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001836;stats[0]++;stats[1]+=3;}
stats[1838]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016283904ULL,6144UL))return 2001837;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017339904ULL),((void*)545016283904ULL),6144UL);
stats[1839]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016290048ULL,6144UL))return 2001838;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017346048ULL),((void*)545016290048ULL),6144UL);
stats[1840]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016296192ULL,6144UL))return 2001839;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017352192ULL),((void*)545016296192ULL),6144UL);
stats[1841]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018857216ULL),((void*)545017339904ULL),((void*)545018853376ULL),((void*)548072808448ULL));
stats[1842]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018841088ULL),((void*)545017346048ULL),((void*)545018853632ULL),((void*)548072800256ULL));
stats[1843]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545017352192ULL),((void*)545019007232ULL),((void*)548072792064ULL));
stats[1844]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545018853376ULL),((void*)545018857216ULL),((void*)545018841088ULL),((void*)545020056320ULL));
stats[1845]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545020062464ULL),((void*)545018863360ULL),((void*)545018857216ULL),((void*)545018841088ULL),((void*)545020056320ULL),((void*)545018853376ULL),((void*)545018850304ULL));
stats[1846]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545020056320ULL),((void*)545020062464ULL));
stats[1847]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545019007232ULL));
stats[1848]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001847;}
stats[1849]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001848;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739391488ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001848;stats[0]++;stats[1]+=3;}
stats[1850]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,1024UL))return 2001849;
stats[1851]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545020056320ULL),((void*)545016272640ULL),((void*)545019007232ULL),((void*)548072771584ULL));
stats[1852]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545020057344ULL),((void*)545020056320ULL),((void*)545019004160ULL));
stats[1853]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545016270848ULL),((void*)545020057344ULL),((void*)545019007232ULL));
stats[1854]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001853;}
stats[1855]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001854;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739393536ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001854;stats[0]++;stats[1]+=3;}
stats[1856]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016271616ULL,6144UL))return 2001855;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017340672ULL),((void*)545016271616ULL),6144UL);
stats[1857]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545017340672ULL),((void*)545019007232ULL),((void*)548072763392ULL));
stats[1858]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545020056320ULL));
stats[1859]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545018841088ULL),((void*)545020062464ULL),((void*)545020056320ULL),((void*)545019007232ULL),((void*)545018854144ULL),((void*)545018853888ULL));
stats[1860]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545018841088ULL));
stats[1861]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545019007488ULL),value0);
stats[1862]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545020056320ULL));
stats[1863]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056576ULL),((void*)545018841088ULL),((void*)545019007232ULL),((void*)545018824448ULL));
stats[1864]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056576ULL),((void*)545019007232ULL));
stats[1865]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001864;}
stats[1866]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001865;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739395584ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001865;stats[0]++;stats[1]+=3;}
stats[1867]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,16384UL))return 2001866;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),16384UL);
stats[1868]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547578646528ULL)(((void*)545018847232ULL),((void*)545017341696ULL),((void*)545019007232ULL),((void*)548072722432ULL));
stats[1869]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547578642432ULL)(((void*)545019007232ULL),((void*)545018847232ULL));
stats[1870]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547578638336ULL)(((void*)545018863616ULL),((void*)545018847232ULL),((void*)545019007232ULL),((void*)545018836736ULL),((void*)545546043392ULL),value0);
stats[1871]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547788783616ULL)(((void*)545018847232ULL),((void*)545018863616ULL),((void*)545962360832ULL),((void*)545019007488ULL));
stats[1872]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018863616ULL),((void*)545018847232ULL));
stats[1873]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545018863616ULL),((void*)545019007232ULL));
stats[1874]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001873;}
stats[1875]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001874;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739397632ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001874;stats[0]++;stats[1]+=3;}
stats[1876]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016275200ULL,6144UL))return 2001875;
stats[1877]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056576ULL),((void*)545016275200ULL),((void*)545019007232ULL),((void*)548072714240ULL));
stats[1878]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545020056576ULL));
stats[1879]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545018847232ULL),((void*)545018841088ULL),((void*)545020056576ULL),((void*)545019007232ULL),((void*)545018830592ULL));
stats[1880]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545018847232ULL));
stats[1881]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545018841088ULL),((void*)545018847232ULL),((void*)545019007232ULL),((void*)545018827520ULL));
stats[1882]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545018841088ULL),((void*)545019007232ULL));
stats[1883]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001882;}
stats[1884]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001883;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739399680ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001883;stats[0]++;stats[1]+=3;}
stats[1885]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,98304UL))return 2001884;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),98304UL);
stats[1886]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545018853376ULL),((void*)545017341696ULL),((void*)545019007232ULL),((void*)548110958592ULL));
stats[1887]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545018951680ULL),((void*)545018853376ULL));
stats[1888]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545018408960ULL),((void*)545018853376ULL));
stats[1889]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545018853376ULL),((void*)545018951680ULL),((void*)545018408960ULL),((void*)545020056320ULL));
stats[1890]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545018902528ULL),((void*)545018853376ULL));
stats[1891]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545018918912ULL),((void*)545018853376ULL));
stats[1892]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545018935296ULL),((void*)545018853376ULL));
stats[1893]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018853376ULL),((void*)545018902528ULL));
stats[1894]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018869760ULL),((void*)545018918912ULL));
stats[1895]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018886144ULL),((void*)545018935296ULL));
stats[1896]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545018853376ULL),((void*)545019007232ULL));
stats[1897]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016275200ULL),((void*)545018869760ULL),((void*)545019007488ULL));
stats[1898]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016279552ULL),((void*)545018886144ULL),((void*)545018836736ULL));
stats[1899]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001898;}
stats[1900]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001899;}
stats[1901]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001900;}
stats[1902]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001901;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739401728ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001901;stats[0]++;stats[1]+=3;}
stats[1903]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016275200ULL)[r];unsigned b=((const unsigned*)545016275200ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001902;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739403776ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001902;stats[0]++;stats[1]+=3;}
stats[1904]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016279552ULL)[r];unsigned b=((const unsigned*)545016279552ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001903;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739405824ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001903;stats[0]++;stats[1]+=3;}
stats[1905]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016283904ULL,6144UL))return 2001904;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017339904ULL),((void*)545016283904ULL),6144UL);
stats[1906]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016290048ULL,6144UL))return 2001905;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017346048ULL),((void*)545016290048ULL),6144UL);
stats[1907]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016296192ULL,6144UL))return 2001906;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017352192ULL),((void*)545016296192ULL),6144UL);
stats[1908]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018841088ULL),((void*)545017339904ULL),((void*)545019007232ULL),((void*)548072755200ULL));
stats[1909]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018824448ULL),((void*)545017346048ULL),((void*)545019007488ULL),((void*)548072747008ULL));
stats[1910]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545017352192ULL),((void*)545018836736ULL),((void*)548072738816ULL));
stats[1911]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545019007232ULL),((void*)545018841088ULL),((void*)545018824448ULL),((void*)545020056320ULL));
stats[1912]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545020062464ULL),((void*)545018847232ULL),((void*)545018841088ULL),((void*)545018824448ULL),((void*)545020056320ULL),((void*)545019007232ULL),((void*)545018833664ULL));
stats[1913]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545020056320ULL),((void*)545020062464ULL));
stats[1914]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545019007232ULL));
stats[1915]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001914;}
stats[1916]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001915;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739407872ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001915;stats[0]++;stats[1]+=3;}
stats[1917]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,1024UL))return 2001916;
stats[1918]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545020056320ULL),((void*)545016272640ULL),((void*)545019007232ULL),((void*)548072710144ULL));
stats[1919]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545020057344ULL),((void*)545020056320ULL),((void*)545019005184ULL));
stats[1920]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545016270848ULL),((void*)545020057344ULL),((void*)545019007232ULL));
stats[1921]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001920;}
stats[1922]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001921;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739409920ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001921;stats[0]++;stats[1]+=3;}
stats[1923]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016271616ULL,6144UL))return 2001922;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017340672ULL),((void*)545016271616ULL),6144UL);
stats[1924]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545017340672ULL),((void*)545019007232ULL),((void*)548072701952ULL));
stats[1925]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545020056320ULL));
stats[1926]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545018824448ULL),((void*)545020062464ULL),((void*)545020056320ULL),((void*)545019007232ULL),((void*)545018838016ULL),((void*)545018837760ULL));
stats[1927]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545018824448ULL));
stats[1928]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545019007488ULL),value0);
stats[1929]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545020056320ULL));
stats[1930]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056576ULL),((void*)545018824448ULL),((void*)545019007232ULL),((void*)545018808320ULL));
stats[1931]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056576ULL),((void*)545019007232ULL));
stats[1932]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001931;}
stats[1933]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001932;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739411968ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001932;stats[0]++;stats[1]+=3;}
stats[1934]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,8192UL))return 2001933;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),8192UL);
stats[1935]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545020056576ULL),((void*)545017341696ULL),((void*)545019007232ULL),((void*)548072669184ULL));
stats[1936]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545019007232ULL),((void*)545020056576ULL));
stats[1937]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547757862912ULL)(((void*)545018830592ULL),((void*)545020056576ULL),((void*)545019007232ULL),((void*)545018820608ULL),((void*)545930379264ULL),value0);
stats[1938]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545020056576ULL),((void*)545018830592ULL),((void*)545963409408ULL),((void*)545019007488ULL));
stats[1939]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545018830592ULL),((void*)545020056576ULL));
stats[1940]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016270848ULL),((void*)545018830592ULL),((void*)545018820608ULL));
stats[1941]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001940;}
stats[1942]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001941;}
{struct Submit submit={5,6000,0,3,0,0,18446743524739414016ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001941;stats[0]++;stats[1]+=3;}
stats[1943]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016273152ULL,6144UL))return 2001942;
stats[1944]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056576ULL),((void*)545016273152ULL),((void*)545018820608ULL),((void*)548072660992ULL));
stats[1945]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545019007232ULL),((void*)545020056576ULL));
stats[1946]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545018830592ULL),((void*)545018824448ULL),((void*)545020056576ULL),((void*)545019007232ULL),((void*)545018814464ULL));
stats[1947]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018820608ULL),((void*)545018830592ULL));
stats[1948]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545018824448ULL),((void*)545018830592ULL),((void*)545018820608ULL),((void*)545018811392ULL));
stats[1949]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545018824448ULL),((void*)545019007232ULL));
stats[1950]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001949;}
stats[1951]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001950;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431260672ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001950;stats[0]++;stats[1]+=3;}
stats[1952]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,98304UL))return 2001951;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),98304UL);
stats[1953]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545018836736ULL),((void*)545017341696ULL),((void*)545019007232ULL),((void*)548110860288ULL));
stats[1954]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545018935040ULL),((void*)545018836736ULL));
stats[1955]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545018408960ULL),((void*)545018836736ULL));
stats[1956]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545018836736ULL),((void*)545018935040ULL),((void*)545018408960ULL),((void*)545020056320ULL));
stats[1957]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545018885888ULL),((void*)545018836736ULL));
stats[1958]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545018902272ULL),((void*)545018836736ULL));
stats[1959]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545018918656ULL),((void*)545018836736ULL));
stats[1960]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018836736ULL),((void*)545018885888ULL));
stats[1961]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018853120ULL),((void*)545018902272ULL));
stats[1962]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018869504ULL),((void*)545018918656ULL));
stats[1963]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545018836736ULL),((void*)545018820608ULL));
stats[1964]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016275200ULL),((void*)545018853120ULL),((void*)545018820864ULL));
stats[1965]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016279552ULL),((void*)545018869504ULL),((void*)545019007232ULL));
stats[1966]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001965;}
stats[1967]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001966;}
stats[1968]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001967;}
stats[1969]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001968;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431262720ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001968;stats[0]++;stats[1]+=3;}
stats[1970]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016275200ULL)[r];unsigned b=((const unsigned*)545016275200ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001969;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431264768ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001969;stats[0]++;stats[1]+=3;}
stats[1971]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016279552ULL)[r];unsigned b=((const unsigned*)545016279552ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001970;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431266816ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001970;stats[0]++;stats[1]+=3;}
stats[1972]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016283904ULL,6144UL))return 2001971;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017339904ULL),((void*)545016283904ULL),6144UL);
stats[1973]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016290048ULL,6144UL))return 2001972;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017346048ULL),((void*)545016290048ULL),6144UL);
stats[1974]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016296192ULL,6144UL))return 2001973;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017352192ULL),((void*)545016296192ULL),6144UL);
stats[1975]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018824448ULL),((void*)545017339904ULL),((void*)545018820608ULL),((void*)548072693760ULL));
stats[1976]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018808320ULL),((void*)545017346048ULL),((void*)545018820864ULL),((void*)548072685568ULL));
stats[1977]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545017352192ULL),((void*)545019007232ULL),((void*)548072677376ULL));
stats[1978]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545018820608ULL),((void*)545018824448ULL),((void*)545018808320ULL),((void*)545020056320ULL));
stats[1979]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545020062464ULL),((void*)545018830592ULL),((void*)545018824448ULL),((void*)545018808320ULL),((void*)545020056320ULL),((void*)545018820608ULL),((void*)545018817536ULL));
stats[1980]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545020056320ULL),((void*)545020062464ULL));
stats[1981]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545019007232ULL));
stats[1982]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001981;}
stats[1983]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001982;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431268864ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001982;stats[0]++;stats[1]+=3;}
stats[1984]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,1024UL))return 2001983;
stats[1985]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545020056320ULL),((void*)545016272640ULL),((void*)545019007232ULL),((void*)548072656896ULL));
stats[1986]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545020057344ULL),((void*)545020056320ULL),((void*)545019006208ULL));
stats[1987]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545016270848ULL),((void*)545020057344ULL),((void*)545020056320ULL));
stats[1988]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001987;}
stats[1989]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001988;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431270912ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001988;stats[0]++;stats[1]+=3;}
stats[1990]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016271616ULL,6144UL))return 2001989;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017340672ULL),((void*)545016271616ULL),6144UL);
stats[1991]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018808320ULL),((void*)545017340672ULL),((void*)545020056320ULL),((void*)548072648704ULL));
stats[1992]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545020056320ULL),((void*)545018808320ULL));
stats[1993]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545018814464ULL),((void*)545020062464ULL),((void*)545018808320ULL),((void*)545020056320ULL),((void*)545018821376ULL),((void*)545018821120ULL));
stats[1994]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018808320ULL),((void*)545018814464ULL));
stats[1995]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545018808576ULL),value0);
stats[1996]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545018808832ULL));
stats[1997]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056320ULL),((void*)545018814464ULL),((void*)545018808320ULL),((void*)545018792192ULL));
stats[1998]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545018808320ULL));
stats[1999]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2001998;}
stats[2000]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1001999;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431272960ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2001999;stats[0]++;stats[1]+=3;}
stats[2001]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,8192UL))return 2002000;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),8192UL);
stats[2002]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545020056320ULL),((void*)545017341696ULL),((void*)545018808320ULL),((void*)548072615936ULL));
stats[2003]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545018808320ULL),((void*)545020056320ULL));
stats[2004]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547757862912ULL)(((void*)545018820608ULL),((void*)545020056320ULL),((void*)545018808320ULL),((void*)545018804480ULL),((void*)545930379264ULL),value0);
stats[2005]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545020056320ULL),((void*)545018820608ULL),((void*)545963409408ULL),((void*)545018808576ULL));
stats[2006]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545018820608ULL),((void*)545020056320ULL));
stats[2007]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016270848ULL),((void*)545018820608ULL),((void*)545018804480ULL));
stats[2008]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002007;}
stats[2009]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002008;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431275008ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002008;stats[0]++;stats[1]+=3;}
stats[2010]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016273152ULL,6144UL))return 2002009;
stats[2011]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545016273152ULL),((void*)545018804480ULL),((void*)548072607744ULL));
stats[2012]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018808320ULL),((void*)545020056320ULL));
stats[2013]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545020062464ULL),((void*)545018814464ULL),((void*)545020056320ULL),((void*)545018808320ULL),((void*)545018798336ULL));
stats[2014]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018804480ULL),((void*)545020062464ULL));
stats[2015]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056320ULL),((void*)545020062464ULL),((void*)545018804480ULL),((void*)545018795264ULL));
stats[2016]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545018808320ULL));
stats[2017]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002016;}
stats[2018]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002017;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431277056ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002017;stats[0]++;stats[1]+=3;}
stats[2019]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,98304UL))return 2002018;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),98304UL);
stats[2020]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545018809088ULL),((void*)545017341696ULL),((void*)545018808320ULL),((void*)548110761984ULL));
stats[2021]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545018907392ULL),((void*)545018809088ULL));
stats[2022]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545018956544ULL),((void*)545018809088ULL));
stats[2023]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545018809088ULL),((void*)545018907392ULL),((void*)545018956544ULL),((void*)545018808832ULL));
stats[2024]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545018858240ULL),((void*)545018809088ULL));
stats[2025]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545018874624ULL),((void*)545018809088ULL));
stats[2026]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545018891008ULL),((void*)545018809088ULL));
stats[2027]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018808320ULL),((void*)545018858240ULL));
stats[2028]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018824704ULL),((void*)545018874624ULL));
stats[2029]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018841088ULL),((void*)545018891008ULL));
stats[2030]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545018808320ULL),((void*)545018804480ULL));
stats[2031]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016275200ULL),((void*)545018824704ULL),((void*)545018804736ULL));
stats[2032]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016279552ULL),((void*)545018841088ULL),((void*)545020056320ULL));
stats[2033]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002032;}
stats[2034]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002033;}
stats[2035]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002034;}
stats[2036]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002035;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431279104ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002035;stats[0]++;stats[1]+=3;}
stats[2037]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016275200ULL)[r];unsigned b=((const unsigned*)545016275200ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002036;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431281152ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002036;stats[0]++;stats[1]+=3;}
stats[2038]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016279552ULL)[r];unsigned b=((const unsigned*)545016279552ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002037;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431283200ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002037;stats[0]++;stats[1]+=3;}
stats[2039]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016283904ULL,6144UL))return 2002038;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017339904ULL),((void*)545016283904ULL),6144UL);
stats[2040]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016290048ULL,6144UL))return 2002039;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017346048ULL),((void*)545016290048ULL),6144UL);
stats[2041]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016296192ULL,6144UL))return 2002040;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017352192ULL),((void*)545016296192ULL),6144UL);
stats[2042]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018792192ULL),((void*)545017339904ULL),((void*)545018804480ULL),((void*)548072640512ULL));
stats[2043]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018808320ULL),((void*)545017346048ULL),((void*)545018804736ULL),((void*)548072632320ULL));
stats[2044]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018814464ULL),((void*)545017352192ULL),((void*)545020056320ULL),((void*)548072624128ULL));
stats[2045]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545018804480ULL),((void*)545018792192ULL),((void*)545018808320ULL),((void*)545018814464ULL));
stats[2046]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545020056320ULL),((void*)545020062464ULL),((void*)545018792192ULL),((void*)545018808320ULL),((void*)545018814464ULL),((void*)545018804480ULL),((void*)545018801408ULL));
stats[2047]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545020062464ULL),((void*)545020056320ULL));
stats[2048]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020062464ULL),((void*)545018792192ULL));
stats[2049]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002048;}
stats[2050]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002049;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431285248ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002049;stats[0]++;stats[1]+=3;}
stats[2051]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,1024UL))return 2002050;
stats[2052]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545020062464ULL),((void*)545016272640ULL),((void*)545018792192ULL),((void*)548072603648ULL));
stats[2053]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545020063488ULL),((void*)545020062464ULL),((void*)545020068608ULL));
stats[2054]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545016270848ULL),((void*)545020063488ULL),((void*)545020062464ULL));
stats[2055]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002054;}
stats[2056]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002055;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431287296ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002055;stats[0]++;stats[1]+=3;}
stats[2057]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016271616ULL,6144UL))return 2002056;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017340672ULL),((void*)545016271616ULL),6144UL);
stats[2058]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020062720ULL),((void*)545017340672ULL),((void*)545020062464ULL),((void*)548072595456ULL));
stats[2059]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545020062464ULL),((void*)545020062720ULL));
stats[2060]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545018792192ULL),((void*)545020056320ULL),((void*)545020062720ULL),((void*)545020062464ULL),((void*)545018805248ULL),((void*)545018804992ULL));
stats[2061]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545020056320ULL),((void*)545018792192ULL));
stats[2062]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545020056576ULL),value0);
stats[2063]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545020056832ULL));
stats[2064]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020057088ULL),((void*)545018792192ULL),((void*)545020056320ULL),((void*)545018776064ULL));
stats[2065]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020057088ULL),((void*)545020056320ULL));
stats[2066]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002065;}
stats[2067]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002066;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431289344ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002066;stats[0]++;stats[1]+=3;}
stats[2068]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,8192UL))return 2002067;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),8192UL);
stats[2069]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545020057088ULL),((void*)545017341696ULL),((void*)545020056320ULL),((void*)548072562688ULL));
stats[2070]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545020056320ULL),((void*)545020057088ULL));
stats[2071]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547757862912ULL)(((void*)545018798336ULL),((void*)545020057088ULL),((void*)545020056320ULL),((void*)545018788352ULL),((void*)545930379264ULL),value0);
stats[2072]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545020057088ULL),((void*)545018798336ULL),((void*)545963409408ULL),((void*)545020056576ULL));
stats[2073]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545018798336ULL),((void*)545020057088ULL));
stats[2074]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016270848ULL),((void*)545018798336ULL),((void*)545018788352ULL));
stats[2075]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002074;}
stats[2076]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002075;}
{struct Submit submit={5,6000,0,3,0,0,18446743526431291392ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002075;stats[0]++;stats[1]+=3;}
stats[2077]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016273152ULL,6144UL))return 2002076;
stats[2078]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020057088ULL),((void*)545016273152ULL),((void*)545018788352ULL),((void*)548072554496ULL));
stats[2079]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545020056320ULL),((void*)545020057088ULL));
stats[2080]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545020063232ULL),((void*)545018792192ULL),((void*)545020057088ULL),((void*)545020056320ULL),((void*)545018782208ULL));
stats[2081]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545020069376ULL),((void*)545020063232ULL));
stats[2082]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020057088ULL),((void*)545020063232ULL),((void*)545020069376ULL),((void*)545018779136ULL));
stats[2083]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020057088ULL),((void*)545020069376ULL));
stats[2084]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002083;}
stats[2085]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002084;}
{struct Submit submit={5,6000,0,3,0,0,18446743525226184704ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002084;stats[0]++;stats[1]+=3;}
stats[2086]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,98304UL))return 2002085;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),98304UL);
stats[2087]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545018792192ULL),((void*)545017341696ULL),((void*)545020069376ULL),((void*)548074745856ULL));
stats[2088]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545018890496ULL),((void*)545018792192ULL));
stats[2089]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545018939648ULL),((void*)545018792192ULL));
stats[2090]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545018792192ULL),((void*)545018890496ULL),((void*)545018939648ULL),((void*)545020056832ULL));
stats[2091]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545018841344ULL),((void*)545018792192ULL));
stats[2092]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545018857728ULL),((void*)545018792192ULL));
stats[2093]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545018874112ULL),((void*)545018792192ULL));
stats[2094]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018792192ULL),((void*)545018841344ULL));
stats[2095]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018808576ULL),((void*)545018857728ULL));
stats[2096]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018824960ULL),((void*)545018874112ULL));
stats[2097]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545018792192ULL),((void*)545020069376ULL));
stats[2098]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016275200ULL),((void*)545018808576ULL),((void*)545018788352ULL));
stats[2099]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016279552ULL),((void*)545018824960ULL),((void*)545018788608ULL));
stats[2100]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002099;}
stats[2101]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002100;}
stats[2102]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002101;}
stats[2103]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002102;}
{struct Submit submit={5,6000,0,3,0,0,18446743525226186752ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002102;stats[0]++;stats[1]+=3;}
stats[2104]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016275200ULL)[r];unsigned b=((const unsigned*)545016275200ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002103;}
{struct Submit submit={5,6000,0,3,0,0,18446743525226188800ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002103;stats[0]++;stats[1]+=3;}
stats[2105]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016279552ULL)[r];unsigned b=((const unsigned*)545016279552ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002104;}
{struct Submit submit={5,6000,0,3,0,0,18446743525226190848ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002104;stats[0]++;stats[1]+=3;}
stats[2106]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016283904ULL,6144UL))return 2002105;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017339904ULL),((void*)545016283904ULL),6144UL);
stats[2107]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016290048ULL,6144UL))return 2002106;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017346048ULL),((void*)545016290048ULL),6144UL);
stats[2108]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016296192ULL,6144UL))return 2002107;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017352192ULL),((void*)545016296192ULL),6144UL);
stats[2109]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545017339904ULL),((void*)545020069376ULL),((void*)548072587264ULL));
stats[2110]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018776064ULL),((void*)545017346048ULL),((void*)545018788352ULL),((void*)548072579072ULL));
stats[2111]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018792192ULL),((void*)545017352192ULL),((void*)545018788608ULL),((void*)548072570880ULL));
stats[2112]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545020069376ULL),((void*)545020056320ULL),((void*)545018776064ULL),((void*)545018792192ULL));
stats[2113]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545018798336ULL),((void*)545020063232ULL),((void*)545020056320ULL),((void*)545018776064ULL),((void*)545018792192ULL),((void*)545020069376ULL),((void*)545018785280ULL));
stats[2114]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545018792192ULL),((void*)545018798336ULL));
stats[2115]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545018792192ULL),((void*)545018776064ULL));
stats[2116]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002115;}
stats[2117]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002116;}
{struct Submit submit={5,6000,0,3,0,0,18446743525226192896ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002116;stats[0]++;stats[1]+=3;}
stats[2118]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,1024UL))return 2002117;
stats[2119]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545018792192ULL),((void*)545016272640ULL),((void*)545018776064ULL),((void*)548072550400ULL));
stats[2120]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545018793216ULL),((void*)545018792192ULL),((void*)545020069632ULL));
stats[2121]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545016270848ULL),((void*)545018793216ULL),((void*)545018792192ULL));
stats[2122]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002121;}
stats[2123]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002122;}
{struct Submit submit={5,6000,0,3,0,0,18446743525226194944ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002122;stats[0]++;stats[1]+=3;}
stats[2124]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016271616ULL,6144UL))return 2002123;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017340672ULL),((void*)545016271616ULL),6144UL);
stats[2125]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018776064ULL),((void*)545017340672ULL),((void*)545018792192ULL),((void*)548072542208ULL));
stats[2126]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018792192ULL),((void*)545018776064ULL));
stats[2127]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545018782208ULL),((void*)545018798336ULL),((void*)545018776064ULL),((void*)545018792192ULL),((void*)545018789120ULL),((void*)545018788864ULL));
stats[2128]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018776064ULL),((void*)545018782208ULL));
stats[2129]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545018776320ULL),value0);
stats[2130]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545018776576ULL));
stats[2131]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056320ULL),((void*)545018782208ULL),((void*)545018776064ULL),((void*)545018759936ULL));
stats[2132]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545018776064ULL));
stats[2133]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002132;}
stats[2134]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002133;}
{struct Submit submit={5,6000,0,3,0,0,18446743525226196992ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002133;stats[0]++;stats[1]+=3;}
stats[2135]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,8192UL))return 2002134;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),8192UL);
stats[2136]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545020056320ULL),((void*)545017341696ULL),((void*)545018776064ULL),((void*)548072509440ULL));
stats[2137]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545018776064ULL),((void*)545020056320ULL));
stats[2138]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547757862912ULL)(((void*)545018788352ULL),((void*)545020056320ULL),((void*)545018776064ULL),((void*)545018772224ULL),((void*)545930379264ULL),value0);
stats[2139]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545020056320ULL),((void*)545018788352ULL),((void*)545963409408ULL),((void*)545018776320ULL));
stats[2140]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545018788352ULL),((void*)545020056320ULL));
stats[2141]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016270848ULL),((void*)545018788352ULL),((void*)545018772224ULL));
stats[2142]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002141;}
stats[2143]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002142;}
{struct Submit submit={5,6000,0,3,0,0,18446743525226199040ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002142;stats[0]++;stats[1]+=3;}
stats[2144]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016273152ULL,6144UL))return 2002143;
stats[2145]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545016273152ULL),((void*)545018772224ULL),((void*)548072501248ULL));
stats[2146]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018776064ULL),((void*)545020056320ULL));
stats[2147]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545020062464ULL),((void*)545018782208ULL),((void*)545020056320ULL),((void*)545018776064ULL),((void*)545018766080ULL));
stats[2148]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018772224ULL),((void*)545020062464ULL));
stats[2149]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056320ULL),((void*)545020062464ULL),((void*)545018772224ULL),((void*)545018763008ULL));
stats[2150]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545018776064ULL));
stats[2151]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002150;}
stats[2152]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002151;}
{struct Submit submit={5,6000,0,3,0,0,18446743525226201088ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002151;stats[0]++;stats[1]+=3;}
stats[2153]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,98304UL))return 2002152;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),98304UL);
stats[2154]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545018776832ULL),((void*)545017341696ULL),((void*)545018776064ULL),((void*)548074647552ULL));
stats[2155]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545018875136ULL),((void*)545018776832ULL));
stats[2156]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545018924288ULL),((void*)545018776832ULL));
stats[2157]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545018776832ULL),((void*)545018875136ULL),((void*)545018924288ULL),((void*)545018776576ULL));
stats[2158]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545018825984ULL),((void*)545018776832ULL));
stats[2159]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545018842368ULL),((void*)545018776832ULL));
stats[2160]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545018858752ULL),((void*)545018776832ULL));
stats[2161]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018776064ULL),((void*)545018825984ULL));
stats[2162]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018792448ULL),((void*)545018842368ULL));
stats[2163]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018808832ULL),((void*)545018858752ULL));
stats[2164]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545018776064ULL),((void*)545018772224ULL));
stats[2165]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016275200ULL),((void*)545018792448ULL),((void*)545018772480ULL));
stats[2166]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016279552ULL),((void*)545018808832ULL),((void*)545020068608ULL));
stats[2167]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002166;}
stats[2168]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002167;}
stats[2169]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002168;}
stats[2170]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002169;}
{struct Submit submit={5,6000,0,3,0,0,18446743525226203136ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002169;stats[0]++;stats[1]+=3;}
stats[2171]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016275200ULL)[r];unsigned b=((const unsigned*)545016275200ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002170;}
{struct Submit submit={5,6000,0,3,0,0,18446743525226205184ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002170;stats[0]++;stats[1]+=3;}
stats[2172]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016279552ULL)[r];unsigned b=((const unsigned*)545016279552ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002171;}
{struct Submit submit={5,6000,0,3,0,0,18446743525226207232ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002171;stats[0]++;stats[1]+=3;}
stats[2173]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016283904ULL,6144UL))return 2002172;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017339904ULL),((void*)545016283904ULL),6144UL);
stats[2174]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016290048ULL,6144UL))return 2002173;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017346048ULL),((void*)545016290048ULL),6144UL);
stats[2175]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016296192ULL,6144UL))return 2002174;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017352192ULL),((void*)545016296192ULL),6144UL);
stats[2176]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545017339904ULL),((void*)545018772224ULL),((void*)548072534016ULL));
stats[2177]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018759936ULL),((void*)545017346048ULL),((void*)545018772480ULL),((void*)548072525824ULL));
stats[2178]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018776064ULL),((void*)545017352192ULL),((void*)545020068608ULL),((void*)548072517632ULL));
stats[2179]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545018772224ULL),((void*)545020056320ULL),((void*)545018759936ULL),((void*)545018776064ULL));
stats[2180]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545018782208ULL),((void*)545020062464ULL),((void*)545020056320ULL),((void*)545018759936ULL),((void*)545018776064ULL),((void*)545018772224ULL),((void*)545018769152ULL));
stats[2181]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545018776064ULL),((void*)545018782208ULL));
stats[2182]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545018776064ULL),((void*)545018759936ULL));
stats[2183]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002182;}
stats[2184]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002183;}
{struct Submit submit={5,6000,0,3,0,0,18446743525226209280ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002183;stats[0]++;stats[1]+=3;}
stats[2185]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,1024UL))return 2002184;
stats[2186]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545018776064ULL),((void*)545016272640ULL),((void*)545018759936ULL),((void*)548072497152ULL));
stats[2187]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545018777088ULL),((void*)545018776064ULL),((void*)545020070656ULL));
stats[2188]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545016270848ULL),((void*)545018777088ULL),((void*)545018776064ULL));
stats[2189]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002188;}
stats[2190]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002189;}
{struct Submit submit={5,6000,0,3,0,0,18446743525226211328ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002189;stats[0]++;stats[1]+=3;}
stats[2191]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016271616ULL,6144UL))return 2002190;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017340672ULL),((void*)545016271616ULL),6144UL);
stats[2192]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018759936ULL),((void*)545017340672ULL),((void*)545018776064ULL),((void*)548072488960ULL));
stats[2193]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018776064ULL),((void*)545018759936ULL));
stats[2194]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545018766080ULL),((void*)545018782208ULL),((void*)545018759936ULL),((void*)545018776064ULL),((void*)545018772992ULL),((void*)545018772736ULL));
stats[2195]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018759936ULL),((void*)545018766080ULL));
stats[2196]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545018760192ULL),value0);
stats[2197]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545018760448ULL));
stats[2198]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056320ULL),((void*)545018766080ULL),((void*)545018759936ULL),((void*)545018743296ULL));
stats[2199]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545018759936ULL));
stats[2200]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002199;}
stats[2201]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002200;}
{struct Submit submit={5,6000,0,3,0,0,18446743525226213376ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002200;stats[0]++;stats[1]+=3;}
stats[2202]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,16384UL))return 2002201;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),16384UL);
stats[2203]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547578646528ULL)(((void*)545018772224ULL),((void*)545017341696ULL),((void*)545018759936ULL),((void*)548072435712ULL));
stats[2204]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547578642432ULL)(((void*)545018759936ULL),((void*)545018772224ULL));
stats[2205]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547578638336ULL)(((void*)545018788608ULL),((void*)545018772224ULL),((void*)545018759936ULL),((void*)545018755584ULL),((void*)545546043392ULL),value0);
stats[2206]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547788783616ULL)(((void*)545018772224ULL),((void*)545018788608ULL),((void*)545962360832ULL),((void*)545018760192ULL));
stats[2207]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018788608ULL),((void*)545018772224ULL));
stats[2208]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545018788608ULL),((void*)545018759936ULL));
stats[2209]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002208;}
stats[2210]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002209;}
{struct Submit submit={5,6000,0,3,0,0,18446743525226215424ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002209;stats[0]++;stats[1]+=3;}
stats[2211]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016275200ULL,6144UL))return 2002210;
stats[2212]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545016275200ULL),((void*)545018759936ULL),((void*)548072427520ULL));
stats[2213]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018759936ULL),((void*)545020056320ULL));
stats[2214]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545020062464ULL),((void*)545018766080ULL),((void*)545020056320ULL),((void*)545018759936ULL),((void*)545018749440ULL));
stats[2215]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018759936ULL),((void*)545020062464ULL));
stats[2216]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056320ULL),((void*)545020062464ULL),((void*)545018759936ULL),((void*)545018746368ULL));
stats[2217]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545018759936ULL));
stats[2218]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002217;}
stats[2219]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002218;}
{struct Submit submit={5,6000,0,3,0,0,18446743527036059648ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002218;stats[0]++;stats[1]+=3;}
stats[2220]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,98304UL))return 2002219;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),98304UL);
stats[2221]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545018760704ULL),((void*)545017341696ULL),((void*)545018759936ULL),((void*)548074549248ULL));
stats[2222]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545018859008ULL),((void*)545018760704ULL));
stats[2223]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545018908160ULL),((void*)545018760704ULL));
stats[2224]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545018957312ULL),((void*)545018859008ULL),((void*)545018908160ULL),((void*)545018760448ULL));
stats[2225]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545018759936ULL),((void*)545018957312ULL));
stats[2226]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545018776320ULL),((void*)545018957312ULL));
stats[2227]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545018792704ULL),((void*)545018957312ULL));
stats[2228]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018809088ULL),((void*)545018759936ULL));
stats[2229]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018759936ULL),((void*)545018776320ULL));
stats[2230]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018776320ULL),((void*)545018792704ULL));
stats[2231]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545018809088ULL),((void*)545018755584ULL));
stats[2232]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016275200ULL),((void*)545018759936ULL),((void*)545018755840ULL));
stats[2233]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016279552ULL),((void*)545018776320ULL),((void*)545018756096ULL));
stats[2234]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002233;}
stats[2235]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002234;}
stats[2236]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002235;}
stats[2237]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002236;}
{struct Submit submit={5,6000,0,3,0,0,18446743527036061696ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002236;stats[0]++;stats[1]+=3;}
stats[2238]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016275200ULL)[r];unsigned b=((const unsigned*)545016275200ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002237;}
{struct Submit submit={5,6000,0,3,0,0,18446743527036063744ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002237;stats[0]++;stats[1]+=3;}
stats[2239]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016279552ULL)[r];unsigned b=((const unsigned*)545016279552ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002238;}
{struct Submit submit={5,6000,0,3,0,0,18446743527036065792ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002238;stats[0]++;stats[1]+=3;}
stats[2240]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016283904ULL,6144UL))return 2002239;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017339904ULL),((void*)545016283904ULL),6144UL);
stats[2241]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016290048ULL,6144UL))return 2002240;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017346048ULL),((void*)545016290048ULL),6144UL);
stats[2242]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016296192ULL,6144UL))return 2002241;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017352192ULL),((void*)545016296192ULL),6144UL);
stats[2243]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545017339904ULL),((void*)545018755584ULL),((void*)548072480768ULL));
stats[2244]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018743296ULL),((void*)545017346048ULL),((void*)545018755840ULL),((void*)548072472576ULL));
stats[2245]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018759936ULL),((void*)545017352192ULL),((void*)545018756096ULL),((void*)548072452096ULL));
stats[2246]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545018755584ULL),((void*)545020056320ULL),((void*)545018743296ULL),((void*)545018759936ULL));
stats[2247]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545018766080ULL),((void*)545020062464ULL),((void*)545020056320ULL),((void*)545018743296ULL),((void*)545018759936ULL),((void*)545018755584ULL),((void*)545018752512ULL));
stats[2248]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545018759936ULL),((void*)545018766080ULL));
stats[2249]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545018759936ULL),((void*)545018743296ULL));
stats[2250]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002249;}
stats[2251]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002250;}
{struct Submit submit={5,6000,0,3,0,0,18446743527036067840ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002250;stats[0]++;stats[1]+=3;}
stats[2252]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,1024UL))return 2002251;
stats[2253]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545018759936ULL),((void*)545016272640ULL),((void*)545018743296ULL),((void*)548072468480ULL));
stats[2254]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545018760960ULL),((void*)545018759936ULL),((void*)545020071680ULL));
stats[2255]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545016270848ULL),((void*)545018760960ULL),((void*)545018759936ULL));
stats[2256]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002255;}
stats[2257]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002256;}
{struct Submit submit={5,6000,0,3,0,0,18446743527036069888ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002256;stats[0]++;stats[1]+=3;}
stats[2258]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016271616ULL,6144UL))return 2002257;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017340672ULL),((void*)545016271616ULL),6144UL);
stats[2259]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018743296ULL),((void*)545017340672ULL),((void*)545018759936ULL),((void*)548072419328ULL));
stats[2260]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018759936ULL),((void*)545018743296ULL));
stats[2261]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545018749440ULL),((void*)545018766080ULL),((void*)545018743296ULL),((void*)545018759936ULL),((void*)545018756864ULL),((void*)545018756608ULL));
stats[2262]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018743296ULL),((void*)545018749440ULL));
stats[2263]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545018743552ULL),value0);
stats[2264]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545018743808ULL));
stats[2265]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056320ULL),((void*)545018749440ULL),((void*)545018743296ULL),((void*)545018727168ULL));
stats[2266]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545018743296ULL));
stats[2267]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002266;}
stats[2268]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002267;}
{struct Submit submit={5,6000,0,3,0,0,18446743527036071936ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002267;stats[0]++;stats[1]+=3;}
stats[2269]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,8192UL))return 2002268;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),8192UL);
stats[2270]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545020056320ULL),((void*)545017341696ULL),((void*)545018743296ULL),((void*)548072386560ULL));
stats[2271]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545018743296ULL),((void*)545020056320ULL));
stats[2272]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547757862912ULL)(((void*)545020064512ULL),((void*)545020056320ULL),((void*)545018743296ULL),((void*)545018739456ULL),((void*)545930379264ULL),value0);
stats[2273]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545020056320ULL),((void*)545020064512ULL),((void*)545963409408ULL),((void*)545018743552ULL));
stats[2274]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545020064512ULL),((void*)545020056320ULL));
stats[2275]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016270848ULL),((void*)545020064512ULL),((void*)545018739456ULL));
stats[2276]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002275;}
stats[2277]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002276;}
{struct Submit submit={5,6000,0,3,0,0,18446743527036073984ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002276;stats[0]++;stats[1]+=3;}
stats[2278]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016273152ULL,6144UL))return 2002277;
stats[2279]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545016273152ULL),((void*)545018739456ULL),((void*)548072378368ULL));
stats[2280]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018743296ULL),((void*)545020056320ULL));
stats[2281]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545020062464ULL),((void*)545018749440ULL),((void*)545020056320ULL),((void*)545018743296ULL),((void*)545018733312ULL));
stats[2282]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018739456ULL),((void*)545020062464ULL));
stats[2283]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056320ULL),((void*)545020062464ULL),((void*)545018739456ULL),((void*)545018730240ULL));
stats[2284]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545018743296ULL));
stats[2285]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002284;}
stats[2286]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002285;}
{struct Submit submit={5,6000,0,3,0,0,18446743527036076032ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002285;stats[0]++;stats[1]+=3;}
stats[2287]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,98304UL))return 2002286;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),98304UL);
stats[2288]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545018408960ULL),((void*)545017341696ULL),((void*)545018743296ULL),((void*)548074450944ULL));
stats[2289]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545018507264ULL),((void*)545018408960ULL));
stats[2290]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545018556416ULL),((void*)545018408960ULL));
stats[2291]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545018605568ULL),((void*)545018507264ULL),((void*)545018556416ULL),((void*)545018743808ULL));
stats[2292]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545018408960ULL),((void*)545018605568ULL));
stats[2293]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545018425344ULL),((void*)545018605568ULL));
stats[2294]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545018441728ULL),((void*)545018605568ULL));
stats[2295]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018458112ULL),((void*)545018408960ULL));
stats[2296]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018408960ULL),((void*)545018425344ULL));
stats[2297]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018425344ULL),((void*)545018441728ULL));
stats[2298]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545018458112ULL),((void*)545018739456ULL));
stats[2299]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016275200ULL),((void*)545018408960ULL),((void*)545018739712ULL));
stats[2300]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016279552ULL),((void*)545018425344ULL),((void*)545020068608ULL));
stats[2301]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002300;}
stats[2302]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002301;}
stats[2303]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002302;}
stats[2304]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002303;}
{struct Submit submit={5,6000,0,3,0,0,18446743527036078080ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002303;stats[0]++;stats[1]+=3;}
stats[2305]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016275200ULL)[r];unsigned b=((const unsigned*)545016275200ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002304;}
{struct Submit submit={5,6000,0,3,0,0,18446743527036080128ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002304;stats[0]++;stats[1]+=3;}
stats[2306]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016279552ULL)[r];unsigned b=((const unsigned*)545016279552ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002305;}
{struct Submit submit={5,6000,0,3,0,0,18446743527036082176ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002305;stats[0]++;stats[1]+=3;}
stats[2307]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016283904ULL,6144UL))return 2002306;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017339904ULL),((void*)545016283904ULL),6144UL);
stats[2308]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016290048ULL,6144UL))return 2002307;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017346048ULL),((void*)545016290048ULL),6144UL);
stats[2309]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016296192ULL,6144UL))return 2002308;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017352192ULL),((void*)545016296192ULL),6144UL);
stats[2310]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545017339904ULL),((void*)545018739456ULL),((void*)548072411136ULL));
stats[2311]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018727168ULL),((void*)545017346048ULL),((void*)545018739712ULL),((void*)548072402944ULL));
stats[2312]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018408960ULL),((void*)545017352192ULL),((void*)545020068608ULL),((void*)548072394752ULL));
stats[2313]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545018739456ULL),((void*)545020056320ULL),((void*)545018727168ULL),((void*)545018408960ULL));
stats[2314]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545018415104ULL),((void*)545020062464ULL),((void*)545020056320ULL),((void*)545018727168ULL),((void*)545018408960ULL),((void*)545018739456ULL),((void*)545018736384ULL));
stats[2315]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545018408960ULL),((void*)545018415104ULL));
stats[2316]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545018408960ULL),((void*)545018727168ULL));
stats[2317]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002316;}
stats[2318]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002317;}
{struct Submit submit={5,6000,0,3,0,0,18446743527036084224ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002317;stats[0]++;stats[1]+=3;}
stats[2319]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,1024UL))return 2002318;
stats[2320]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545018408960ULL),((void*)545016272640ULL),((void*)545018727168ULL),((void*)548072374272ULL));
stats[2321]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545018409984ULL),((void*)545018408960ULL),((void*)545020072704ULL));
stats[2322]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545016270848ULL),((void*)545018409984ULL),((void*)545018408960ULL));
stats[2323]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002322;}
stats[2324]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002323;}
{struct Submit submit={5,6000,0,3,0,0,18446743527036086272ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002323;stats[0]++;stats[1]+=3;}
stats[2325]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016271616ULL,6144UL))return 2002324;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017340672ULL),((void*)545016271616ULL),6144UL);
stats[2326]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018727168ULL),((void*)545017340672ULL),((void*)545018408960ULL),((void*)548072366080ULL));
stats[2327]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018408960ULL),((void*)545018727168ULL));
stats[2328]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545018733312ULL),((void*)545018415104ULL),((void*)545018727168ULL),((void*)545018408960ULL),((void*)545018740224ULL),((void*)545018739968ULL));
stats[2329]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018727168ULL),((void*)545018733312ULL));
stats[2330]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545018727424ULL),value0);
stats[2331]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545018727680ULL));
stats[2332]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056320ULL),((void*)545018733312ULL),((void*)545018727168ULL),((void*)545018711040ULL));
stats[2333]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545018727168ULL));
stats[2334]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002333;}
stats[2335]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002334;}
{struct Submit submit={5,6000,0,3,0,0,18446743527036088320ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002334;stats[0]++;stats[1]+=3;}
stats[2336]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,8192UL))return 2002335;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),8192UL);
stats[2337]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545020056320ULL),((void*)545017341696ULL),((void*)545018727168ULL),((void*)548072333312ULL));
stats[2338]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545018727168ULL),((void*)545020056320ULL));
stats[2339]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547757862912ULL)(((void*)545020064512ULL),((void*)545020056320ULL),((void*)545018727168ULL),((void*)545018723328ULL),((void*)545930379264ULL),value0);
stats[2340]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545020056320ULL),((void*)545020064512ULL),((void*)545963409408ULL),((void*)545018727424ULL));
stats[2341]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545020064512ULL),((void*)545020056320ULL));
stats[2342]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016270848ULL),((void*)545020064512ULL),((void*)545018723328ULL));
stats[2343]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002342;}
stats[2344]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002343;}
{struct Submit submit={5,6000,0,3,0,0,18446743527036090368ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002343;stats[0]++;stats[1]+=3;}
stats[2345]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016273152ULL,6144UL))return 2002344;
stats[2346]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545016273152ULL),((void*)545018723328ULL),((void*)548072325120ULL));
stats[2347]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018727168ULL),((void*)545020056320ULL));
stats[2348]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545020062464ULL),((void*)545018733312ULL),((void*)545020056320ULL),((void*)545018727168ULL),((void*)545018717184ULL));
stats[2349]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018723328ULL),((void*)545020062464ULL));
stats[2350]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056320ULL),((void*)545020062464ULL),((void*)545018723328ULL),((void*)545018714112ULL));
stats[2351]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545018727168ULL));
stats[2352]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002351;}
stats[2353]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002352;}
{struct Submit submit={5,6000,0,3,0,0,18446743524738072576ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002352;stats[0]++;stats[1]+=3;}
stats[2354]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,98304UL))return 2002353;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),98304UL);
stats[2355]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545018408960ULL),((void*)545017341696ULL),((void*)545018727168ULL),((void*)548074352640ULL));
stats[2356]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545018507264ULL),((void*)545018408960ULL));
stats[2357]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545018556416ULL),((void*)545018408960ULL));
stats[2358]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545018605568ULL),((void*)545018507264ULL),((void*)545018556416ULL),((void*)545018727680ULL));
stats[2359]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545018408960ULL),((void*)545018605568ULL));
stats[2360]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545018425344ULL),((void*)545018605568ULL));
stats[2361]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545018441728ULL),((void*)545018605568ULL));
stats[2362]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018458112ULL),((void*)545018408960ULL));
stats[2363]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018408960ULL),((void*)545018425344ULL));
stats[2364]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018425344ULL),((void*)545018441728ULL));
stats[2365]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545018458112ULL),((void*)545018723328ULL));
stats[2366]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016275200ULL),((void*)545018408960ULL),((void*)545018723584ULL));
stats[2367]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016279552ULL),((void*)545018425344ULL),((void*)545020068608ULL));
stats[2368]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002367;}
stats[2369]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002368;}
stats[2370]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002369;}
stats[2371]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002370;}
{struct Submit submit={5,6000,0,3,0,0,18446743524738074624ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002370;stats[0]++;stats[1]+=3;}
stats[2372]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016275200ULL)[r];unsigned b=((const unsigned*)545016275200ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002371;}
{struct Submit submit={5,6000,0,3,0,0,18446743524738076672ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002371;stats[0]++;stats[1]+=3;}
stats[2373]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016279552ULL)[r];unsigned b=((const unsigned*)545016279552ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002372;}
{struct Submit submit={5,6000,0,3,0,0,18446743524738078720ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002372;stats[0]++;stats[1]+=3;}
stats[2374]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016283904ULL,6144UL))return 2002373;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017339904ULL),((void*)545016283904ULL),6144UL);
stats[2375]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016290048ULL,6144UL))return 2002374;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017346048ULL),((void*)545016290048ULL),6144UL);
stats[2376]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016296192ULL,6144UL))return 2002375;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017352192ULL),((void*)545016296192ULL),6144UL);
stats[2377]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545017339904ULL),((void*)545018723328ULL),((void*)548072357888ULL));
stats[2378]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018711040ULL),((void*)545017346048ULL),((void*)545018723584ULL),((void*)548072349696ULL));
stats[2379]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018408960ULL),((void*)545017352192ULL),((void*)545020068608ULL),((void*)548072341504ULL));
stats[2380]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545018723328ULL),((void*)545020056320ULL),((void*)545018711040ULL),((void*)545018408960ULL));
stats[2381]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545018415104ULL),((void*)545020062464ULL),((void*)545020056320ULL),((void*)545018711040ULL),((void*)545018408960ULL),((void*)545018723328ULL),((void*)545018720256ULL));
stats[2382]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545018408960ULL),((void*)545018415104ULL));
stats[2383]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545018408960ULL),((void*)545018711040ULL));
stats[2384]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002383;}
stats[2385]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002384;}
{struct Submit submit={5,6000,0,3,0,0,18446743524738080768ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002384;stats[0]++;stats[1]+=3;}
stats[2386]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,1024UL))return 2002385;
stats[2387]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545018408960ULL),((void*)545016272640ULL),((void*)545018711040ULL),((void*)548072321024ULL));
stats[2388]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545018409984ULL),((void*)545018408960ULL),((void*)545020073728ULL));
stats[2389]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545016270848ULL),((void*)545018409984ULL),((void*)545018408960ULL));
stats[2390]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002389;}
stats[2391]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002390;}
{struct Submit submit={5,6000,0,3,0,0,18446743524738082816ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002390;stats[0]++;stats[1]+=3;}
stats[2392]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016271616ULL,6144UL))return 2002391;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017340672ULL),((void*)545016271616ULL),6144UL);
stats[2393]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018711040ULL),((void*)545017340672ULL),((void*)545018408960ULL),((void*)548072312832ULL));
stats[2394]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018408960ULL),((void*)545018711040ULL));
stats[2395]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545018717184ULL),((void*)545018415104ULL),((void*)545018711040ULL),((void*)545018408960ULL),((void*)545018724096ULL),((void*)545018723840ULL));
stats[2396]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018711040ULL),((void*)545018717184ULL));
stats[2397]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545018711296ULL),value0);
stats[2398]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545018711552ULL));
stats[2399]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056320ULL),((void*)545018717184ULL),((void*)545018711040ULL),((void*)545018694912ULL));
stats[2400]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545018711040ULL));
stats[2401]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002400;}
stats[2402]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002401;}
{struct Submit submit={5,6000,0,3,0,0,18446743524738084864ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002401;stats[0]++;stats[1]+=3;}
stats[2403]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,8192UL))return 2002402;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),8192UL);
stats[2404]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545020056320ULL),((void*)545017341696ULL),((void*)545018711040ULL),((void*)548072280064ULL));
stats[2405]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545018711040ULL),((void*)545020056320ULL));
stats[2406]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547757862912ULL)(((void*)545020064512ULL),((void*)545020056320ULL),((void*)545018711040ULL),((void*)545018707200ULL),((void*)545930379264ULL),value0);
stats[2407]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545020056320ULL),((void*)545020064512ULL),((void*)545963409408ULL),((void*)545018711296ULL));
stats[2408]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545020064512ULL),((void*)545020056320ULL));
stats[2409]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016270848ULL),((void*)545020064512ULL),((void*)545018707200ULL));
stats[2410]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002409;}
stats[2411]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002410;}
{struct Submit submit={5,6000,0,3,0,0,18446743524738086912ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002410;stats[0]++;stats[1]+=3;}
stats[2412]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016273152ULL,6144UL))return 2002411;
stats[2413]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545016273152ULL),((void*)545018707200ULL),((void*)548072271872ULL));
stats[2414]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018711040ULL),((void*)545020056320ULL));
stats[2415]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545020062464ULL),((void*)545018717184ULL),((void*)545020056320ULL),((void*)545018711040ULL),((void*)545018701056ULL));
stats[2416]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018707200ULL),((void*)545020062464ULL));
stats[2417]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020068608ULL),((void*)545020062464ULL),((void*)545018707200ULL),((void*)545018697984ULL));
stats[2418]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020068608ULL),((void*)545018711040ULL));
stats[2419]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002418;}
stats[2420]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002419;}
{struct Submit submit={5,6000,0,3,0,0,18446743524738088960ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002419;stats[0]++;stats[1]+=3;}
stats[2421]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,98304UL))return 2002420;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),98304UL);
stats[2422]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545018408960ULL),((void*)545017341696ULL),((void*)545018711040ULL),((void*)548074254336ULL));
stats[2423]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545018507264ULL),((void*)545018408960ULL));
stats[2424]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545018556416ULL),((void*)545018408960ULL));
stats[2425]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545018605568ULL),((void*)545018507264ULL),((void*)545018556416ULL),((void*)545018711552ULL));
stats[2426]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545018408960ULL),((void*)545018605568ULL));
stats[2427]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545018425344ULL),((void*)545018605568ULL));
stats[2428]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545018441728ULL),((void*)545018605568ULL));
stats[2429]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018458112ULL),((void*)545018408960ULL));
stats[2430]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018408960ULL),((void*)545018425344ULL));
stats[2431]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018425344ULL),((void*)545018441728ULL));
stats[2432]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545018458112ULL),((void*)545018707200ULL));
stats[2433]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016275200ULL),((void*)545018408960ULL),((void*)545018707456ULL));
stats[2434]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016279552ULL),((void*)545018425344ULL),((void*)545020056320ULL));
stats[2435]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002434;}
stats[2436]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002435;}
stats[2437]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002436;}
stats[2438]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002437;}
{struct Submit submit={5,6000,0,3,0,0,18446743524738091008ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002437;stats[0]++;stats[1]+=3;}
stats[2439]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016275200ULL)[r];unsigned b=((const unsigned*)545016275200ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002438;}
{struct Submit submit={5,6000,0,3,0,0,18446743524738093056ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002438;stats[0]++;stats[1]+=3;}
stats[2440]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016279552ULL)[r];unsigned b=((const unsigned*)545016279552ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002439;}
{struct Submit submit={5,6000,0,3,0,0,18446743524738095104ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002439;stats[0]++;stats[1]+=3;}
stats[2441]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016283904ULL,6144UL))return 2002440;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017339904ULL),((void*)545016283904ULL),6144UL);
stats[2442]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016290048ULL,6144UL))return 2002441;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017346048ULL),((void*)545016290048ULL),6144UL);
stats[2443]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016296192ULL,6144UL))return 2002442;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017352192ULL),((void*)545016296192ULL),6144UL);
stats[2444]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020068608ULL),((void*)545017339904ULL),((void*)545018707200ULL),((void*)548072304640ULL));
stats[2445]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018694912ULL),((void*)545017346048ULL),((void*)545018707456ULL),((void*)548072296448ULL));
stats[2446]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018408960ULL),((void*)545017352192ULL),((void*)545020056320ULL),((void*)548072288256ULL));
stats[2447]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545018707200ULL),((void*)545020068608ULL),((void*)545018694912ULL),((void*)545018408960ULL));
stats[2448]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545020056320ULL),((void*)545020062464ULL),((void*)545020068608ULL),((void*)545018694912ULL),((void*)545018408960ULL),((void*)545018707200ULL),((void*)545018704128ULL));
stats[2449]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545020062464ULL),((void*)545020056320ULL));
stats[2450]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020062464ULL),((void*)545020068608ULL));
stats[2451]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002450;}
stats[2452]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002451;}
{struct Submit submit={5,6000,0,3,0,0,18446743524738097152ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002451;stats[0]++;stats[1]+=3;}
stats[2453]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,1024UL))return 2002452;
stats[2454]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545020068864ULL),((void*)545016272640ULL),((void*)545020068608ULL),((void*)548072267776ULL));
stats[2455]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545020069888ULL),((void*)545020068864ULL),((void*)545020074752ULL));
stats[2456]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545016270848ULL),((void*)545020069888ULL),((void*)545020070912ULL));
stats[2457]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002456;}
stats[2458]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002457;}
{struct Submit submit={5,6000,0,3,0,0,18446743524738099200ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002457;stats[0]++;stats[1]+=3;}
stats[2459]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016271616ULL,6144UL))return 2002458;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017340672ULL),((void*)545016271616ULL),6144UL);
stats[2460]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020062464ULL),((void*)545017340672ULL),((void*)545020070912ULL),((void*)548072259584ULL));
stats[2461]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545020068608ULL),((void*)545020062464ULL));
stats[2462]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545020068864ULL),((void*)545020056320ULL),((void*)545020062464ULL),((void*)545020068608ULL),((void*)545018707968ULL),((void*)545018707712ULL));
stats[2463]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545020075008ULL),((void*)545020068864ULL));
stats[2464]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545020075264ULL),value0);
stats[2465]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545020075520ULL));
stats[2466]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056320ULL),((void*)545020068864ULL),((void*)545020075008ULL),((void*)545018678784ULL));
stats[2467]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545020075008ULL));
stats[2468]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002467;}
stats[2469]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002468;}
{struct Submit submit={5,6000,0,3,0,0,18446743524738101248ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002468;stats[0]++;stats[1]+=3;}
stats[2470]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,8192UL))return 2002469;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),8192UL);
stats[2471]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757871104ULL)(((void*)545020056320ULL),((void*)545017341696ULL),((void*)545020075008ULL),((void*)548072226816ULL));
stats[2472]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757867008ULL)(((void*)545020075008ULL),((void*)545020056320ULL));
stats[2473]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547757862912ULL)(((void*)545018408960ULL),((void*)545020056320ULL),((void*)545020075008ULL),((void*)545018691072ULL),((void*)545930379264ULL),value0);
stats[2474]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789119488ULL)(((void*)545020056320ULL),((void*)545018408960ULL),((void*)545963409408ULL),((void*)545020075264ULL));
stats[2475]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789115392ULL)(((void*)545018408960ULL),((void*)545020056320ULL));
stats[2476]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789111296ULL)(((void*)545016270848ULL),((void*)545018408960ULL),((void*)545018691072ULL));
stats[2477]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,2112ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002476;}
stats[2478]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002477;}
{struct Submit submit={5,6000,0,3,0,0,18446743524738103296ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002477;stats[0]++;stats[1]+=3;}
stats[2479]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016273152ULL,6144UL))return 2002478;
stats[2480]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545016273152ULL),((void*)545018691072ULL),((void*)548072218624ULL));
stats[2481]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545020075008ULL),((void*)545020056320ULL));
stats[2482]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545020062464ULL),((void*)545020068864ULL),((void*)545020056320ULL),((void*)545020075008ULL),((void*)545018684928ULL));
stats[2483]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018691072ULL),((void*)545020062464ULL));
stats[2484]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056320ULL),((void*)545020062464ULL),((void*)545018691072ULL),((void*)545018681856ULL));
stats[2485]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545018691072ULL));
stats[2486]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002485;}
stats[2487]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002486;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663159808ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002486;stats[0]++;stats[1]+=3;}
stats[2488]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,98304UL))return 2002487;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),98304UL);
stats[2489]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545018408960ULL),((void*)545017341696ULL),((void*)545018691072ULL),((void*)548074156032ULL));
stats[2490]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545018507264ULL),((void*)545018408960ULL));
stats[2491]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545018556416ULL),((void*)545018408960ULL));
stats[2492]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545018605568ULL),((void*)545018507264ULL),((void*)545018556416ULL),((void*)545020075520ULL));
stats[2493]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545018408960ULL),((void*)545018605568ULL));
stats[2494]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545018425344ULL),((void*)545018605568ULL));
stats[2495]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545018441728ULL),((void*)545018605568ULL));
stats[2496]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018458112ULL),((void*)545018408960ULL));
stats[2497]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018408960ULL),((void*)545018425344ULL));
stats[2498]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018425344ULL),((void*)545018441728ULL));
stats[2499]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545018458112ULL),((void*)545018691072ULL));
stats[2500]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016275200ULL),((void*)545018408960ULL),((void*)545018691328ULL));
stats[2501]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016279552ULL),((void*)545018425344ULL),((void*)545020056320ULL));
stats[2502]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002501;}
stats[2503]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002502;}
stats[2504]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002503;}
stats[2505]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002504;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663161856ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002504;stats[0]++;stats[1]+=3;}
stats[2506]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016275200ULL)[r];unsigned b=((const unsigned*)545016275200ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002505;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663163904ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002505;stats[0]++;stats[1]+=3;}
stats[2507]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016279552ULL)[r];unsigned b=((const unsigned*)545016279552ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002506;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663165952ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002506;stats[0]++;stats[1]+=3;}
stats[2508]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016283904ULL,6144UL))return 2002507;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017339904ULL),((void*)545016283904ULL),6144UL);
stats[2509]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016290048ULL,6144UL))return 2002508;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017346048ULL),((void*)545016290048ULL),6144UL);
stats[2510]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016296192ULL,6144UL))return 2002509;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017352192ULL),((void*)545016296192ULL),6144UL);
stats[2511]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020068608ULL),((void*)545017339904ULL),((void*)545018691072ULL),((void*)548072251392ULL));
stats[2512]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018678784ULL),((void*)545017346048ULL),((void*)545018691328ULL),((void*)548072243200ULL));
stats[2513]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018408960ULL),((void*)545017352192ULL),((void*)545020056320ULL),((void*)548072235008ULL));
stats[2514]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545018691072ULL),((void*)545020068608ULL),((void*)545018678784ULL),((void*)545018408960ULL));
stats[2515]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545020056320ULL),((void*)545020062464ULL),((void*)545020068608ULL),((void*)545018678784ULL),((void*)545018408960ULL),((void*)545018691072ULL),((void*)545018688000ULL));
stats[2516]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545018678784ULL),((void*)545020056320ULL));
stats[2517]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545018678784ULL),((void*)545018684928ULL));
stats[2518]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002517;}
stats[2519]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002518;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663168000ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002518;stats[0]++;stats[1]+=3;}
stats[2520]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,1024UL))return 2002519;
stats[2521]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545018678784ULL),((void*)545016272640ULL),((void*)545018684928ULL),((void*)548072214528ULL));
stats[2522]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545018679808ULL),((void*)545018678784ULL),((void*)545020075776ULL));
stats[2523]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545016270848ULL),((void*)545018679808ULL),((void*)545018678784ULL));
stats[2524]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002523;}
stats[2525]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002524;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663170048ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002524;stats[0]++;stats[1]+=3;}
stats[2526]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016271616ULL,6144UL))return 2002525;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017340672ULL),((void*)545016271616ULL),6144UL);
stats[2527]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018679040ULL),((void*)545017340672ULL),((void*)545018678784ULL),((void*)548072206336ULL));
stats[2528]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018678784ULL),((void*)545018679040ULL));
stats[2529]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545018685184ULL),((void*)545020056320ULL),((void*)545018679040ULL),((void*)545018678784ULL),((void*)545018691840ULL),((void*)545018691584ULL));
stats[2530]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018678784ULL),((void*)545018685184ULL));
stats[2531]=now()-begin;}
{U64 begin=now();
((void(*)(void*,long long))548055171072ULL)(((void*)545018679040ULL),value0);
stats[2532]=now()-begin;}
{U64 begin=now();
((void(*)(void*))548065390592ULL)(((void*)545018679296ULL));
stats[2533]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056320ULL),((void*)545018685184ULL),((void*)545018678784ULL),((void*)545018662144ULL));
stats[2534]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545018678784ULL));
stats[2535]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002534;}
stats[2536]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002535;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663172096ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002535;stats[0]++;stats[1]+=3;}
stats[2537]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,16384UL))return 2002536;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),16384UL);
stats[2538]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547578646528ULL)(((void*)545020056320ULL),((void*)545017341696ULL),((void*)545018678784ULL),((void*)548072165376ULL));
stats[2539]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547578642432ULL)(((void*)545018678784ULL),((void*)545020056320ULL));
stats[2540]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,long long))547578638336ULL)(((void*)545018408960ULL),((void*)545020056320ULL),((void*)545018678784ULL),((void*)545018674432ULL),((void*)545546043392ULL),value0);
stats[2541]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547788783616ULL)(((void*)545020056320ULL),((void*)545018408960ULL),((void*)545962360832ULL),((void*)545018679040ULL));
stats[2542]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018408960ULL),((void*)545020056320ULL));
stats[2543]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545018408960ULL),((void*)545018678784ULL));
stats[2544]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002543;}
stats[2545]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002544;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663174144ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002544;stats[0]++;stats[1]+=3;}
stats[2546]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016275200ULL,6144UL))return 2002545;
stats[2547]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545016275200ULL),((void*)545018678784ULL),((void*)548072157184ULL));
stats[2548]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018678784ULL),((void*)545020056320ULL));
stats[2549]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))547789094912ULL)(((void*)545020062464ULL),((void*)545018685184ULL),((void*)545020056320ULL),((void*)545018678784ULL),((void*)545018668288ULL));
stats[2550]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018678784ULL),((void*)545020062464ULL));
stats[2551]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547790729216ULL)(((void*)545020056320ULL),((void*)545020062464ULL),((void*)545018678784ULL),((void*)545018665216ULL));
stats[2552]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545020056320ULL),((void*)545018678784ULL));
stats[2553]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002552;}
stats[2554]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002553;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663176192ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002553;stats[0]++;stats[1]+=3;}
stats[2555]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,98304UL))return 2002554;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017341696ULL),((void*)545016272640ULL),98304UL);
stats[2556]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545018408960ULL),((void*)545017341696ULL),((void*)545018678784ULL),((void*)548074057728ULL));
stats[2557]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757838336ULL)(((void*)545018507264ULL),((void*)545018408960ULL));
stats[2558]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757834240ULL)(((void*)545018556416ULL),((void*)545018408960ULL));
stats[2559]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757830144ULL)(((void*)545018605568ULL),((void*)545018507264ULL),((void*)545018556416ULL),((void*)545018679296ULL));
stats[2560]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757826048ULL)(((void*)545018654720ULL),((void*)545018605568ULL));
stats[2561]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757821952ULL)(((void*)545018408960ULL),((void*)545018605568ULL));
stats[2562]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547757817856ULL)(((void*)545018425344ULL),((void*)545018605568ULL));
stats[2563]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018441728ULL),((void*)545018654720ULL));
stats[2564]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018458112ULL),((void*)545018408960ULL));
stats[2565]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789058048ULL)(((void*)545018408960ULL),((void*)545018425344ULL));
stats[2566]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016270848ULL),((void*)545018441728ULL),((void*)545018674432ULL));
stats[2567]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016275200ULL),((void*)545018458112ULL),((void*)545018674688ULL));
stats[2568]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789053952ULL)(((void*)545016279552ULL),((void*)545018408960ULL),((void*)545018674944ULL));
stats[2569]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002568;}
stats[2570]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,4352ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002569;}
stats[2571]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,8704ULL,4160ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002570;}
stats[2572]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002571;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663178240ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002571;stats[0]++;stats[1]+=3;}
stats[2573]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016275200ULL)[r];unsigned b=((const unsigned*)545016275200ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002572;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663180288ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002572;stats[0]++;stats[1]+=3;}
stats[2574]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016279552ULL)[r];unsigned b=((const unsigned*)545016279552ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002573;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663182336ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002573;stats[0]++;stats[1]+=3;}
stats[2575]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016283904ULL,6144UL))return 2002574;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017339904ULL),((void*)545016283904ULL),6144UL);
stats[2576]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016290048ULL,6144UL))return 2002575;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017346048ULL),((void*)545016290048ULL),6144UL);
stats[2577]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016296192ULL,6144UL))return 2002576;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017352192ULL),((void*)545016296192ULL),6144UL);
stats[2578]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020056320ULL),((void*)545017339904ULL),((void*)545018674432ULL),((void*)548072198144ULL));
stats[2579]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545020068608ULL),((void*)545017346048ULL),((void*)545018674688ULL),((void*)548072189952ULL));
stats[2580]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018408960ULL),((void*)545017352192ULL),((void*)545018674944ULL),((void*)548072181760ULL));
stats[2581]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757789184ULL)(((void*)545018674432ULL),((void*)545020056320ULL),((void*)545020068608ULL),((void*)545018408960ULL));
stats[2582]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*))547757785088ULL)(((void*)545018415104ULL),((void*)545020062464ULL),((void*)545020056320ULL),((void*)545020068608ULL),((void*)545018408960ULL),((void*)545018674432ULL),((void*)545018671360ULL));
stats[2583]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))547789025280ULL)(((void*)545018408960ULL),((void*)545018415104ULL));
stats[2584]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545018408960ULL),((void*)545020056320ULL));
stats[2585]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002584;}
stats[2586]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002585;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663184384ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002585;stats[0]++;stats[1]+=3;}
stats[2587]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016272640ULL,1024UL))return 2002586;
stats[2588]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789012992ULL)(((void*)545018408960ULL),((void*)545016272640ULL),((void*)545020056320ULL),((void*)548072153088ULL));
stats[2589]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789008896ULL)(((void*)545018409984ULL),((void*)545018408960ULL),((void*)545020076800ULL));
stats[2590]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))547789004800ULL)(((void*)545016270848ULL),((void*)545018409984ULL),((void*)545018408960ULL));
stats[2591]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,576ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002590;}
stats[2592]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002591;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663186432ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002591;stats[0]++;stats[1]+=3;}
stats[2593]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016271616ULL,6144UL))return 2002592;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017340672ULL),((void*)545016271616ULL),6144UL);
stats[2594]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547789099008ULL)(((void*)545018421248ULL),((void*)545017340672ULL),((void*)545018408960ULL),((void*)548072144896ULL));
stats[2595]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018408960ULL),((void*)545018421248ULL));
stats[2596]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*))547788992512ULL)(((void*)545018427392ULL),((void*)545018415104ULL),((void*)545018421248ULL),((void*)545018408960ULL),((void*)545018675712ULL),((void*)545018675456ULL));
stats[2597]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))548061466624ULL)(((void*)545018408960ULL),((void*)545018427392ULL));
stats[2598]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))546498609152ULL)(((void*)545018409216ULL),((void*)545018427392ULL),((void*)545018408960ULL),((void*)538041762176ULL));
stats[2599]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016270848ULL),((void*)545018409216ULL),((void*)545018408960ULL));
stats[2600]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016272640ULL),((void*)545018409216ULL),((void*)545018415360ULL));
stats[2601]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016274432ULL),((void*)545018409216ULL),((void*)545018415616ULL));
stats[2602]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016276224ULL),((void*)545018409216ULL),((void*)545018415872ULL));
stats[2603]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016278016ULL),((void*)545018409216ULL),((void*)545018416128ULL));
stats[2604]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016279808ULL),((void*)545018409216ULL),((void*)545018416384ULL));
stats[2605]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016281600ULL),((void*)545018409216ULL),((void*)545018416640ULL));
stats[2606]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016283392ULL),((void*)545018409216ULL),((void*)545018416896ULL));
stats[2607]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016285184ULL),((void*)545018409216ULL),((void*)545018417152ULL));
stats[2608]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016286976ULL),((void*)545018409216ULL),((void*)545018417408ULL));
stats[2609]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*))548061814784ULL)(((void*)545016288768ULL),((void*)545018409216ULL),((void*)545018417664ULL));
stats[2610]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,0ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002609;}
stats[2611]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,1792ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002610;}
stats[2612]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,3584ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002611;}
stats[2613]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,5376ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002612;}
stats[2614]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,7168ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002613;}
stats[2615]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,8960ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002614;}
stats[2616]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,10752ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002615;}
stats[2617]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,12544ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002616;}
stats[2618]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,14336ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002617;}
stats[2619]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,16128ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002618;}
stats[2620]=now()-begin;}
{U64 begin=now();
{struct Sync sync={1,0,18446743528762251264ULL,17920ULL,1600ULL};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3223348293UL,&sync)!=0)return 2002619;}
stats[2621]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016270848ULL)[r];unsigned b=((const unsigned*)545016270848ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002620;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663188480ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002620;stats[0]++;stats[1]+=3;}
stats[2622]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016272640ULL)[r];unsigned b=((const unsigned*)545016272640ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002621;}
{struct Submit submit={5,6000,0,3,0,0,18446743526663190528ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002621;stats[0]++;stats[1]+=3;}
stats[2623]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016274432ULL)[r];unsigned b=((const unsigned*)545016274432ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002622;}
{struct Submit submit={5,6000,0,3,0,0,18446743525687525376ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002622;stats[0]++;stats[1]+=3;}
stats[2624]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016276224ULL)[r];unsigned b=((const unsigned*)545016276224ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002623;}
{struct Submit submit={5,6000,0,3,0,0,18446743525687527424ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002623;stats[0]++;stats[1]+=3;}
stats[2625]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016278016ULL)[r];unsigned b=((const unsigned*)545016278016ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002624;}
{struct Submit submit={5,6000,0,3,0,0,18446743525687529472ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002624;stats[0]++;stats[1]+=3;}
stats[2626]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016279808ULL)[r];unsigned b=((const unsigned*)545016279808ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002625;}
{struct Submit submit={5,6000,0,3,0,0,18446743525687531520ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002625;stats[0]++;stats[1]+=3;}
stats[2627]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016281600ULL)[r];unsigned b=((const unsigned*)545016281600ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002626;}
{struct Submit submit={5,6000,0,3,0,0,18446743525687533568ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002626;stats[0]++;stats[1]+=3;}
stats[2628]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016283392ULL)[r];unsigned b=((const unsigned*)545016283392ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002627;}
{struct Submit submit={5,6000,0,3,0,0,18446743525687535616ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002627;stats[0]++;stats[1]+=3;}
stats[2629]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016285184ULL)[r];unsigned b=((const unsigned*)545016285184ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002628;}
{struct Submit submit={5,6000,0,3,0,0,18446743525687537664ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002628;stats[0]++;stats[1]+=3;}
stats[2630]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016286976ULL)[r];unsigned b=((const unsigned*)545016286976ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002629;}
{struct Submit submit={5,6000,0,3,0,0,18446743525687539712ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002629;stats[0]++;stats[1]+=3;}
stats[2631]=now()-begin;}
{U64 begin=now();
for(int r=0;r<1;r++){float s=((const float*)545016288768ULL)[r];unsigned b=((const unsigned*)545016288768ULL)[r];if(!(s>0.0f) || (b&0x7f800000)==0x7f800000)return 1002630;}
{struct Submit submit={5,6000,0,3,0,0,18446743525687541760ULL,0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};if(((int(*)(int,unsigned long,...))548223847456ULL)(4,3228066881UL,&submit)!=0)return 2002630;stats[0]++;stats[1]+=3;}
stats[2632]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016290560ULL,65536UL))return 2002631;
stats[2633]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016356096ULL,98304UL))return 2002632;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017425152ULL),((void*)545016356096ULL),98304UL);
stats[2634]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016454400ULL,98304UL))return 2002633;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017523456ULL),((void*)545016454400ULL),98304UL);
stats[2635]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016552704ULL,98304UL))return 2002634;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017621760ULL),((void*)545016552704ULL),98304UL);
stats[2636]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016651008ULL,98304UL))return 2002635;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017720064ULL),((void*)545016651008ULL),98304UL);
stats[2637]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016749312ULL,98304UL))return 2002636;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017818368ULL),((void*)545016749312ULL),98304UL);
stats[2638]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016847616ULL,98304UL))return 2002637;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545017916672ULL),((void*)545016847616ULL),98304UL);
stats[2639]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545016945920ULL,98304UL))return 2002638;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545018014976ULL),((void*)545016945920ULL),98304UL);
stats[2640]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545017044224ULL,98304UL))return 2002639;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545018113280ULL),((void*)545017044224ULL),98304UL);
stats[2641]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545017142528ULL,98304UL))return 2002640;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545018211584ULL),((void*)545017142528ULL),98304UL);
stats[2642]=now()-begin;}
{U64 begin=now();
if(((int(*)(void*,unsigned long))548065314368ULL)((void*)545017240832ULL,98304UL))return 2002641;
((void*(*)(void*,const void*,unsigned long))548221529296ULL)(((void*)545018309888ULL),((void*)545017240832ULL),98304UL);
stats[2643]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))546423812096ULL)(((void*)545018417920ULL),((void*)545016290560ULL),((void*)545018408960ULL),((void*)548071706624ULL));
stats[2644]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545018483456ULL),((void*)545017425152ULL),((void*)545018415360ULL),((void*)548065476608ULL));
stats[2645]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545018581760ULL),((void*)545017523456ULL),((void*)545018415616ULL),((void*)548065574912ULL));
stats[2646]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545018680064ULL),((void*)545017621760ULL),((void*)545018415872ULL),((void*)548065673216ULL));
stats[2647]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545018778368ULL),((void*)545017720064ULL),((void*)545018416128ULL),((void*)548068933632ULL));
stats[2648]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545018876672ULL),((void*)545017818368ULL),((void*)545018416384ULL),((void*)548069031936ULL));
stats[2649]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545020056320ULL),((void*)545017916672ULL),((void*)545018416640ULL),((void*)548069130240ULL));
stats[2650]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545020154624ULL),((void*)545018014976ULL),((void*)545018416896ULL),((void*)548069228544ULL));
stats[2651]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545020252928ULL),((void*)545018113280ULL),((void*)545018417152ULL),((void*)548071772160ULL));
stats[2652]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545020351232ULL),((void*)545018211584ULL),((void*)545018417408ULL),((void*)548071870464ULL));
stats[2653]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))547757842432ULL)(((void*)545020449536ULL),((void*)545018309888ULL),((void*)545018417664ULL),((void*)548071968768ULL));
stats[2654]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*,void*,void*,void*,void*,void*,void*,void*))546423808000ULL)(((void*)545020547840ULL),((void*)545020449536ULL),((void*)545020351232ULL),((void*)545020252928ULL),((void*)545020154624ULL),((void*)545020056320ULL),((void*)545018876672ULL),((void*)545018778368ULL),((void*)545018680064ULL),((void*)545018581760ULL),((void*)545018483456ULL),((void*)545018417920ULL));
stats[2655]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))546398638080ULL)(((void*)545021596416ULL),((void*)545020547840ULL));
stats[2656]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*))545054167040ULL)(((void*)545018408960ULL),((void*)545021596416ULL),((char*)input1+0),((void*)545019007744ULL));
stats[2657]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545054162944ULL)(((void*)545018409984ULL),((void*)545018408960ULL));
stats[2658]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*,void*,void*,void*))545054158848ULL)(((void*)545018408960ULL),((void*)545021596416ULL),((char*)input1+0),((void*)545019007744ULL),((void*)545018409984ULL));
stats[2659]=now()-begin;}
{U64 begin=now();
((void(*)(void*,void*))545054150656ULL)(((void*)548065386496ULL),((void*)545018408960ULL));
stats[2660]=now()-begin;}
return 0;}