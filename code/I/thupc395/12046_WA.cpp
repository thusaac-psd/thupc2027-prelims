#include <bits/stdc++.h>
#define ll __int128
using namespace std;
uint8_t buf[1<<20],*p1,*p2;
#define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<20,stdin)),*p1++)
inline int rd(){
	int res=0;
	int f=1;
	char ch=gc();
	while(!isdigit(ch)){
		if(ch=='-')f=-f;
		ch=gc();
	}
	while(isdigit(ch)){
		res=(res<<3)+(res<<1)+(ch^48);
		ch=gc();
	}
	return res*f;
}
inline void wt(int x){
	if(x<0)putchar('-'),x=-x;
	if(x>9)wt(x/10);
	putchar(x%10+'0');
	return ;
}
#define y1 YYY

int t;
ll x1, x2, y1, y2, x3, y3, x4, y4, x5, y5, x6, y6;
pair<ll,ll>a[10],b[10];
bool chk(){
    a[1]={x2-x1,y2-y1};
    a[2]={x3-x2,y3-y2};
    a[3]={x1-x3,y1-y3};
    b[1]={x5-x4,y5-y4};
    b[2]={x6-x5,y6-y5};
    b[3]={x4-x6,y4-y6};
    for(int i=1;i<=3;i++){
        if(a[i].first!=b[i].first||a[i].second!=b[i].second)return false;
    }
    return true;
}
ll get(ll x,ll y,ll xx,ll yy){
    return x*yy-xx*y;
}
bool ck(){
    ll ax=x2-x1,ay=y2-y1;
    ll bx=x3-x1,by=y3-y1;
    ll wx=x4-x1,wy=y4-y1;
    ll d=get(ax,ay,bx,by);
    ll nu=get(wx,wy,bx,by);
    ll nv=get(ax,ay,wx,wy);
    if(nu%d!=0||nv%d!=0)return false;
    ll u=nu/d;
    ll v=nv/d;
    return (u-v)%3==0;
}
signed main() {
	// ios::sync_with_stdio(0);
	// cin.tie(0);
	// cout.tie(0);
	cin >> t;
	while (t--) {
        x1=rd();y1=rd();
        x2=rd();y2=rd();
        x3=rd();y3=rd();
        x4=rd();y4=rd();
        x5=rd();y5=rd();
        x6=rd();y6=rd();
		if(chk()&&ck())cout<<"Yes\n";
        else cout<<"No\n";
	}
}