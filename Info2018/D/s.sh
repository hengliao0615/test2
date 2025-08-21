g++ gen.cpp -o gen
g++ D.cpp -o a
g++ brute.cpp -o brute

for((i=0;;i++)); do
    echo $i
    ./gen > in
    ./a < in > out1
    ./brute < in > out2
    diff out1 out2 || break
done