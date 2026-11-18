#pragma once
#include "qkd/processor.hpp"
#include <cstdint>
#include <vector>
namespace qkd {
enum class Primitive { Lambda, Pi, Theta };
struct CellularConfig {
 int input_bits=1280;
 double rate=0.125;
 int variant=113; // 113 = L1 P1 Theta3; 123 = L1 P2 Theta3
 std::uint64_t initialization_seed=0x13198A2E03707344ULL;
};
class Cellular final: public Processor {
public:
 explicit Cellular(CellularConfig cfg);
 int input_bits() const override {return cfg_.input_bits;}
 int output_bits() const override {return nout_;}
 std::string name() const override;
 // Baseline reproduces original L1 Pi(1/2) Theta3, T=1, K=ceil(log2(R))+1.
 Bits process(const Bits& in) const override;
 Bits process_recipe(const Bits& in,const std::vector<Primitive>& recipe,
                     const std::vector<int>& distance_exponents={}) const;
 int distance_levels() const{return lg_;}
 int baseline_theta_stages() const{return lg_+1;}
private:
 CellularConfig cfg_;
 int rows_=0,cout_=0,nout_=0,lg_=0;
 std::uint64_t mask_=((1ULL<<40)-1);
 std::vector<std::uint64_t> initial_,gm_;
 std::vector<int> shift_;
 static std::uint64_t rotl40(std::uint64_t x,int s);
 static std::uint64_t read_bits(const Bits& in,int pos);
 static void write_bits(Bits& out,int pos,int length,std::uint64_t val);
 void lambda(const std::vector<std::uint64_t>& in,std::vector<std::uint64_t>& out)const;
 void pi(std::vector<std::uint64_t>& state)const;
 void theta(std::vector<std::uint64_t>& state,int stage,int exponent)const;
 Bits gamma(const std::vector<std::uint64_t>& state)const;
};
}
