#include "qkd/toeplitz.hpp"
#include <stdexcept>
namespace {
int checked_output(int in,int out) {
 if(in<=0 || out<=0) throw std::invalid_argument("Размеры матрицы Тёплица должны быть положительными");
 const long double bytes=(static_cast<long double>((in+63)/64)*8+24)*out;
 if(bytes>256.0L*1024*1024)
  throw std::invalid_argument("Размер матрицы Тёплица превышает 256 МиБ. Уменьшите размер кадра N");
 return out;
}
}
namespace qkd {
Toeplitz::Toeplitz(int in,int out,std::uint64_t seed)
 :in_(in),out_(out),rng_(seed),hash_(checked_output(in,out),in,rng_){}
Bits Toeplitz::process(const Bits& in)const{return hash_.hash_packed(in);}
}
