#include <bits/stdc++.h>
using namespace std;

int T,s;
string a,b;

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin >> T;
	while(T--){
		cin >> a >> b;
		if(a.size()%2 != b.size()%2){
			cout << 0;
			continue;
		}
		s = 0;
		for(auto i:a)
			s ^= (1 << (i-'a'));
		for(auto i:b)
			s ^= (1 << (i-'a'));
		cout << (!s);
	}
	return 0;
}