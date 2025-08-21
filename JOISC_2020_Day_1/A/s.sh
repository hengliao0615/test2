g++ A.cpp -O2 -o a
g++ gen.cpp -O2 -o gen

for((i=0;;i++)); do
    echo $i
    ./gen > in6
    ./a < in6
done