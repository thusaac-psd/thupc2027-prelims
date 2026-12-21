#include<bits/stdc++.h>
#define ll long long
#define rep(i,l,r) for(int i=l;i<=r;i++)
using namespace std;

const int N=1e5+5;

int n,m;
int l[N],r[N];
char s[N];
int d[N];

int main() {
	cin>>n;
	m=(n+1)/2;
	cout<<m<<endl;
	rep(i,1,n/2) cout<<(l[i]=i)<<' '<<(r[i]=i+n/2-1)<<endl,cout.flush();
	if(n&1) cout<<(l[m]=m)<<' '<<(r[m]=m+n/2-1)<<endl,cout.flush();
	scanf("%s",s+1);
	int L=1,R=n;
	rep(i,1,m)
		if(s[i]=='1') L=max(L,l[i]),R=min(R,r[i]);
	rep(i,1,m) {
		if(s[i]=='1') continue;
		d[l[i]]++,d[r[i]+1]--;
	}
	rep(i,1,n) d[i]+=d[i-1];
	rep(i,1,n) {
		if(!(i>=L and i<=R)) continue;
		if(d[i]) continue;
		cout<<i,cout.flush();
		return 0;
	}
	return 0;
}