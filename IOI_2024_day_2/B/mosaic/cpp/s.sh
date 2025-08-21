g++ grader.cpp brute.cpp -o brute
bash compile_cpp.sh 
g++ gen.cpp -o gen

for((i=0;;i++)); do
    echo $i
    ./gen > in2
    bash run_cpp.sh < in2 > out1
    ./brute < in2 > out2
    diff out1 out2 || break
done
