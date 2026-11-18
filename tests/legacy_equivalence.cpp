#define main original_main_renamed
#include "../legacy/original_ca_study.cpp"
#undef main
#include "qkd/cellular.hpp"
#include <iostream>
#include <stdexcept>
int main(){
 for(int n: {1280,2560,40960}) for(double rate:{.125,.425})for(int variant:{113,123})for(std::uint64_t seed:{0ULL,0x13198A2E03707344ULL}){
  const int pi=variant==113?1:2;
  Variant legacy(n,rate,40,1,1,pi,4,1,seed,true);
  qkd::Cellular modular({n,rate,variant,seed});
  qkd::Bits x(qkd::words(n),0);
  std::mt19937_64 rng(451);
  for(int rep=0;rep<8;++rep){
   for(auto &b:x)b=rng();qkd::tailmask(x,n);
   qkd::Bits old(qkd::words(legacy.outBits()),0);
   legacy.process(x.data(),old.data());
   auto neu=modular.process(x);
   if(old!=neu){
    for(int i=0;i<legacy.outBits();++i)if(qkd::bit(old,i)!=qkd::bit(neu,i)){
     std::cerr<<"FAIL N="<<n<<" rate="<<rate<<" var="<<variant<<" seed="<<seed<<" rep="<<rep<<" first bit="<<i<<"\n";return 1;
    }
   }
  }
 }
 std::cout<<"Exact CA bitwise parity: PASS\n";
}
