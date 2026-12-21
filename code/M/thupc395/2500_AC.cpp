#include<bits/stdc++.h>
#define int long long
using namespace std;
bool Begin;
const int inf = 0x3f3f3f3f3f3f3f3f, MAX_Memory = 256;
void Solve(int Case){
	cout << "Mirror";
}
bool End;
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	int t = 1;
	// cin >> t;
	for(int i = 1; i <= t; i ++){
		Solve(i);
	}
	cerr << "\nMemory Limit: " << abs(&End - &Begin) / 1048576 << "MB / " << MAX_Memory << "MB";
	if(abs(&End - &Begin) > MAX_Memory * 1048576) cerr << "\nMemory is Not Enough!"; return 0;
}