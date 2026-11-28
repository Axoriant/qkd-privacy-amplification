#include "qkd/cellular.hpp"
#include "qkd/selected113.hpp"
#include "qkd/toeplitz.hpp"
#include "qkd/metrics.hpp"
#include <cstdlib>
#include <exception>
#include <iostream>
#include <memory>
#include <string>
int main(int argc,char** argv){
 try {
  std::string alg="ca",output="";int n=1280,variant=113,sac=20,bic=20,buc=20,reps=10,seq=0;
  double rate=.125;std::uint64_t seed=0x13198A2E03707344ULL;
  for(int i=1;i<argc;++i){std::string a=argv[i];if(i+1>=argc)throw std::runtime_error("Missing value for "+a);
   std::string v=argv[++i];
   if(a=="--algorithm")alg=v;else if(a=="--n")n=std::stoi(v);
   else if(a=="--rate")rate=std::stod(v);else if(a=="--variant")variant=std::stoi(v);
   else if(a=="--seed")seed=std::stoull(v);else if(a=="--sac")sac=std::stoi(v);
   else if(a=="--bic")bic=std::stoi(v);else if(a=="--buc")buc=std::stoi(v);
   else if(a=="--reps")reps=std::stoi(v);else if(a=="--export-nist")output=v;
   else if(a=="--sequences")seq=std::stoi(v);else throw std::runtime_error("Unknown option: "+a);
  }
  std::unique_ptr<qkd::Processor> p;
  if(alg=="ca")p.reset(new qkd::Cellular({n,rate,variant,seed}));
  else if(alg=="selected113")p.reset(new qkd::Selected113({n,rate,variant,seed}));
  else if(alg=="toeplitz")p.reset(new qkd::Toeplitz(n,static_cast<int>(rate*n),seed));
  else throw std::runtime_error("Use --algorithm ca|selected113|toeplitz");
  const auto r=qkd::evaluate(*p,{sac,bic,buc,reps,0xA5A5A5A512345678ULL});
  std::cout<<"algorithm,input_bits,output_bits,SAC_like_percent,BIC_shift_mean_abs_rho,BUC_chi2_df,median_ms\n"
           <<p->name()<<','<<p->input_bits()<<','<<p->output_bits()<<','<<r.sac_percent<<','
           <<r.bic_mean_abs_rho<<','<<r.buc_chi2_per_df<<','<<r.median_ms<<'\n';
  if(!output.empty()){
   if(p->output_bits()%8)throw std::runtime_error("NIST export needs byte-aligned output");
   qkd::export_nist_stream(*p,output,seq>0?seq:100,0x12345678ULL);
   std::cerr<<"Exported output stream to "<<output<<"; run external NIST STS separately\n";
  }
 }catch(const std::exception& e){std::cerr<<"error: "<<e.what()<<'\n';return 1;}
}
