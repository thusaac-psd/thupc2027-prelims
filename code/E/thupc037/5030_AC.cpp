#include <bits/stdc++.h>
int n;
std::string s;
int main(){
	std::cin >> n;
	std::cout << (n + 1) / 2 << std::endl;
	std::cout.flush();
	for(int i = 1;i <= (n + 1) / 2;i++){
		std::cout << i << ' ' << i + (n - 1) / 2 << std::endl;
		std::cout.flush();
	}
	std::cin >> s;
	if(s[0] == '0'){
		int ans = (n + 1) / 2 * 2;
		for(int i = (n + 1) / 2 - 1;i;i--){
			if(s[i] == '0') break;
			ans--;
		}
		std::cout << ans << std::endl;
		std::cout.flush();
		return 0;
	}
	int ans = 0;
	for(int i = 0;i <= (n + 1) / 2 - 1;i++){
		if(s[i] == '0') break;
		ans++;
	}
	std::cout << ans << std::endl;
		std::cout.flush();
	return 0;
}
/*

1 2 3 4 5 6 7 8
_ _ _ _ _ _ _ _
1 0 0 0
0 1 1 1
0 0 0 0
1 2 3 4 5 6 7
0 0 0 1*/