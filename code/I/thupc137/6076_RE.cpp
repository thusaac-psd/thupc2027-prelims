#include<bits/stdc++.h>
#define int long long
using namespace std;
int a[3],b[3],c[3],d[3],yes;
void check() {
	for(int i=0; i<3; i++)
		if(a[i]-a[0]!=c[i]-c[0] || b[i]-b[0]!=d[i]-d[0])
			return;
	int X=c[0]-a[0], Y=d[0]-b[0];
	int x1=a[0]+a[1]-2*a[2], y1=b[0]+b[1]-2*b[2];
	int x2=a[1]+a[2]-2*a[0], y2=b[1]+b[2]-2*b[0];
	if(x1*y2-y1*x2) {
		if((Y*x1-X*y1)%(x1*y2-y1*x2)) return;
		int q=(Y*x1-X*y1)/(x1*y2-y1*x2);
		if((X-x2*q)%x1) return;
		int p=(X-x2*q)/x1;
		yes=1;
	} else {
		if(y1*X!=Y*x1) return;
		if(__gcd(x1,x2)==X) yes=1;
	}
}
void dfs(int dep) {
	check();
	if(dep>3) return;
	for(int i=0; i<3; i++) {
		int j=0;
		while(j==i) j++;
		int k=j+1;
		while(k==i) k++;
		a[i]=a[j]+a[k]-a[i], b[i]=b[j]+b[k]-b[i];
		dfs(dep+1);
		a[i]=a[j]+a[k]-a[i], b[i]=b[j]+b[k]-b[i];
		if(yes) return;
	}
}
void ATRI() {
	for(int i=0; i<3; i++) cin>>a[i]>>b[i];
	for(int i=0; i<3; i++) cin>>c[i]>>d[i];
	yes=0, dfs(1);
	cout<<(yes?"Yes\n":"No\n");
}
signed main() {
	ios::sync_with_stdio(0), cin.tie(0);
	int T;
	cin>>T;
	while(T--) ATRI();
}