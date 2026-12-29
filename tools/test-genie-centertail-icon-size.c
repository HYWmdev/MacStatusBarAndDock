// SPDX-License-Identifier: GPL-3.0-only
#include "../statusbar/MSBDGenieGeometry.h"
#include <assert.h>
#include <stdio.h>
static void eq(double a,double b,double eps){assert(fabs(a-b)<eps);}
int main(void) {
 unsigned n=0;
 // Simulate the real-image geometry returned by the icon accessor. This
 // math test does not substitute for UIKit hierarchy verification.
 for(int edge=0;edge<3;edge++)for(int slot=44;slot<=96;slot+=4)
 for(int k=45;k<=100;k+=5)for(int cross=300;cross<=800;cross+=100) {
  double actual=slot*k/100., alongLen=400.,gap=180.;
  int low=edge==MSBDGenieLeft;
  double far=low?alongLen:0.,near=low?0.:alongLen,target=low?-gap:alongLen+gap;
  MSBDGenieDockFlow old=MSBDGenieDockFlowFor(edge,near,far,target,cross,slot,slot);
  MSBDGenieDockFlow measured=MSBDGenieDockFlowFor(edge,near,far,target,cross,actual,actual);
  MSBDGenieDockFlow tail=MSBDGenieCenterTailFor(measured,target,actual);
  assert(tail.enabled && tail.centerTail>0.);
  eq(measured.aperture*cross,fmin(.15*cross,fmax(.012*cross,.66*actual)),1e-10);
  eq(tail.centerTail,.68*actual,1e-10);
  eq(MSBDGenieCenterTailEntry(tail,1.),target+tail.sign*.34*actual,1e-10);
  eq(tail.far+tail.sign*tail.entry,target-tail.sign*.34*actual,1e-10);
  assert(measured.aperture <= old.aperture + 1e-12);
  if(k<100 && .66*actual < .15*cross && .66*slot > .012*cross) assert(measured.aperture < old.aperture);
  for(unsigned j=0;j<57;j++){
   double t=MSBDGenieSampleTime(j,57,0);
   MSBDGenieFlowFrame a=MSBDGenieFlowAt(measured,t,near,far,target),b=MSBDGenieFlowAt(tail,t,near,far,target);
   assert(a.mouth==b.mouth && a.end==b.end);
   ++n;
  }
 }
 // The scale of the uploaded 682x512 screen recording is immaterial:
 // 44px layout slot and 29px drawn icon imply 29.04px vs 19.14px aperture.
 MSBDGenieDockFlow old=MSBDGenieDockFlowFor(0,400,0,600,400,44,44);
 MSBDGenieDockFlow m=MSBDGenieDockFlowFor(0,400,0,600,400,29,29);
 MSBDGenieDockFlow g=MSBDGenieCenterTailFor(m,600,29);
 eq(old.aperture*400,29.04,1e-9);eq(m.aperture*400,19.14,1e-9);eq(g.centerTail,19.72,1e-9);
 printf("%u image-size/pose combinations; 44px slot, 29px picture: old 29.04px -> actual 19.14px, terminal 19.14x19.72\n",n);
}
