#include<bits/stdc++.h>
#define N 100005
using namespace std;
namespace shan{
	int n;
	char f[N];
	signed main(){
		cin>>n;
		int len=(n+1)/2;
		cout<<len<<'\n';
		for(int i=1;i<=len;i++)
			cout<<i<<' '<<i+len-1<<'\n';
		cout.flush();
		for(int i=1;i<=len;i++)cin>>f[i];
		if(f[1]=='1'){
			for(int i=1;i<=len;i++)
				if(f[i]!='1'){cout<<i-1;return 0;}
			cout<<len;
		}else{
			for(int i=1;i<=len;i++)
				if(f[i]=='1'){cout<<i+len-1;return 0;}
			cout<<n;
		}
		return 0;
	}
}
signed main(){
	ios::sync_with_stdio(false);cin.tie(0);
	shan::main();
	return 0;
}