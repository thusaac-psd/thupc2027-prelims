#include<bits/stdc++.h>
#define int long long
using namespace std;
int n;
string str;
void solve(){
	cin>>n;
	int len=n/2;
	cout<<(n+1)/2<<endl;
	for(int i=1;i<=(n+1)/2;i++){
		cout<<i<<" "<<i+len-1<<endl;
	}
	cin>>str;
	for(int i=0;i<(n+1)/2;i++){
		if(i>0 && str[i]!=str[i-1]){
			if(str[i]=='0'){
				cout<<(i-1)+1<<endl;
				return;
			}
			else{
				cout<<(i+len-1)+1<<endl;
				return;
			}
		}
	}
	if(str[0]=='1'){
		cout<<len<<endl;
	}
	else cout<<n<<endl;
}
signed main(){
    ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	int T=1;
	// cin>>T;
	while(T--) solve();
	return 0;
}
