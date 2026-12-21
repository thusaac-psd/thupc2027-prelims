#include <bits/stdc++.h>
#include <assert.h>
namespace cjdst{
	typedef long long ll;
	typedef unsigned long long ull;
	typedef std::pair <int, int> pii;
	typedef std::pair <ll, ll> pll;

	void init(){
		std::ios::sync_with_stdio(0);
		std::cin.tie(0);
		std::cout.tie(0);
	}
	
	int bucket[26];

	void solve(){
		std::string a, b;
		std::cin >> a >> b;
		for(char c:a) bucket[c - 'a'] ^= 1;
		for(char c:b) bucket[c - 'a'] ^= 1;
		bool flag = 1;
		for(int i = 0; i < 26; i++){
			if(bucket[i]) flag = 0;
			bucket[i] = 0;
		}
		std::cout << flag;
	}
}


int main(){
	cjdst::init();
	int T = 1;
	std::cin >> T;
	for(int _ = 1; _ <= T; _++){
		cjdst::solve();
	}
	std::cout.flush();

	return 0;
}

