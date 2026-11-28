# Исследование функций усиления секретности

Программа измеряет SAC-like, BIC-like, BUC-like и время обработки кадра для клеточного автомата и матрицы Тёплица.

## Сборка и проверка

В Developer PowerShell для Visual Studio 2022:

```powershell
cd C:\workspace
cmake -S qkd-privacy-amplification -B build-core -G "Visual Studio 17 2022" -A x64
cmake --build build-core --config Release
ctest --test-dir build-core -C Release --output-on-failure
```

## Запуск

```powershell
$pa = '.\build-core\Release\qkd_benchmark.exe'
# Исходный автомат 113 и матрица Тёплица на одинаковом кадре
& $pa --algorithm ca --variant 113 --n 1280 --rate 0.125
& $pa --algorithm toeplitz --n 1280 --rate 0.125

# Вариант 113 с двумя раундами, SKIP_SMALL и перестановкой между этапами «бабочки»
& $pa --algorithm selected113 --n 655360 --rate 0.125

# Запись потока для внешнего пакета NIST STS
& $pa --algorithm selected113 --n 655360 --rate 0.125 --export-nist выход.bin --sequences 100
& $pa --help
```

`--n` задаёт размер кадра в битах, `--rate` — коэффициент сжатия r. Для автомата `N = 40 × 2^k`, для `selected113` требуется `k ≥ 3`. Матрица Тёплица предназначена для малых кадров.
