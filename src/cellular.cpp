#include "qkd/cellular.hpp"
#include <algorithm>
#include <cmath>
#include <random>
#include <stdexcept>
#include <utility>
#if defined(_MSC_VER)
#include <intrin.h>
#endif
namespace qkd {
namespace {
int popc(std::uint64_t x) {
#if defined(_MSC_VER) && defined(_M_X64)
 return static_cast<int>(__popcnt64(x));
#elif defined(__GNUC__) || defined(__clang__)
 return __builtin_popcountll(x);
#else
 int c=0;while(x){x &= x-1;++c;}return c;
#endif
}
}
std::uint64_t Cellular::rotl40(std::uint64_t x,int s) {
 s%=40;if(s<0)s+=40;
 return s?(((x<<s)|(x>>(40-s)))&((1ULL<<40)-1)):(x&((1ULL<<40)-1));
}
std::uint64_t Cellular::read_bits(const Bits& in,int pos) {
 const std::size_t wi=static_cast<std::size_t>(pos)/64;
 const int off=pos%64;
 std::uint64_t out=in[wi]>>off;
 if(off+40>64 && wi+1<in.size()) out |= in[wi+1]<<(64-off);
 return out&((1ULL<<40)-1);
}
void Cellular::write_bits(Bits& out,int pos,int n,std::uint64_t x) {
 const std::size_t wi=static_cast<std::size_t>(pos)/64;
 const int off=pos%64;
 x&=(1ULL<<n)-1;
 out[wi]|=x<<off;
 if(off+n>64)out[wi+1]|=x>>(64-off);
}
Cellular::Cellular(CellularConfig cfg):cfg_(cfg) {
 const int n=cfg_.input_bits;
 if(n<80 || n%40!=0 || (cfg_.variant!=113 && cfg_.variant!=123))
  throw std::invalid_argument("Размер кадра N должен быть кратен 40 и не меньше 80 бит. Допустимы варианты 113 и 123");
 rows_=n/40;
 if((rows_&(rows_-1))!=0) throw std::invalid_argument("Число строк N/40 должно быть степенью двойки");
 for(int v=rows_-1;v;v>>=1)++lg_;
 cout_=static_cast<int>(std::llround(cfg_.rate*40));
 if(cout_<=0||cout_>40)throw std::invalid_argument("После округления должно получиться от 1 до 40 выходных столбцов");
 nout_=rows_*cout_;
 std::mt19937_64 rng(cfg_.initialization_seed);
 initial_.resize(rows_);shift_.resize(rows_);
 for(int i=0;i<rows_;++i)initial_[i]=rng()&mask_;
 for(int i=0;i<rows_;++i){
  int rr=i+1,s=(rr&1)?rr:20-rr;
  s%=40;if(s<0)s+=40;
  shift_[i]=(cfg_.variant==123)?(s+popc(initial_[i]))%40:s;
 }
 gm_.resize(cout_,0);
 const int base=40/cout_, extra=40%cout_;
 int pos=0;
 for(int g=0;g<cout_;++g){int count=base+(g<extra?1:0);for(int j=0;j<count;++j)gm_[g]^=1ULL<<pos++;}
}
std::string Cellular::name()const{return "CA-"+std::to_string(cfg_.variant);}
void Cellular::lambda(const std::vector<std::uint64_t>& s,std::vector<std::uint64_t>& dst)const{
 for(int i=0;i<rows_;++i){
  std::uint64_t c=s[i],up=s[i==0?rows_-1:i-1],dn=s[i==rows_-1?0:i+1];
  dst[i]=(c^up^dn^rotl40(c,1)^rotl40(c,39))&mask_;
 }
}
void Cellular::pi(std::vector<std::uint64_t>& s)const{
 for(int i=0;i<rows_;++i)s[i]=rotl40(s[i],shift_[i]);
}
void Cellular::theta(std::vector<std::uint64_t>& s,int stage,int exponent)const{
 if(exponent<0||exponent>=lg_)throw std::invalid_argument("Показатель расстояния этапа Θ вне допустимого диапазона");
 const int d=1<<exponent;
 const int b=(2*stage+1)%40, c=(5*stage+3)%40;
 int e=(3*stage+7)%40;if(!e)e=1;
 for(int base=0;base<rows_;base+=2*d){
  for(int i=base;i<base+d;++i){
   const int j=i+d;
   const std::uint64_t right=s[j];
   const std::uint64_t left=s[i]^rotl40(right,b)^rotl40(right,c);
   s[i]=left;
   s[j]=right^rotl40(left,e);
  }
 }
}
Bits Cellular::gamma(const std::vector<std::uint64_t>& state)const {
 Bits out(words(nout_),0);
 for(int i=0;i<rows_;++i){
  std::uint64_t v=0;
  for(int g=0;g<cout_;++g)v|=static_cast<std::uint64_t>(popc(state[i]&gm_[g])&1)<<g;
  write_bits(out,i*cout_,cout_,v);
 }
 tailmask(out,nout_);return out;
}
Bits Cellular::process(const Bits& in)const{
 std::vector<Primitive> recipe{Primitive::Lambda,Primitive::Pi};
 for(int s=0;s<baseline_theta_stages();++s)recipe.push_back(Primitive::Theta);
 return process_recipe(in,recipe);
}
Bits Cellular::process_recipe(const Bits& in,const std::vector<Primitive>& recipe,const std::vector<int>& exponents)const {
 if(in.size()!=words(cfg_.input_bits))throw std::invalid_argument("Число входных слов не соответствует размеру кадра");
 std::vector<std::uint64_t> state(rows_),tmp(rows_);
 for(int i=0;i<rows_;++i)state[i]=read_bits(in,i*40)^initial_[i];
 int stage=0;
 for(Primitive p:recipe){
  switch(p){
   case Primitive::Lambda:lambda(state,tmp);state.swap(tmp);break;
   case Primitive::Pi:pi(state);break;
   case Primitive::Theta:{
     const int exponent=exponents.empty()?stage%lg_:
       (stage<static_cast<int>(exponents.size())?exponents[stage]:-1);
     theta(state,stage,exponent);++stage;break;
   }
  }
 }
 if(!exponents.empty()&&stage!=static_cast<int>(exponents.size()))throw std::invalid_argument("Число показателей расстояний должно совпадать с числом этапов Θ");
 return gamma(state);
}
}
