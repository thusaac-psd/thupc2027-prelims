#include <bits/stdc++.h>
#define int long long
using namespace std;
const int maxn=2e5+10;
priority_queue<pair<int,int>,vector<pair<int,int> >,greater<pair<int,int> > >Q;
int T,n,a[maxn],ge,tp,tt,st[maxn];
struct edge{
	int x;
	int y;
	int z;
}ss[maxn];
inline void push(int q,int w,int qw){
	a[q]+=a[w];
	a[q]+=a[qw];
	Q.push({a[q],q});
	ss[++tt]={q,w,qw};
	return;
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>T;
	while(T--){
		while(!Q.empty()){
			Q.pop();
		}
		cin>>n;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			Q.push({a[i],i});
		}
		ge=n;
		tt=0;
		while(ge>1){
			tp=0;
			st[++tp]=Q.top().second;
			Q.pop();
			while(!Q.empty()&&a[st[tp]]==Q.top().first){
				st[++tp]=Q.top().second;
				Q.pop();
			}
			sort(st+1,st+1+tp);
			if(tp==1){
				break;
			}
			if(tp&1){
				for(int i=1;i<=tp-3;i+=2){
					ge--;
					push(st[i],st[i+1],0);
				}
				ge-=2;
				push(st[tp-2],st[tp-1],st[tp]);
			}
			else{
				for(int i=1;i<=tp;i+=2){
					ge--;
					push(st[i],st[i+1],0);
				}
			}
		}
		if(ge!=1){
			cout<<"No\n";
		}
		else{
			cout<<"Yes\n";
			cout<<tt<<'\n';
			for(int i=1;i<=tt;i++){
				if(ss[i].z){
					cout<<3<<' '<<ss[i].x<<' '<<ss[i].y<<' '<<ss[i].z<<'\n';
				}
				else{
					cout<<2<<' '<<ss[i].x<<' '<<ss[i].y<<'\n';
				}
			}
		}
	}
	return 0;
}