#include<bits/stdc++.h>
#define int long long
using namespace std;

namespace Firefly{
	
	int n;
	int tot;
	const int N=1e5+10;
	int l[N],r[N];
	
	string f(int x){
		string ret;
		for(int i=1;i<=tot;i++)
		if(x>=l[i]&&x<=r[i])ret+='1';
		else ret+='0';return ret;
	}

	void main(){
		cin>>n;
		if(n&1){
			int t=n/2;
			for(int i=1;i<=t+1;i++){
				++tot;
				l[tot]=i;
				r[tot]=i+t;
			}
		}
		else{
			int t=(n-1)/2;
			for(int i=1;i<=t+1;i++){
				++tot;
				l[tot]=i;
				r[tot]=i+t;
			}
		}
		cout<<tot<<endl;
		for(int i=1;i<=tot;i++)cout<<l[i]<<' '<<r[i]<<endl;
		string str;cin>>str;
		if(str.find('1')==string::npos){
			cout<<n<<endl;
			return;
		}
		if(str[0]=='1'){
			int ans=0;
			for(char c:str)if(c=='1')ans++;
			cout<<ans<<endl;
		}
		else{
			int ans=tot;
			for(char c:str)if(c=='0')ans++;
			cout<<ans<<endl;
		}
	}
}

signed main(){
//	ios::sync_with_stdio(false);
//	cin.tie(0),cout.tie(0);
	Firefly::main();
	return 0;
}


