#include<bits/stdc++.h>
#define ll long long
using namespace std;
struct DATA {
	ll x,y,id;
}D[3],D2[3];
bool cmp(DATA a,DATA b) {
	return a.x!=b.x?a.x<b.x:a.y<b.y;
}
int main() {
	int T;
	cin>>T;
	while(T--) {
		pair<ll,ll>p[3],p2[3];
		for(int i=0;i<3;i++)cin>>p[i].first>>p[i].second,D[i]=DATA{p[i].first,p[i].second,i};
		for(int i=0;i<3;i++)cin>>p2[i].first>>p2[i].second,D2[i]=DATA{p2[i].first,p2[i].second,i};
		vector<pair<ll,ll> >v,v2;
		for(int i=0;i<3;i++)v.push_back({p[i].first-p[(i+1)%3].first,p[i].second-p[(i+1)%3].second});
		for(int i=0;i<3;i++)v2.push_back({p[i].first-p[(i+1)%3].first,p[i].second-p[(i+1)%3].second});
		for(int i=0;i<3;i++)if(v[i].first<0)v[i].first*=-1,v[i].second*=-1;
		for(int i=0;i<3;i++)if(v2[i].first<0)v2[i].first*=-1,v2[i].second*=-1;
		sort(v.begin(),v.end());
		sort(v2.begin(),v2.end());
		if(v!=v2) {
			cout<<"NO\n";
			continue;
		}
		sort(D,D+3,cmp);
		sort(D2,D2+3,cmp);
		if(D[0].x-D[1].x!=D2[0].x-D2[1].x) {
			p[0].first=(p[1].first+p[2].first-p[0].first);
			p[0].second=(p[1].second+p[2].second-p[0].second);
			for(int i=0;i<3;i++)D[i]=DATA{p[i].first,p[i].second,i};
			sort(D,D+3,cmp);
		}
		int up=max(max(p[0].second,p[1].second),p[2].second)-min(min(p[0].second,p[1].second),p[2].second);
		int left=max(max(p[0].first,p[1].first),p[2].first)-min(min(p[0].first,p[1].first),p[2].first);
		pair<ll,ll>d;
		d={D2[0].x-D[0].x,D2[0].y-D[0].y};
		if(abs(d.first)%left||abs(d.second)%up) {
			cout<<"NO\n";
			continue;
		}
		int turn=d.first/left-d.second/up,t;
		if(turn>0)t=turn%3;
		else t=(3-((-turn)%3))%3;
		bool flag=true;
		for(int i=0;i<3;i++)if(D[(i+t)%3].id!=D2[i].id)flag=false;
		if(flag)cout<<"YES\n";
		else cout<<"NO\n";
	}
}