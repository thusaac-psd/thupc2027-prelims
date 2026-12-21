

#include <bits/stdc++.h>

using namespace std;

//#define int long long
#define maxn 2000005

int _n,_t;
string s1,s2,_ans;
int _num[105][2];


signed main(){
	cin >> _t;
	while(_t--){
		cin >> s1 >> s2;
		memset(_num,0,sizeof(_num));
		for(int i = 0;i < int(s1.size());i++){
			_num[s1[i]-'a'][0]^=1;
		}
		for(int i = 0;i < int(s2.size());i++){
			_num[s2[i]-'a'][1]^=1;
		}
		bool fg = 1;
		for(int i = 0;i < 26;i++){
			if(_num[i][0]!=_num[i][1]){
				fg = 0;
			}
		}
		_ans+=(fg+'0');
	}
	cout << _ans;
	return 0;
}