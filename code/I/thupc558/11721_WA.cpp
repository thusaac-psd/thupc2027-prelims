#include<bits/stdc++.h>
#define ll long long
using namespace std;
struct DATA {
	ll x,y,id;
}D[3],D2[3];
ll X0,Y0;
bool cmp(DATA a,DATA b) {
	return a.x!=b.x?a.x<b.x:a.y<b.y;
}
__int128 abs(__int128 a) {
	if(a<0)return -a;
	else return a;
}
bool cmp2(DATA a,DATA b) {
	if(a.x==X0&&a.y==Y0)return true;
	else if(b.x==X0&&b.y==Y0)return false;
	return atan((long double)(a.y-Y0)/(a.x-X0))<atan((long double)(b.y-Y0)/(b.x-X0));
}
int main() {
	int T;
	cin>>T;
	while(T--) {
		pair<ll,ll>p[3],p2[3];
		for(int i=0;i<3;i++)cin>>p[i].first>>p[i].second,D[i]=DATA{p[i].first,p[i].second,i};
		for(int i=0;i<3;i++)cin>>p2[i].first>>p2[i].second,D2[i]=DATA{p2[i].first,p2[i].second,i};
		vector<pair<ll,ll>>v,v2;
		for(int i=0;i<3;i++)v.push_back({p[i].first-p[(i+1)%3].first,p[i].second-p[(i+1)%3].second});
		for(int i=0;i<3;i++)v2.push_back({p2[i].first-p2[(i+1)%3].first,p2[i].second-p2[(i+1)%3].second});
		for(int i=0;i<3;i++)if(v[i].first<0||(v[i].first==0&&v[i].second<0))v[i].first*=-1,v[i].second*=-1;
		for(int i=0;i<3;i++)if(v2[i].first<0||(v2[i].first==0&&v2[i].second<0))v2[i].first*=-1,v2[i].second*=-1;
		sort(v.begin(),v.end());
		sort(v2.begin(),v2.end());
		if(v!=v2) {
			cout<<"No\n";
			continue;
		}
		sort(D,D+3,cmp);
		sort(D2,D2+3,cmp);
		if(D[0].x-D[1].x!=D2[0].x-D2[1].x||D[0].y-D[1].y!=D2[0].y-D2[1].y) {
			p[D[0].id].first=(p[(D[0].id+1)%3].first+p[(D[0].id+2)%3].first-p[D[0].id].first);
			p[D[0].id].second=(p[(D[0].id+1)%3].second+p[(D[0].id+2)%3].second-p[D[0].id].second);
			for(int i=0;i<3;i++)D[i]=DATA{p[i].first,p[i].second,i};
			sort(D,D+3,cmp);
	 	}
	 	if(D[1].x-D[2].x!=D2[1].x-D2[2].x||D[1].y-D[2].y!=D2[1].y-D2[1].y) {
			p[D[1].id].first=(p[(D[1].id+1)%3].first+p[(D[1].id+2)%3].first-p[D[1].id].first);
			p[D[1].id].second=(p[(D[1].id+1)%3].second+p[(D[1].id+2)%3].second-p[D[1].id].second);
			for(int i=0;i<3;i++)D[i]=DATA{p[i].first,p[i].second,i};
			sort(D,D+3,cmp);
	 	}
	 	v.clear();
	 	v2.clear();
	 	for(int i=0;i<3;i++)v.push_back({p[i].first-p[(i+1)%3].first,p[i].second-p[(i+1)%3].second});
		for(int i=0;i<3;i++)v2.push_back({p2[i].first-p2[(i+1)%3].first,p2[i].second-p2[(i+1)%3].second});
		for(int i=0;i<3;i++)if(v[i].first<0||(v[i].first==0&&v[i].second<0))v[i].first*=-1,v[i].second*=-1;
		for(int i=0;i<3;i++)if(v2[i].first<0||(v2[i].first==0&&v2[i].second<0))v2[i].first*=-1,v2[i].second*=-1;
		sort(v.begin(),v.end());
		sort(v2.begin(),v2.end());
		assert(v==v2);
		pair<__int128,__int128>left={D[1].x-D[0].x,D[1].y-D[0].y},up={D[2].x-D[0].x,D[2].y-D[0].y};
		pair<__int128,__int128>d={D2[0].x-D[0].x,D2[0].y-D[0].y};
		if(abs(d.first*up.second-up.first*d.second)%abs(left.first*up.second-left.second*up.first)||abs(d.second*left.first-left.second*d.first)%abs(left.first*up.second-left.second*up.first)) {
			cout<<"No\n";
			continue;
		}
		ll turn=(d.first*up.second-up.first*d.second)/(left.first*up.second-left.second*up.first)-(d.second*left.first-left.second*d.first)/(left.first*up.second-left.second*up.first),t;
		if(turn>0)t=turn%3;
		else t=(3-((-turn)%3))%3;
		bool flag=true;
		Y0=0x3f3f3f3f3f3f3f3f;
		for(int i=0;i<3;i++)if(D[i].y<Y0)Y0=D[i].y,X0=D[i].x;
		sort(D,D+3,cmp2);
		Y0=0x3f3f3f3f3f3f3f3f;
		for(int i=0;i<3;i++)if(D2[i].y<Y0)Y0=D2[i].y,X0=D2[i].x;
		sort(D2,D2+3,cmp2);
		for(int i=0;i<3;i++)if(D[i].id!=D2[(i+t)%3].id)flag=false;
		if(flag)cout<<"Yes\n";
		else cout<<"No\n";
	}
	return 0;
}