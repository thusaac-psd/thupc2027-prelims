#include<bits/stdc++.h>
using namespace std;
#define se second
#define fi first
#define eb emplace_back
#define pb push_back
#define lowbit(x) (x&(-x))
#define popcount(x) __builtin_popcount(x)
#define cpy(a,b,n) memcpy(a,b,(n)<<2)
#define clr(a,n) memset(a,0,(n)<<2)
typedef long long ll;
constexpr int N=100005;
ll x[3],y[3],u,v,uu[3],vv[3],a[3],b[3];
__int128 c[3];
bool fl;
void calc(const int i,ll u,ll v)
{
	u-=x[2],v-=y[2];
	ll d=x[0]*y[1]-y[0]*x[1];
	//cerr<<d<<endl;
	if((y[1]*u-x[1]*v)%d||(y[0]*u-x[0]*v)%d)
		fl=0;
	a[i]=(y[1]*u-x[1]*v)/d,b[i]=-(y[0]*u-x[0]*v)/d;//,cerr<<a[i]<<' '<<b[i]<<endl;
}
ll dis(const int i,const int j)
{
	if(a[i]>a[j]&&b[i]>b[j])
		return 3;
	if(a[i]<a[j]&&b[i]<b[j])
		return 3;
	return llabs(a[i]-a[j])+llabs(b[i]-b[j]);
}
bool det()
{
	for(int i=0;i<3;++i)
		if(((a[i]-b[i])%3+3)%3!=(i+1)%3)
			return 0;
	return dis(2,1)+dis(2,0)+dis(0,1)<=4;
}
void solve()
{
	fl=1;
	for(int i=0;i<3;++i)
		cin>>x[i]>>y[i];
	x[0]-=x[2],x[1]-=x[2],y[1]-=y[2],y[0]-=y[2];
	for(int i=0;i<3;++i)
		cin>>u>>v,uu[i]=u,vv[i]=v,calc(i,u,v);
	uu[0]-=uu[2],uu[1]-=uu[2],vv[0]-=vv[2],vv[1]-=vv[2];
	if(fl&&uu[0]*vv[1]-vv[0]*uu[1]&&det())
		cout<<"Yes\n";
	else
		cout<<"No\n";
}
int main()
{
//	freopen(".in","r",stdin);
//	freopen(".out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	int T;
	cin>>T;
	while(T--)
		solve();
	return 0;
}