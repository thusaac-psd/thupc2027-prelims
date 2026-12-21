#include<bits/stdc++.h>
#define PII pair<int,int>
#define fi first
#define se second
#define int long long
using namespace std;
int T,cnt,cnt2,xa,xb,ya,yb,cx[10],dx[10];
pair<int,int> ax[10],bx[10];
bool cmp(PII a,PII b){
	if(a.fi!=b.fi) return a.fi<b.fi;
	return a.se<b.se;
}
signed main(){
	cin>>T;
	while(T--){
//		memset(ax,0,sizeof(ax));
//		memset(bx,0,sizeof(bx));
		int a,b,c,d,e,f;
		cin>>a>>b>>c>>d>>e>>f;
		xa=a;ya=b;
		ax[1].fi=c-a;
		ax[2].fi=e-c;
		ax[3].fi=a-e;
		ax[1].se=d-b;
		ax[2].se=f-d;
		ax[3].se=b-f;
		cx[1]=a-b;cx[2]=c-d;cx[3]=e-f;
		cin>>a>>b>>c>>d>>e>>f;
		xb=a,yb=b;
		//x2[1]=a,x2[2]=c,x2[3]=e;
		//y2[1]=b,y2[2]=d,y2[3]=f;
//		y[1]=a,y[2]=c
		bx[1].fi=c-a;
		bx[2].fi=e-c;
		bx[3].fi=a-e;
		bx[1].se=d-b;
		bx[2].se=f-d;
		bx[3].se=b-f;
		dx[1]=a-b;dx[2]=c-d;dx[3]=e-f;
		sort(ax+1,ax+1+3);
		sort(bx+1,bx+1+3);
		sort(cx+1,cx+1+3);
		sort(dx+1,dx+1+3);
//		sort(x1+1,x1+1+3);
//		sort(x2+1,x2+1+3);
//		sort(y1h+1,y1h+1+3);
//		sort(y2+1,y2+1+3);
		bool fl=1;
		int d1=0,d2=0;
		for(int i=1;i<=3;i++){
			if(ax[i].fi!=bx[i].fi||ax[i].se!=bx[i].se){
				fl=0;
			}
			d1=__gcd(d1,ax[i].fi);
			d2=__gcd(d2,ax[i].se);
//			cout<<x1[i]<<" "<<x2[i]<<endl
		}
		if(xa%d1!=xb%d1||ya%d2!=yb%d2){
			fl=0;
		}
		for(int i=1;i<=3;i++){
			if(cx[i]!=dx[i]) fl=0;
		}
		if(fl){
			cout<<"Yes\n";
		}
		else cout<<"No\n";
		cnt=cnt2=0;
	}
	return 0;
}