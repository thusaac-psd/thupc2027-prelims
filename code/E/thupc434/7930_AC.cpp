#include<bits/stdc++.h>
typedef long long ll;
const ll N=1e6+5,mod=1e9+7,inf=(1ll<<60);
using namespace std;
ll n,m,ans;
char a[N];
int main(){
	cin>>n;
		m=((n+1)>>1);
		cout<<m<<endl<<flush;
		for(int i=2;i<=m;i++){
	        cout<<i<<' '<<n-i+1<<endl;
		}
		cout<<1<<' '<<m<<endl;	
		cin>>(a+1);
		for(int i=1;i<m;i++){
			if(a[i]=='0'){
				ans=i;
				break;
			}
		}
		if(!ans)ans=m;
		if(a[m]=='0')ans=n-ans+1;
		cout<<ans;
}
     