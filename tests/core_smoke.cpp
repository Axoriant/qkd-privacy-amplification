#include "qkd/cellular.hpp"
#include "qkd/toeplitz.hpp"
#include <cassert>
#include <iostream>
int main(){
 qkd::Cellular a({1280,.125,113,12345}),b({1280,.125,123,12345});
 qkd::Bits x(qkd::words(1280),0);
 auto o=a.process(x);assert(o.size()==qkd::words(160));
 assert(a.process(x)==o);
 assert(b.process(x).size()==o.size());
 auto steps=std::vector<qkd::Primitive>{qkd::Primitive::Lambda,qkd::Primitive::Pi};
 for(int k=0;k<a.baseline_theta_stages();++k)steps.push_back(qkd::Primitive::Theta);
 assert(a.process_recipe(x,steps)==o);
 qkd::Toeplitz t(128,32,42);qkd::Bits small(2);assert(t.process(small).size()==1);
 std::cout<<"core smoke PASS\n";
}
