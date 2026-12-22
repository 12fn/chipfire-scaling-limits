// independent continuum check: explicit monotone scheme for 2U_t=floor(U_zz) with Lipschitz one-sided ramps
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
int main(int c,char**v){double dx=atof(v[1]),s=atof(v[2]);int up=atoi(v[3]);double t0=atof(v[4]);
 double R=5;int n=R/dx+2;double*u=calloc(n+2,8),*w=calloc(n+2,8);double dt=.95*s*dx*dx;
 for(int i=0;i<n;i++){double z=i*dx;u[i]=exp(-z*z/2/t0)/sqrt(2*M_PI*t0);if(!up)u[i]=fmax(0,u[i]-t0/2);}
 double t=t0,B=0,Ht=0,X=9;{double S=u[0]/2;for(int i=1;i<n;i++)S+=u[i];B=(up?t0:t0)*S*dx*2/2;} // first slab approx
 while(t<2.2){double S=u[0]/2;for(int i=1;i<n;i++)S+=u[i];B+=dt*S*dx; if(u[0]>1e-9)Ht=t; else break; if(t+2*u[0]<X)X=t+2*u[0];
  for(int i=0;i<n;i++){double l=i?u[i-1]:u[1],a=(u[i+1]-2*u[i]+l)/(dx*dx),g;
   double k=floor(a),f=a-k; if(up)g=k+(f>1-s?(f-1+s)/s:0); else g=k-1+(f<s?f/s:1);
   w[i]=u[i]+dt/2*g; if(w[i]<0)w[i]=0;}
  w[n]=0;double*q=u;u=w;w=q;t+=dt;}
 printf("dx %g s %g %s t0 %g : H~%.4f B~%.4f min(t+2U0)=%.4f\n",dx,s,up?"upper":"lower",t0,Ht,B,X);}
