//奇跡を信じて，願いを叶えて
#include<bits/stdc++.h>
using namespace std;
#define int long long
#define double long double
#define uint unsigned long long
#define Air
namespace io{
	inline int read(){
		int f = 1, t = 0; char ch = getchar();
		while(ch < '0' || ch > '9'){if(ch == '-') f = -f; ch = getchar();}
		while(ch >= '0' && ch <= '9'){t = t * 10 + ch - '0'; ch = getchar();}
		return t * f;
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
	int val = (n / 8);
	tmp.clear();
	for(int i = 1; i <= val; i++){
		tmp.push_back({1 + (i - 1) * 8, 3 + (i - 1) * 8});
		tmp.push_back({4 + (i - 1) * 8, 7 + (i - 1) * 8});
		tmp.push_back({3 + (i - 1) * 8, 5 + (i - 1) * 8});
		tmp.push_back({2 + (i - 1) * 8, 8 + (i - 1) * 8});
	}
	int op = (n % 8);
	if(op == 2){
		tmp.push_back({1 + val * 8, 1 + val * 8});
	}
	if(op == 3){
		tmp.push_back({1 + val * 8, 2 + val * 8});
		tmp.push_back({2 + val * 8, 3 + val * 8});
	}
	if(op == 4){
		tmp.push_back({1 + val * 8, 2 + val * 8});
		tmp.push_back({2 + val * 8, 3 + val * 8});
	}
	if(op == 5){
		tmp.push_back({1 + val * 8, 3 + val * 8});
		tmp.push_back({2 + val * 8, 4 + val * 8});
		tmp.push_back({3 + val * 8, 3 + val * 8});
	}
	if(op == 6){
		tmp.push_back({1 + val * 8, 3 + val * 8});
		tmp.push_back({2 + val * 8, 5 + val * 8});
		tmp.push_back({3 + val * 8, 4 + val * 8});
	}
	if(op == 7){
		tmp.push_back({1 + val * 8, 3 + val * 8});
		tmp.push_back({4 + val * 8, 7 + val * 8});
		tmp.push_back({3 + val * 8, 5 + val * 8});
		tmp.push_back({2 + val * 8, 7 + val * 8});
	}
	cout << tmp.size() << endl;
	for(auto y: tmp){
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
			cout << i << endl;
		}
	}
	return 0;
}	