#include<bits/stdc++.h>
#define int long long
#define rd read()
#define gc pa == pb && (pb = (pa = buf) + fread(buf, 1, 100000, stdin), pa == pb) ? EOF : *pa++
using namespace std;
static char buf[100000], * pa(buf), * pb(buf);
inline int read(){
	register int x=0,ss=1,s=gc;
	while(!isdigit(s)&&s!='-')s=gc;
	if(s=='-')ss=-1,s=gc;
	while(isdigit(s))x=(x<<1)+(x<<3)+(s^48),s=gc;
	return ss*x;
}
const int N=300005;
int n,m,k,ql[N],qr[N],t[N];
signed main(){
	cin>>n;
	ql[++m]=1,qr[m]=(n+1)/2;
	int l=qr[m],r=qr[m]+1;
	for(;l>1||r<n;--l,++r)ql[++m]=l,qr[m]=r;
	cout<<m<<endl;
	for(int i=1;i<=m;++i)cout<<ql[i]<<' '<<qr[i]<<endl;
	string S;cin>>S;int al=1,ar=n;
	for(int i=1;i<=m;++i)
		if(S[i-1]=='1')al=max(al,ql[i]),ar=min(ar,qr[i]);
		else ++t[ql[i]],--t[qr[i]+1];
	for(int i=1;i<=n;++i)t[i]+=t[i-1];
	for(int i=al;i<=ar;++i)if(!t[i])return cout<<i<<endl,0;
	return 0;
}