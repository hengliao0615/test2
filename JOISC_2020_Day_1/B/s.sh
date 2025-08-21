g++ gen.cpp -O2 -o gen
g++ B.cpp -O2 -o a
g++ checker.cpp -O2 -o check

for((i=0;;i++)); do
    echo $i
    ./gen > in3
    ./a < in3 > out2
    ./check < out2 > out3
    diff out out3 || break
done