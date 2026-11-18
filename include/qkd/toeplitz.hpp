#pragma once
#include "qkd/processor.hpp"
#include "toeplitz_hash.hpp"
#include <random>
namespace qkd {
class Toeplitz final:public Processor {
public:
 Toeplitz(int in_bits,int out_bits,std::uint64_t seed);
 int input_bits()const override{return in_;}
 int output_bits()const override{return out_;}
 std::string name()const override{return "Toeplitz-reference";}
 Bits process(const Bits& input)const override;
private:
 int in_,out_;
 std::mt19937_64 rng_;
 qkd_toeplitz::ToeplitzHash hash_;
};
}
