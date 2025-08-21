
g++ gen.cpp -o gen
g++ test.cpp -o test
g++ D.cpp -o D

for((i=0;;++i)); do
    echo $i
    ./gen > in2
    ./test < in2 > out1
    ./D < in2 > out2
    diff out1 out2 || break
done