#include "qkd/toeplitz.hpp"
#include <stdexcept>
namespace {
int checked_output(int in,int out) {
 if(in<=0 || out<=0) throw std::invalid_argument("Toeplitz dimensions must be positive");
 const long double bytes=(static_cast<long double>((in+63)/64)*8+24)*out;
 if(bytes>256.0L*1024*1024)
  throw std::invalid_argument("Toeplitz direct matrix >256MiB; choose smaller N or an optimized implementation");
 return out;
}
}
namespace qkd {
Toeplitz::Toeplitz(int in,int out,std::uint64_t seed)
 :in_(in),out_(out),rng_(seed),hash_(checked_output(in,out),in,rng_){}
Bits Toeplitz::process(const Bits& in)const{return hash_.hash_packed(in);}
}
