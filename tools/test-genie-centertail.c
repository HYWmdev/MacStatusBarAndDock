// SPDX-License-Identifier: GPL-3.0-only
#include "../statusbar/MSBDGenieGeometry.h"
#include "../statusbar/MSBDGenieAtomicClip.h"
#include <assert.h>
#include <stdio.h>
static void eq(double a,double b,double eps){assert(fabs(a-b)<eps);}
int main(void){
 unsigned n=0,normal=0,nearby=0;
 for(int edge=0;edge<3;edge++)for(int len=200;len<=800;len+=100)
 for(int gap=20;gap<=400;gap+=20)for(int icon=30;icon<=90;icon+=15){
   int low=edge==MSBDGenieLeft;
   double far=low?len:0., near=low?0.:len, target=low?-gap:len+gap;
   MSBDGenieDockFlow f=MSBDGenieDockFlowFor(edge,near,far,target,450.,icon,icon);
   MSBDGenieDockFlow g=MSBDGenieCenterTailFor(f,target,icon);
   assert(g.enabled && g.centerTail>0);
   eq(g.aperture,f.aperture,1e-12);eq(g.entry,f.entry,1e-12);
   eq(MSBDGenieCenterTailEntry(g,1.),target+g.sign*.34*icon,1e-8);
   if(.52*gap >= .34*icon) {
      eq(g.centerTail,.68*icon,1e-8);++normal;
   } else {assert(g.centerTail < .68*icon);++nearby;}
   int horizontal=edge!=0;
   double c0=MSBDGenieCenterTailEntry(g,0.),c1=MSBDGenieCenterTailEntry(g,1.);
   MSBDGenieAtomicClip k0=MSBDGenieAtomicClipFor(1,1,horizontal,low,c0,-500,1800);
   MSBDGenieAtomicClip k1=MSBDGenieAtomicClipFor(1,1,horizontal,low,c1,-500,1800);
   double prev=0,opacity=1.;
   for(unsigned j=0;j<57;j++){
     double t=MSBDGenieSampleTime(j,57,0);
     MSBDGenieFlowFrame a=MSBDGenieFlowAt(f,t,near,far,target),b=MSBDGenieFlowAt(g,t,near,far,target);
     // underlying geometry and material motion exact, including every frame.
     assert(a.mouth==b.mouth && a.end==b.end);
     double frac=MSBDGenieCenterTailFraction(t),limit=MSBDGenieCenterTailEntry(g,t);
     assert(frac>=prev);prev=frac;
     if(t<=.70){assert(frac==0.);assert(MSBDGenieFlowClip(f,a.mouth)==MSBDGenieFlowClipAt(g,t,b.mouth));}
     eq(MSBDGenieFlowClipAt(g,t,f.far+g.sign*(g.entry-1.)),f.far+g.sign*(g.entry-1.),1e-9);
     MSBDGenieAtomicClip kt=MSBDGenieAtomicClipFor(1,1,horizontal,low,limit,-500,1800);
     eq(k0.bias+(k1.bias-k0.bias)*frac,kt.bias,3e-7);
     double aa=MSBDGenieCenterTailOpacity(t);
     assert(aa<=opacity+1e-12 && aa>=0. && aa<=1.);
     opacity=aa;
     if(j==56){
       double ca=MSBDGenieFlowClipAt(g,t,b.mouth),cb=MSBDGenieFlowClipAt(g,t,b.end);
       eq(fabs(ca-cb),g.centerTail,1e-8);
       assert(aa==0.);
     }
     // Original flow's clip unchanged if extension isn't enabled (reverse etc).
     assert(MSBDGenieFlowClipAt(f,t,a.mouth)==MSBDGenieFlowClip(f,a.mouth));
     ++n;
   }
 }
 MSBDGenieDockFlow f=MSBDGenieDockFlowFor(0,400,0,600,600,60,60),g=MSBDGenieCenterTailFor(f,600,60);
 eq(g.centerTail,40.8,1e-10);eq(g.aperture*600,39.6,1e-10);
 eq(MSBDGenieCenterTailEntry(g,1),620.4,1e-10);
 eq(MSBDGenieCenterTailOpacity(.875),.939,0.001);
 eq(MSBDGenieCenterTailOpacity(52./56),.459,.001);
 eq(MSBDGenieCenterTailOpacity(54./56),.123,.001);
 assert(MSBDGenieCenterTailOpacity(.7)==1.0);
 printf("%u pose/clip/opacity checks; %u standard icon cases and %u adaptive near cases; 60pt icon terminal %.1f x %.1f, edge %.1f\n", n,normal,nearby,g.aperture*600,g.centerTail,MSBDGenieCenterTailEntry(g,1));
}
