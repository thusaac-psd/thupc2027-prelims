#include<bits/stdc++.h>
#define x first
#define y second
using namespace std;
const int N=2e6+10,mod=998244353;
typedef pair<int,int> pii;
typedef long long ll;
/*

*/
int C,T=1;
int n,top,L[N],R[N];
int tr[N];
void upd(int pl,int pr,int u=1,int l=1,int r=n){
	if(pl>pr||tr[u]) return;
	if(pl<=l&&r<=pr) return tr[u]=1,void();
	int mid=(l+r)>>1;
	if(pl<=mid) upd(pl,pr,u<<1,l,mid);
	if(mid<pr) upd(pl,pr,u<<1|1,mid+1,r);
}
int calc(int u=1,int l=1,int r=n){
	if(tr[u]) return 0;
	if(l==r) return l;
	int mid=(l+r)>>1,res=0;
	res|=calc(u<<1,l,mid);
	if(res) return res;
	return calc(u<<1|1,mid+1,r);
}
void Lain(){
	cin>>n;
	for(int l=1,r=n/2;r<n;l++,r++) ++top,L[top]=l,R[top]=r;
	cout<<top<<"\n";
	for(int i=1;i<=top;i++) cout<<L[i]<<" "<<R[i]<<"\n";
	cout.flush();
	string s; cin>>s;
	for(int i=1;i<=top;i++)
		if(s[i-1]=='1') upd(1,L[i]-1),upd(R[i]+1,n);
		else upd(L[i],R[i]); cout<<calc();
	return;
}
signed main(){
	while(T--) Lain();
	return 0;
}


