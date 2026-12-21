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

signed main(){
	cout << "Mirror\n"; 
	
	return 0;
}