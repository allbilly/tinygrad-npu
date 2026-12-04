
      typedef void (*work_fn)(void**,int,int);
      int shared_host_dispatch(work_fn fn,void **args,int position) {
        volatile int *active=(volatile int*)543073471648ULL;
        unsigned long address=*active?548111651488ULL:548111651504ULL;
        return ((int(*)(work_fn,void**,int))address)(fn,args,position);
      }
    