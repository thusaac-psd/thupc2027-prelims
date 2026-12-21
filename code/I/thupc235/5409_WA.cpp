#include<bits/stdc++.h>
#define PII pair<int,int>
#define fi first
#define se second
#define int long long
using namespace std;
int T,cnt,cnt2,x1[100010],y1h[100010],x2[10010],y2[10010];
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
		x1[1]=a,x1[2]=c,x1[3]=e;
		y1h[1]=b,y1h[2]=d,y1h[3]=f;
		ax[1].fi=c-a;
		ax[2].fi=e-c;
		ax[3].fi=a-e;
		ax[1].se=d-b;
		ax[2].se=f-d;
		ax[3].se=b-f;
		cin>>a>>b>>c>>d>>e>>f;
		x2[1]=a,x2[2]=c,x2[3]=e;
		y2[1]=b,y2[2]=d,y2[3]=f;
//		y[1]=a,y[2]=c
		bx[1].fi=c-a;
		bx[2].fi=e-c;
		bx[3].fi=a-e;
		bx[1].se=d-b;
		bx[2].se=f-d;
		bx[3].se=b-f;
		sort(ax+1,ax+1+3);
		sort(bx+1,bx+1+3);
		sort(x1+1,x1+1+3);
		sort(x2+1,x2+1+3);
		sort(y1h+1,y1h+1+3);
		sort(y2+1,y2+1+3);
		bool fl=1;
		for(int i=1;i<=3;i++){
			if(ax[i].fi!=bx[i].fi||ax[i].se!=bx[i].se){
				fl=0;
			}
//			cout<<x1[i]<<" "<<x2[i]<<endl;
			if(i==1){
				if(abs(x1[i]-x2[i])%2==1||abs(y1h[i]-y2[i])%2==1||abs(x1[i]-x2[i])/2!=abs(y1h[i]-y2[i])/2){
					fl=0;
				}				
			}

		}
		if(fl){
			cout<<"Yes\n";
		}
		else cout<<"No\n";
		cnt=cnt2=0;
	}
	return 0;
}