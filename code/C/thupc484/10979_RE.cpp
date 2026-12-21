#include <bits/stdc++.h>
using i64 = long long;
int main() {
	system("g++ gen.cpp -o gen");
	system("g++ l.cpp -o l");
	system("g++ ll.cpp -o ll");
	while(1) {
		system("gen  > in.txt");
		system("l < in.txt > std.txt");
		system("ll < in.txt > out.txt");
		assert(!system("fc out.txt std.txt"));
	}
	
	return 0;
}