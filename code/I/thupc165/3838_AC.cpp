#include<bits/stdc++.h>
#define y1 jcsscoejf
#define int long long
using namespace std;

int T; 
int x1[3],y1[3],x2[3],y2[3];

pair<bool,int>calc(int x,int y){
	x-=x1[0];y-=y1[0];
	int fm=x1[1]*y1[2]-x1[2]*y1[1];
	if((x*y1[2]-y*x1[2])%fm)return make_pair(0,1);
	if((y*x1[1]-x*y1[1])%fm)return make_pair(0,1);
	return make_pair(1,(x*y1[2]-y*x1[2])/fm-(y*x1[1]-x*y1[1])/fm);
}

signed main(){
	cin.tie(0)->sync_with_stdio(0);
	cin>>T;
	while(T--){
		for(int i=0;i<3;i++)cin>>x1[i]>>y1[i];
		for(int i=0;i<3;i++)cin>>x2[i]>>y2[i];
		if(abs((x1[1]-x1[0])*(y1[2]-y1[0])-(x1[2]-x1[0])*(y1[1]-y1[0]))!=abs((x2[1]-x2[0])*(y2[2]-y2[0])-(x2[2]-x2[0])*(y2[1]-y2[0]))){
			cout<<"No\n";continue;
		}
		x1[1]-=x1[0];x1[2]-=x1[0];y1[1]-=y1[0];y1[2]-=y1[0];
		pair<bool,int>a[3];for(int i=0;i<3;i++)a[i]=calc(x2[i],y2[i]);
		if(!a[0].first||!a[1].first||!a[2].first){cout<<"No\n";continue;}
		if(a[0].second%3==0&&(a[1].second%3+3)%3==1&&(a[2].second%3+3)%3==2)cout<<"Yes\n";
		else cout<<"No\n";
	}
	return 0;
}
