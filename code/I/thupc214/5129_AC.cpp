#include<iostream>
#include<algorithm>
using namespace std;
int t,a11,a[3][2],b[3][2],pd;
pair<int,int> fa[3],fb[3];
int chk(int z1,int z2,int a1,int b1,int a2,int b2){
	long long x,y;
	if((1ll*a2*z2-1ll*b2*z1)%(1ll*a2*b1-1ll*a1*b2)==0)
		x=(1ll*a2*z2-1ll*b2*z1)/(1ll*a2*b1-1ll*a1*b2);
	else
		return 0;
	if((1ll*a1*z2-1ll*b1*z1)%(1ll*a1*b2-1ll*a2*b1)==0)
		y=(1ll*a1*z2-1ll*b1*z1)/(1ll*a1*b2-1ll*a2*b1);
	else
		return 0;
	return (x-y)%3==0;
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>t;
	while(t--){
		for(int i=0;i<3;i++)
			cin>>a[i][0]>>a[i][1];
		for(int i=0;i<3;i++)
			cin>>b[i][0]>>b[i][1];
		for(int i=0;i<3;i++){
			fa[i]={a[(i+1)%3][0]-a[i][0],a[(i+1)%3][1]-a[i][1]};
			if(fa[i]<make_pair(-fa[i].first,-fa[i].second))
				fa[i]={-fa[i].first,-fa[i].second};
		}
		for(int i=0;i<3;i++){
			fb[i]={b[(i+1)%3][0]-b[i][0],b[(i+1)%3][1]-b[i][1]};
			if(fb[i]<make_pair(-fb[i].first,-fb[i].second))
				fb[i]={-fb[i].first,-fb[i].second};
		}
		sort(fa,fa+3);
		sort(fb,fb+3);
		pd=1;
		for(int i=0;i<3;i++)
			if(fa[i]!=fb[i])
				pd=0;
		for(int i=0;i<3;i++)
			if(!chk(b[i][0]-a[i][0],b[i][1]-a[i][1],a[(i+1)%3][0]-a[i][0],a[(i+1)%3][1]-a[i][1],a[(i+2)%3][0]-a[i][0],a[(i+2)%3][1]-a[i][1]))
				pd=0;
		if(pd)
			cout<<"Yes\n";
		else
			cout<<"No\n";
	}
}