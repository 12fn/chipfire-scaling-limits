// arrivals table F(x,y) by antidiagonal, half row using symmetry; own code
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
typedef unsigned long long u64; typedef __int128 I;
static void run(u64 M,u64*N,u64*T,unsigned*a,unsigned*b,int cap){
  // a[i]= firings in row r; row index i = y shifted: d=2i-r ; store full row w/ window
  // large M: first rows in 64 bit are avoided by M<2^32
  if(M==0){*N=0;*T=0;return;}
  if(M<2){*N=1;*T=0;return;}
  // full row stored centred: index k=(d+off)/2 where off alternates
  int len=1; a[0]=0;a[1]=M/2;a[2]=0; u64 t=M/2; u64 rows=2;
  while(1){ // a[1..len] fired counts, new row length len+1, b[i]=floor((a[i-1]+a[i])/2), i=1..len+1
    for(int i=1;i<=len+1;i++) b[i]=((unsigned)(a[i-1]+a[i]))>>1; // M<2^32 => sum<2^32
    int lo=1,hi=len+1; while(lo<=hi&&!b[lo])lo++; if(lo>hi)break; while(!b[hi])hi--;
    len=hi-lo+1; if(len+4>cap){puts("cap");exit(1);}
    if(lo>1)memmove(b+1,b+lo,len*sizeof*b);
    b[0]=0;b[len+1]=0; u64 s=0; for(int i=1;i<=len;i++)s+=b[i]; t+=s; rows++;
    unsigned*q=a;a=b;b=q;
  }
  *N=rows;*T=t;
}
int main(int c,char**v){int cap=1<<22;unsigned*a=calloc(cap,4),*b=calloc(cap,4);
 if(c==3&&!strcmp(v[1],"all")){u64 K=atoll(v[2]);long double nl=9,nh=0,tl=9,th=0;u64 inl=0,inh=0,itl=0,ith=0;long bad=0;
  for(u64 M=0;M<=K;M++){u64 N,T;run(M,&N,&T,a,b,cap); if(M<=600)printf("%llu %llu %llu\n",M,N,T);
   I n3=(I)N*N*N, m2=(I)M*M; if(m2>2*n3||2*n3>9*m2){bad++;printf("BAD N %llu\n",M);}
   // exact cubes: M^5<=512T^3 , 64T^3<=27M^5
   I m5=m2*m2*M,t3=(I)T*T*T; if((M>=2&&m5>512*t3)||64*t3>27*m5){bad++;printf("BAD T %llu\n",M);}
   if(M>=2){I n30=N-1; } 
   if(M){long double m=M,x=6.0L*T/m+4.0L/3-0.6L*powl(3*m,2.0L/3),y=5.0L*N-13.0L/6-8.0L*T/m-0.6L*powl(7.5L*m,2.0L/3); if(x<0||y<0){bad++;printf("BAD5 %llu\n",M);}
    long double p=N/powl(m,2.0L/3),q=T/powl(m,5.0L/3); if(p<nl)nl=p,inl=M; if(p>nh)nh=p,inh=M; if(M>1&&q<tl)tl=q,itl=M; if(q>th)th=q,ith=M;}
  } fprintf(stderr,"all 0..%llu bad=%ld N ratio [%.5Lf@%llu,%.5Lf@%llu] T ratio(M>=2) [%.5Lf@%llu,%.5Lf@%llu]\n",K,bad,nl,inl,nh,inh,tl,itl,th,ith);return 0;}
 for(int i=1;i<c;i++){u64 M=atoll(v[i]),N,T;run(M,&N,&T,a,b,cap);printf("%llu N %llu T %llu  %.7f %.7f\n",M,N,T,N/pow(M,2/3.),T/pow(M,5/3.));fflush(stdout);}
}
