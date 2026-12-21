#include<bits/stdc++.h>
using namespace std;
int main(){
	ios::sync_with_stdio(0); cin.tie(0);
	int t; cin>>t;
	while(t--){
		int n; cin>>n;
		int ans=0;
		for(int i=1;i<=n;i++){
			int x; cin>>x;
			if(i==1||i==n){
				if(x==i) ans++;
			}else{
				if(x>1&&x<n) ans++;
			}
		}
		cout<<ans<<'\n';
	}
	return 0;
}
