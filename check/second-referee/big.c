#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
typedef unsigned long long u64;
int main(int c,char**v){for(int q=1;q<c;q++){u64 M=1ull<<atoi(v[q]);int cap=1<<21;u64*a=calloc(cap,8),*b=calloc(cap,8);
 int len=1;a[1]=M/2;unsigned __int128 t=M/2;u64 rows=2;
 while(1){for(int i=1;i<=len+1;i++)b[i]=(a[i-1]+a[i])>>1;int lo=1,hi=len+1;while(lo<=hi&&!b[lo])lo++;if(lo>hi)break;while(!b[hi])hi--;
  len=hi-lo+1;if(len+4>cap)return 1;if(lo>1)memmove(b+1,b+lo,len*8);b[0]=b[len+1]=0;u64 s=0;for(int i=1;i<=len;i++)s+=b[i];t+=s;rows++;u64*x=a;a=b;b=x;}
 u64 hi=t/1000000000000ull,lo=t%1000000000000ull;printf("2^%s N %llu T %llu%012llu %.7f %.7f\n",v[q],rows,hi,lo,rows/pow(M,2/3.),(double)t/pow(M,5/3.));fflush(stdout);}}
