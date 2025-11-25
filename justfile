# /home/focus/dev/repo/llvm-project/build/bin/

run expr:
    cd build/ && ninja && cd src && ./calc "{{expr}}" | tee  output1.txt | \
        llc-20 -filetype=obj -relocation-model=pic -o=expr.o && \
        clang -o expr expr.o ../../rtcalc.c && \
        ./expr

asm expr:
     cd build/ && ninja && cd src && ./calc "{{expr}}" | \
        llc-20
