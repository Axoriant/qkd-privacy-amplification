#include "qkd/cellular.hpp"
#include "qkd/windows_console.hpp"
#include <algorithm>
#include "qkd/selected113.hpp"
#include "qkd/toeplitz.hpp"
#include "qkd/metrics.hpp"
#include <cstdlib>
#include <exception>
#include <iostream>
#include <memory>
#include <string>
static int run(int argc,char** argv){
 try {
  std::string alg="ca",output="";int n=1280,variant=113,sac=20,bic=20,buc=20,reps=10,seq=0;
  double rate=.125;std::uint64_t seed=0x13198A2E03707344ULL;
  if(argc==2 && (std::string(argv[1])=="--help" || std::string(argv[1])=="-h")){
   std::cout<<"Исследование функций усиления секретности\n"
            <<"  --algorithm ca|selected113|toeplitz   Выбор алгоритма\n"
            <<"  --n 1280 --rate 0.125                Размер кадра в битах и коэффициент сжатия\n"
            <<"  --variant 113|123 --seed 12345        Вариант автомата и начальное значение генератора\n"
            <<"  --sac 20 --bic 20 --buc 20 --reps 10  Число испытаний и замеров времени (0 — пропустить)\n"
            <<"  --export-nist файл.bin --sequences 10 Сохранить поток для внешней проверки NIST STS\n"
            <<"Результат выводится в формате CSV. Время median_ms указано в миллисекундах.\n";
   return 0;
  }
  for(int i=1;i<argc;++i){std::string a=argv[i];if(i+1>=argc)throw std::runtime_error("Не задано значение параметра "+a);
   std::string v=argv[++i];
   try {
   if(a=="--algorithm")alg=v;else if(a=="--n")n=std::stoi(v);
   else if(a=="--rate"){std::replace(v.begin(),v.end(),',','.');rate=std::stod(v);}else if(a=="--variant")variant=std::stoi(v);
   else if(a=="--seed")seed=std::stoull(v);else if(a=="--sac")sac=std::stoi(v);
   else if(a=="--bic")bic=std::stoi(v);else if(a=="--buc")buc=std::stoi(v);
   else if(a=="--reps")reps=std::stoi(v);else if(a=="--export-nist")output=v;
   else if(a=="--sequences")seq=std::stoi(v);else throw std::runtime_error("Неизвестный параметр: "+a);
   } catch(const std::invalid_argument&) {throw std::runtime_error("Некорректное значение параметра "+a+": "+v);}
     catch(const std::out_of_range&) {throw std::runtime_error("Значение параметра "+a+" вне допустимого диапазона");}
  }
  std::unique_ptr<qkd::Processor> p;
  if(alg=="ca")p.reset(new qkd::Cellular({n,rate,variant,seed}));
  else if(alg=="selected113")p.reset(new qkd::Selected113({n,rate,variant,seed}));
  else if(alg=="toeplitz")p.reset(new qkd::Toeplitz(n,static_cast<int>(rate*n),seed));
  else throw std::runtime_error("Укажите --algorithm ca, selected113 или toeplitz");
  const auto r=qkd::evaluate(*p,{sac,bic,buc,reps,0xA5A5A5A512345678ULL});
  std::cout<<"algorithm,input_bits,output_bits,SAC_like_percent,BIC_shift_mean_abs_rho,BUC_chi2_df,median_ms\n"
           <<p->name()<<','<<p->input_bits()<<','<<p->output_bits()<<','<<r.sac_percent<<','
           <<r.bic_mean_abs_rho<<','<<r.buc_chi2_per_df<<','<<r.median_ms<<'\n';
  if(!output.empty()){
   if(p->output_bits()%8)throw std::runtime_error("Для экспорта в NIST STS длина выхода в битах должна быть кратна 8");
   qkd::export_nist_stream(*p,output,seq>0?seq:100,0x12345678ULL);
   std::cerr<<"Выходной поток записан в файл "<<output<<". Для проверки запустите NIST STS отдельно\n";
  }
  return 0;
 }catch(const std::exception& e){std::cerr<<"Ошибка: "<<e.what()<<'\n';return 1;}
}

#ifdef _WIN32
int wmain(int argc, wchar_t** argv) {
    return qkd::cli::run_windows(argc, argv, run);
}
#else
int main(int argc, char** argv) {
    return run(argc, argv);
}
#endif
