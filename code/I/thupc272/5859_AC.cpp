#include <bits/stdc++.h>
#define int long long
using namespace std;

namespace tymxz{
	struct stu{
		int x,y;
		stu operator - (stu z){
			return (stu){x-z.x,y-z.y};
		}
	}a[3],b[3];
	bool fl=0;
	stu solve(stu a,stu b,stu c){
		int w=a.x*b.y-b.x*a.y;
		int x=c.x*b.y-c.y*b.x;
		int y=c.y*a.x-c.x*a.y;
		if(x%w!=0||y%w!=0) fl=1;
		return (stu){x/w,y/w};
	}
	const int inf=0x3f3f3f3f3f3f3f3f;
	void subt(){
		for(int i=0;i<3;i++){
			cin>>a[i].x>>a[i].y;
		}
		for(int i=0;i<3;i++){
			cin>>b[i].x>>b[i].y;
		}
		for(int i=1;i<3;i++) a[i]=a[i]-a[0];
		for(int i=0;i<3;i++) b[i]=b[i]-a[0];
		fl=0;
		for(int i=0;i<3;i++){
			b[i]=solve(a[1],a[2],b[i]);
		}
		if(fl){
			cout<<"No"<<endl;
			return;
		}
		int mnx=inf,mny=inf,mxx=-inf,mxy=-inf;
		for(int i=0;i<3;i++){
			//cout<<b[i].x<<" "<<b[i].y<<endl;
			int c=((b[i].x-b[i].y)%3+3)%3;
			if(c!=i) fl=1;
			mnx=min(mnx,b[i].x);
			mxx=max(mxx,b[i].x);
			mny=min(mny,b[i].y);
			mxy=max(mxy,b[i].y);
        }
		if(fl){
			cout<<"No"<<endl;
			return;
		}
		if(mxx-mnx>1||mxy-mny>1){
			cout<<"No"<<endl;
			return;
		}
		cout<<"Yes"<<endl;
	}
}
int T;
signed main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>T;
	while(T--) tymxz::subt();
	return 0;
}
