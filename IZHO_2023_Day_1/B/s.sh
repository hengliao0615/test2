g++ gen.cpp -o gen
g++ brute.cpp -O2 -o brute
g++ check.cpp -O2 -o a

for((i=0;;i++)); do
    echo $i
    ./gen > in
    ./a < in > out1
    ./brute < in > out2
    diff out1 out2 || break
done