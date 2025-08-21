g++ gen.cpp -o gen
g++ brute.cpp -o a
g++ brute2.cpp -o brute

for((i=0;;i++)); do
    echo $i
    ./gen > in
    ./a < in > out
    ./brute < in > out2
    diff out out2 || break
done