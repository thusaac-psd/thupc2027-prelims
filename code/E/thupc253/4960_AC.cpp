//奇跡を信じて，願いを叶えて
#include<bits/stdc++.h>
using namespace std;
#define int long long
#define double long double
#define uint unsigned long long
#define Air
namespace io{
	inline int read(){
		int x; cin >> x; return x;
	}
	inline void write(int x){
		if(x < 0){putchar('-'); x = -x;}
		if(x >= 10){write(x / 10);}
		putchar(x % 10 + '0');
	}
}
using namespace io;
vector<pair<int, int> > tmp; 
const int N =  1e5 + 10;
int flg[N];
signed main() {
#ifndef Air
	freopen(".in","r",stdin);
	freopen(".out","w",stdout);
#endif
	// ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
	int n = read();
	int len = (n + 1) / 2;
	for(int i = 1; i <= (n + 1) / 2; i++){
		tmp.push_back({i, i + len - 1});
		// cerr << i << ' ' << i + len - 1 << '\n';
	}
	cout << tmp.size() << endl;
	for(auto y: tmp){
		// cerr << y.first << ' ' << y.second << '\n';
		cout << y.first << ' ' << y.second << endl;
	}
	string s; cin >> s;

	for(int i = 0; i < tmp.size(); i++){
		pair<int, int> y = tmp[i];
		if(s[i] == '0'){
			flg[y.first] ++;
			flg[y.second + 1] --;
		}
		if(s[i] == '1'){
			flg[1] ++;
			flg[y.first] --;
			flg[y.second + 1] ++;
		}
	}
	for(int i = 1; i <= n; i++){
		flg[i] += flg[i - 1];
		if(!flg[i]){
			// cerr << "??\n";
			cout << i << endl;
		}
	}
	return 0;
}	