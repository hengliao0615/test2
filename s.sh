set -e
g++ gen.cpp -o gen
g++ E.cpp -o a
g++ brute.cpp -o brute

for((i=0;;i++)); do
    echo $i
    ./gen > in
    ./a < in > out
    ./brute < in > out2
    diff out out2 || break
done