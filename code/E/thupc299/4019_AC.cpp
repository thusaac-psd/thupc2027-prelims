#include<bits/stdc++.h>
#define int long long
#define endl '\n'
using namespace std;
int n;
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin >> n;
	int t = n / 2;
	cout << (n + 1) / 2 << endl;
	for(int i = 1;i <= (n + 1) / 2;i++){
		cout << i << " " << i + t - 1 << endl;
	}
	cout.flush();
	string s;
	cin >> s;
	if(s[0] == '1'){
		int p = 0;
		while(p < s.size() && s[p] == '1')p++;
		cout << p;
	}else{
		int p = n;
		for(int i = 0;i < s.size();i++){
			if(s[i] == '1'){
				p = i + n / 2;
				break;
			}
		}
		cout << p;
	}
}