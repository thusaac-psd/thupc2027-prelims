#include<bits/stdc++.h>
#define int long long
//#define OI
#define lowbit(x) (x&(-x))
using namespace std;

signed main(){
	ios_base::sync_with_stdio(0);cin.tie(0);
	int T;cin>>T;
	while(T--){
		int x0,x1,x2,y0,y1,y2;
		cin>>x0>>y0>>x1>>y1>>x2>>y2;
		int ax=x1-x0,ay=y1-y0,bx=x2-x1,by=y2-y1;
		int dt=ax*by-ay*bx;
		int r[3],c[3];
		bool fl=true;
		for(int i=0;i<3;i++){
			int px,py;cin>>px>>py;
			px-=x0;py-=y0;
			int nr=px*by-py*bx;
			int nc=ax*py-ay*px;
			if(nr%dt!=0||nc%dt!=0){
				fl=false;
			}
			r[i]=nr/dt;
			c[i]=nc/dt;
			if((r[i]+c[i]-i)%3!=0){
				fl=false;
			}
		}
		for(int i=0;fl&&(i<3);i++){
			int nx=(i+1)%3;
			int dr=r[nx]-r[i];
			int dc=c[nx]-c[i];
			if(abs(dc)>1||abs(dr)>1||abs(dr-dc)>1){
				fl=false;break;
			}
		}cout<<(fl?"Yes":"No")<<'\n';
	}
	return 0;
}