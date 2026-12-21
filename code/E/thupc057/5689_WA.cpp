#include<bits/stdc++.h>
#define int long long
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
void ins(int l,int r) {++top,L[top]=l,R[top]=r;}
void add(int l,int r) {if(r-l==2) ins(l,l);}
void bld(int l,int r){
	if(r-l<3) return add(l,r);
	int mid=(l+r)>>1,ml=(l+mid)>>1,mr=(r+mid+1)>>1;
	ins(ml+1,mr); bld(l,mid),bld(mid+1,r);
}
int res[N];
int tr[N];
void upd(int pl,int pr,int u=1,int l=1,int r=n){
	if(pl>pr||tr[u]) return;
	if(pl<=l&&r<=pr) return tr[u]=1,void();
	int mid=(l+r)>>1;
	if(pl<=mid) upd(pl,pr,u<<1,l,mid);
	if(mid<pr) upd(pl,pr,u<<1|1,mid+1,r);
}
int calc(int u=1,int l=1,int r=n){
	if(l==r) return l;
	if(tr[u]) return 0;
	int mid=(l+r)>>1,res=0;
	res|=calc(u<<1,l,mid);
	if(res) return res;
	return calc(u<<1|1,mid+1,r);
}
void Lain(){
	cin>>n;
	if(n==2) cout<<"1\n1 1\n";
	else if(n==3) cout<<"2\n1 2\n2 3\n";
	else{
		int mid=n>>1;
		int ml=(1+mid)>>1,mr=(mid+1+n)>>1;
		ins(1,mid),ins(ml+1,mr); bld(1,mid),bld(mid+1,n);
	}
	cout<<top<<"\n";
	for(int i=1;i<=top;i++) cout<<L[i]<<" "<<R[i]<<"\n";
	cout.flush();
	string s; cin>>s;
	for(int i=1;i<=n;i++)
		if(s[i-1]=='1') upd(1,L[i]-1),upd(R[i]+1,n);
		else upd(L[i],R[i]); cout<<calc();
	return;
}
signed main(){
	ios::sync_with_stdio(0); cin.tie(0);
	while(T--) Lain();
	return 0;
}


