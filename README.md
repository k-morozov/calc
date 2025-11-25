### Calc program language

Example:

```bash
$ just run "with a, b: a + (b - 2*3) * 3"
cd build && ninja && cd src && ./calc "with a, b: a + (b - 2*3) * 3" | tee  output1.txt | llc-20 -filetype=obj -relocation-model=pic -o=expr.o && clang -o expr expr.o ../../rtcalc.c && ./expr
[2/2] Linking CXX executable src/calc
Enter a value for a: 5
Enter a value for b: 4
The result is: -1
```

Semantic analyze with some checks:

```bash
$ just run "with a: b * 3"
cd build && ninja && cd src && ./calc "with a: b * 3" | tee  output1.txt | llc-20 -filetype=obj -relocation-model=pic -o=expr.o && clang -o expr expr.o ../../rtcalc.c && ./expr
Variable b not declareted
Semantic errors occured

$ just run "with a, a: b * 3"
cd build && ninja && cd src && ./calc "with a, a: b * 3" | tee  output1.txt | llc-20 -filetype=obj -relocation-model=pic -o=expr.o && clang -o expr expr.o ../../rtcalc.c && ./expr
Variable a yet declareted
Variable b not declareted
Semantic errors occured

$ just run "with a, b: a * 3"
cd build && ninja && cd src && ./calc "with a, b: a * 3" | tee  output1.txt | llc-20 -filetype=obj -relocation-model=pic -o=expr.o && clang -o expr expr.o ../../rtcalc.c && ./expr
llc-20: error: llc-20: <stdin>:1:1: error: expected top-level entity
Variable b is not used.

```

p.s. thx LEARN LLVM :)