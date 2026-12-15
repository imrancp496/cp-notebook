g++ gen.cpp -o gen
g++ brute.cpp -o brute
g++ code.cpp -o code
for((i = 1; ; i++)); do
    ./gen > in.txt
    ./brute < in.txt > out1.txt
    ./code < in.txt > out2.txt
    diff -w out1.txt out2.txt || break
    echo "Test $i: OK"
done
echo "Wrong!"; cat in.txt
echo "Expected:"; cat out1.txt
echo "Got:"; cat out2.txt #chmod +x stress
