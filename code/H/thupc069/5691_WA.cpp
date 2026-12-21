#include<bits/stdc++.h>
using namespace std;
#define ll long long
const ll MAXN=2000000,inf=0x3f3f3f3f3f3f3f;
ll a[MAXN+5],sum[MAXN+5],ea[MAXN+5],eb[MAXN+5];
ll ans;
vector<ll> E[MAXN+5];
ll dfs(ll h,ll fa){	//return the answer of h's sons
					//for h itself record the answer in ea eb
//	cout<<h<<" "<<fa<<"A\n";
	sum[h]=0;
	vector<ll> A,B;
	ll tot=0;
	for(auto x:E[h]){
		if(x!=fa){
			tot++;
			sum[h]+=dfs(x,h);
			A.push_back(ea[x]);
			B.push_back(eb[x]);
		}
	}
	if(tot==0){
		if(a[h]>0) eb[h]=a[h];
		else ea[h]=-a[h];
		return 0;
	}
	sort(A.begin(),A.end());
	sort(B.begin(),B.end());
	if(tot>1){
		ea[h]=A[A.size()-2];
		eb[h]=B[B.size()-2];
	}
	ll ls=a[h]+ea[h]-eb[h];
	if(ls>0) eb[h]+=ls;
	else ea[h]-=ls;
	if(A[A.size()-1]>ea[h]) sum[h]+=(A[A.size()-1]-ea[h]);
	if(B[B.size()-1]>eb[h]) sum[h]+=(B[B.size()-1]-eb[h]);
//	cout<<h<<" "<<ea[h]<<" "<<eb[h]<<" "<<sum[h]<<"\n";
	return sum[h];
}
void work(){
	ll n;cin>>n;ans=inf;
	for(ll i=1;i<=n;i++) cin>>a[i];
	for(ll i=1;i<n;i++){
		ll u,v;cin>>u>>v;
		E[u].push_back(v);E[v].push_back(u);
	}
	ans=dfs(1,0);
//	cout<<"GOT!\n";
	cout<<ans+ea[1]+eb[1]<<"\n";
	for(ll i=1;i<=n;i++) E[i].clear();
	for(ll i=1;i<=n;i++) ea[i]=eb[i]=0;
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	ll T;
	cin>>T;
	while(T--) work();
	return 0;
}