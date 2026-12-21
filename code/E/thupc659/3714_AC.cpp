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

	void solve(){
		int n;
		std::cin >> n;
		std::cout << (n - 1) - n / 2 + 1 << '\n';
		for(int i = 1; i <= n - 1 - n / 2 + 1; i++){
			std::cout << i << ' ' << i + n / 2 - 1 << '\n';
		}
		std::string s;
		std::cin >> s;
		s = " " + s + '0';
		if(s.find('1') == std::string::npos){
			std::cout << n << '\n';
			return;
		}
		if(s[1] == '0'){
			std::cout << s.find('1') + n / 2 - 1 << '\n';
			return;
		}
		std::cout << s.find('0') - 1 << '\n';
	}
}


int main(){
	// cjdst::init();
	int T = 1;
	// std::cin >> T;
	for(int _ = 1; _ <= T; _++){
		cjdst::solve();
	}
	std::cout.flush();

	return 0;
}

