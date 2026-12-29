// SPDX-License-Identifier: MPL-2.0
#include "Memory76.h"
#include <cassert>
#include <cstdio>
int main(){
 Evolution75::Book b;
 Memory76::Recall r;
 b.enabled=1;
 assert(r.pick(b,23,20261229)<0);
 for(int i=0;i<6;i++)assert(b.record(20261228,i));
 for(int i=0;i<12;i++){
  int j=r.pick(b,23,20261229);
  assert(j==i%6);
  puts(Memory76::phrase(b.log[j].kind,i>=6));
 }
 assert(r.pick(b,33,20261228)<0);
 assert(r.pick(b,25,20261229)<0);
 assert(r.pick(b,33,20261229)==4);
 assert(r.pick(b,27,20261229)<0);
 assert(r.pick(b,27,20261230)==1);
 assert(r.pick(b,23,20261227)<0);
 b.enabled=0;assert(r.pick(b,23,20261230)<0);
 b.enabled=1;b.count=9;assert(r.pick(b,23,20261230)<0);
}
