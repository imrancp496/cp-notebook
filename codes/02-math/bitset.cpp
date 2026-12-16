bitset<5> b1(10), b2("1010") // N = num of bits compile-time; string read right->left (b2[0] = 0)
b.to_string() // msb first
b.size() // N
b[k] // access kth bit, 0 or 1
b.set(k) // set kth bit
b.reset(k) // unset kth bit
b.flip(k) // toggle kth bit
b.set() // set all bits
b.reset() // unset all bits
b.flip() // toggle all bits
b.count() // cnt set bits
b.any() // true if any bit set
b.all() // true if all bits set
b.none() // true if no bit set
b.to_ullong() // to ull

b1 & b2 // and (same N)
b1 | b2 // or (same N)
b1 ^ b2 // xor (same N)
~b // not
b << s // shift left
b >> s // shift right
b1 == b2 // equal (same N)
b1 != b2 // not equal (same N)