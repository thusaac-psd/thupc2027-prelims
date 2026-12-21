#include<bits/stdc++.h>
#define debug() cout<<"_Liyx_ is tangwang"<<endl
#define endl '\n'
using namespace std;

int T;
string a, b;
int mk[30], cnt[30];

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	
	cin >> T;
	while(T --){
		memset(mk, 0, sizeof mk);
		memset(cnt, 0, sizeof cnt);
		cin >> a >> b;
		for(int i = 0; i < a.length(); i ++) mk[a[i] - 'a'] ++;
		for(int i = 0; i < b.length(); i ++) cnt[b[i] - 'a'] ++;
		bool flag = true;
		for(int i = 0; i < 26; i ++){
			if(mk[i] % 2 != cnt[i] % 2){
				cout << 0;
				flag = false;
				break;
			}
		} 
		if(flag) cout << 1;
	}

	return 0;
}