#include<bits/stdc++.h>
#define int long long
using namespace std;

namespace Firefly{
	
	int n;
	int cnt[500];
	string x,y;

	void main(){
		cin>>x>>y;
		for(int i='a';i<='z';i++)cnt[i]=0;
		for(char c:x)++cnt[c];
		for(char c:y)++cnt[c];
		bool flag=1;
		 for(int i='a';i<='z';i++)flag&=(cnt[i]%2==0);
		 cout<<flag;
	}
}

signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	int T;cin>>T;while(T--)
	Firefly::main();
	return 0;
}


