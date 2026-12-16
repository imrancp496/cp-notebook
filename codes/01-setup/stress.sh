g++ gen.cpp -o gen
g++ brute.cpp -o brute
g++ code.cpp -o code
for((i = 1; ; i++)); do
    ./gen > in.txt
    ./brute < in.txt > out1.txt
    ./code < in.txt > out2.txt
    diff -w out1.txt out2.txt || break
    echo "Test $i: OK"
done #chmod +x stress
echo "Wrong!"; sed -e '$a\' in.txt
echo "Expected:"; sed -e '$a\' out1.txt
echo "Got:"; sed -e '$a\' out2.txt