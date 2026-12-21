#include<bits/stdc++.h>
using namespace std;
#define int long long

int read(){
	int k = 0,f = 1;
	char c = getchar();
	while(c < '0' || c > '9'){
		if(c == '-') f = -1;
		c = getchar();
	}
	while('0' <= c && c <= '9'){
		k = k * 10 + c - '0';
		c = getchar();
	}
	return k * f;
}

int T,cnt1[30],cnt2[30];
string s1,s2;

signed main(){
	T = read();
	
	while(T--){
		for(int i = 0;i <= 26;i++) cnt1[i] = cnt2[i] = 0;
		cin >> s1 >> s2;
		for(int i = 0;i < s1.size();i++){
			cnt1[s1[i] - 'a']++;
		}
		for(int i = 0;i < s2.size();i++){
			cnt2[s2[i] - 'a']++;
		}
		int f = 1;
		for(int i = 0;i <= 25;i++){
			if(cnt1[i] % 2 != cnt2[i] % 2){
				f = 0;
			}
		}
		if(f){
			putchar('1');
		}else{
			putchar('0');
		}
	}
	
	return 0;
}