#pragma once
#include <cstdint>
#include <vector>
#include <memory>
#include <string>
namespace qkd {
using Bits=std::vector<std::uint64_t>;
inline std::size_t words(int bits) {return static_cast<std::size_t>((bits+63)/64);}
inline bool bit(const Bits& b,int i) {return (b[static_cast<std::size_t>(i)/64]>>(i%64))&1ULL;}
inline void flip(Bits& b,int i) {b[static_cast<std::size_t>(i)/64]^=1ULL<<(i%64);}
inline void tailmask(Bits& b,int n) {if(n%64 && !b.empty()) b.back() &= (1ULL<<(n%64))-1;}
class Processor {
public:
 virtual ~Processor()=default;
 virtual int input_bits() const=0;
 virtual int output_bits() const=0;
 virtual std::string name() const=0;
 virtual Bits process(const Bits& in) const=0;
};
}
