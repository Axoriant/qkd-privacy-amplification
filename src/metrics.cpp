#include "qkd/metrics.hpp"
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <fstream>
#include <filesystem>
#include <numeric>
#include <random>
#include <stdexcept>
#include <vector>
#if defined(_MSC_VER)
#include <intrin.h>
#endif
namespace qkd {namespace {
int popcount(std::uint64_t x){
#if defined(_MSC_VER) && defined(_M_X64)
 return static_cast<int>(__popcnt64(x));
#elif defined(__GNUC__)||defined(__clang__)
 return __builtin_popcountll(x);
#else
 int y=0;while(x){x&=x-1;++y;}return y;
#endif
}
Bits random_bits(int n,std::mt19937_64& rng){Bits v(words(n));for(auto& b:v)b=rng();tailmask(v,n);return v;}
int changed(const Bits& a,const Bits& b){int s=0;for(std::size_t i=0;i<a.size();++i)s+=popcount(a[i]^b[i]);return s;}
}
MetricsResult evaluate(const Processor& proc,const MetricsOptions& o){
 if(o.sac_trials<0||o.bic_trials<0||o.buc_trials<0||o.time_reps<0)
  throw std::invalid_argument("Число испытаний и число замеров должны быть неотрицательными");
 if(o.sac_trials==0&&o.bic_trials==0&&o.buc_trials==0&&o.time_reps==0)
  throw std::invalid_argument("Выберите хотя бы одну проверку или замер времени");
 const int nin=proc.input_bits(),nout=proc.output_bits();
 std::mt19937_64 rng(o.seed);MetricsResult r;
 // SAC-like mean output-flip percentage for random input-bit positions.
 if(o.sac_trials>0) {
 for(int k=0;k<o.sac_trials;++k){
  Bits x=random_bits(nin,rng),y0=proc.process(x);flip(x,static_cast<int>(rng()%nin));
  Bits y1=proc.process(x);
  r.sac_percent+=100.0*changed(y0,y1)/nout;
 }
 r.sac_percent/=o.sac_trials;
 }
 // BIC-like lagged correlation of output flip vectors; not exhaustive pairwise BIC.
 constexpr int shifts[]={1,2,4,8,16,32,64};
 const int m=static_cast<int>(sizeof(shifts)/sizeof(shifts[0]));
 std::array<long double,m> joint{};
 long double count1=0;long double samples=0;
 if(o.bic_trials>0) {
 for(int k=0;k<o.bic_trials;++k){
  Bits x=random_bits(nin,rng),y0=proc.process(x);flip(x,static_cast<int>(rng()%nin));
  Bits y1=proc.process(x);for(std::size_t j=0;j<y0.size();++j)y0[j]^=y1[j];
  count1+=changed(y0,Bits(y0.size(),0));
  for(int s=0;s<m;++s)if(nout>shifts[s]){
   long double ct=0;
   for(int j=0;j<nout-shifts[s];++j)if(bit(y0,j)&&bit(y0,j+shifts[s]))++ct;
   joint[s]+=ct;
  }
  ++samples;
 }
 long double p=count1/(samples*nout), var=p*(1-p), bic=0;int valid=0;
 for(int s=0;s<m;++s)if(nout>shifts[s]){
  long double e11=joint[s]/(samples*(nout-shifts[s]));
  if(var>1e-18L)bic+=std::fabs(static_cast<double>((e11-p*p)/var));
  ++valid;
 }
 r.bic_mean_abs_rho=valid?static_cast<double>(bic/valid):0.0;
 }
 // BUC-like byte uniformity chi2/255.
 std::array<long long,256> bins{};long long total=0;
 if(o.buc_trials>0) {
 for(int k=0;k<o.buc_trials;++k){Bits y=proc.process(random_bits(nin,rng));
  for(int j=0;j<nout/8;++j){unsigned byte=0;
   for(int q=0;q<8;++q)byte|=static_cast<unsigned>(bit(y,j*8+q))<<q;
   ++bins[byte];++total;
  }
 }
 if(total){long double expected=static_cast<long double>(total)/256,chi2=0;
  for(auto x:bins){long double d=x-expected;chi2+=d*d/expected;}
  r.buc_chi2_per_df=static_cast<double>(chi2/255);
 }
 }
 // Only transformation time; not matrix/precomputation time.
 if(o.time_reps>0) {
 Bits x=random_bits(nin,rng);std::vector<double> times;
 for(int k=0;k<o.time_reps+1;++k){auto t0=std::chrono::steady_clock::now();
  Bits y=proc.process(x);auto t1=std::chrono::steady_clock::now();
  if(k)times.push_back(std::chrono::duration<double,std::milli>(t1-t0).count());
  if(y.empty())throw std::runtime_error("Преобразование вернуло пустой результат");
 }
 std::sort(times.begin(),times.end());r.median_ms=times[times.size()/2];
 }
 return r;
}
void export_nist_stream(const Processor& proc,const std::string& path,int sequences,std::uint64_t seed){
 if(sequences<=0)throw std::invalid_argument("Число последовательностей должно быть положительным");
 if(proc.output_bits()%8!=0)throw std::invalid_argument("Для экспорта в NIST STS длина выхода в битах должна быть кратна 8");
 std::ofstream f(std::filesystem::u8path(path),std::ios::binary);if(!f)throw std::runtime_error("Не удалось открыть файл для записи выходного потока");
 std::mt19937_64 rng(seed);
 for(int s=0;s<sequences;++s){Bits y=proc.process(random_bits(proc.input_bits(),rng));
  const int n=proc.output_bits();for(int i=0;i<n/8;++i){unsigned char b=0;
   for(int j=0;j<8;++j)b|=static_cast<unsigned char>(bit(y,i*8+j))<<j;
   f.put(static_cast<char>(b));
  }
 }
}
}
