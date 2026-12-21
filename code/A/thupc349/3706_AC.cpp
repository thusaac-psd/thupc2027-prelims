#include<bits/stdc++.h>
using namespace std;
#define int long long

int T;
string A, B;

signed main(){
	// freopen("A.out","w",stdout);
	cin >> T;
	while(T--){
		cin >> A >> B;
		int w = 0;
		for(int i = 1; i <= A.length(); i++){
			int x = (A[i-1]-'a');
			w ^= (1<<x);
		}
		for(int i = 1; i <= B.length(); i++){
			int x = (B[i-1]-'a');
			w ^= (1<<x);
		}
		if(w == 0) putchar('1');
		else putchar('0');
	}
}