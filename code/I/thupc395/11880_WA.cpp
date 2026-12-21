#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define y1 YYY

ll t, x1, x2, y1, y2, x3, y3, x4, y4, x5, y5, x6, y6;
pair<int,int>a[10],b[10];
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
    if(nu%d!=0||nv%d!= 0)return false;
    ll u=nu/d;
    ll v=nv/d;
    return (u-v)%3==0;
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin >> t;
	while (t--) {
		cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3 >> x4 >> y4 >> x5 >> y5 >> x6 >> y6;
		if(chk()&&ck())cout<<"Yes\n";
        else cout<<"No\n";
	}
}