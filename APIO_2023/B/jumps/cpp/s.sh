g++ brute.cpp stub.cpp -o brute
g++ jumps.cpp stub.cpp -o a
g++ gen.cpp -o gen

for((i=0;;i++)); do
    echo $i
    ./gen > in2
    ./a < in2 > out
    ./brute < in2 > out2
    diff out out2 || break
done 