#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=2000005;
int t,n,ans[N],a[N],s[N];
char ss[N];
int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);cin>>t;
	while(t--){
		cin>>n>>ss;
		for(int i=1;i<=n;i++){
			a[i]=0;s[i]=ss[i-1]-'0';
		}
		int cnt=0;
		for(int i=1;i<=n;i++){
			if(s[i]!=a[i]){
				int p=i+1;
				int x=a[i];
				while(a[p]!=x&&p<=n)p++;
				if(p<=n){
					ans[++cnt]=p;
					a[i]^=1,a[p]^=1;
					p++;
					while(a[p]!=x&&p<=n)p++;
					a[p]^=1;
				}
			}
		}
		bool ok=1;
		for(int i=1;i<=n&&ok;i++){
			if(s[i]!=a[i]){
				ok=0;
			}
		}
		if(!ok){
			cout<<"-1\n";
		}
		else{
			cout<<cnt<<"\n";
			for(int i=1;i<=cnt;i++){
				cout<<ans[i]<<" ";
			}
			cout<<"\n";
		}
	}
	return 0;
} 