//我坐好了
#pragma GCC optimize("Ofast")
#pragma GCC optimize("unroll-loops")
#pragma GCC optimize("inline")
#pragma GCC optimize("-ffast-math")
#pragma GCC optimize("-falign-loops")
#pragma GCC optimize("-funroll-loops") 
#pragma GCC optimize("-fstrict-aliasing")
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=4e6+10;
int rev[N],pre[N],suf[N],n,a[N];
int solve(int k){
	int ans=0;
	int len=(1<<k);
	for(int i=1;i<len;i++)
		rev[i]=(rev[i>>1]>>1)|((i&1)<<k-1);
	for(int i=1;i+len-1<=n;i++){
		int cnt=pre[i-1]+suf[i+len];
		for(int j=0;j<len;j++)
			cnt+=(i+j==a[i+rev[j]]);
		ans=max(ans,cnt);
	}
	return ans;
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	int T;
	cin>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<=n;i++)
			cin>>a[i];
		suf[n+1]=0;
		for(int j=1;j<=n;j++)
			pre[j]=pre[j-1]+(a[j]==j);
		for(int j=n;j>=1;j--)
			suf[j]=suf[j+1]+(a[j]==j);
		int ans=pre[n];
		for(int k=0;(1<<k)<=n;k++)
			ans=max(ans,solve(k));
		cout<<ans<<'\n';
	}
	return 0;
}