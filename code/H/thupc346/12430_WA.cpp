/*
H.cpp
Standard IO
*/
#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<vector>
#include<queue>
#define ll long long
#define db double

using namespace std;
const db eps=1e-6;
const int inf=0x3f3f3f3f;
const ll lnf=(ll)1e18+10;
ll read() {
	ll o=0,w=1;char c=getchar();
	while(c<'0'||c>'9') {if(c=='-') w=-1;c=getchar();}
	while(c>='0'&&c<='9') {o=o*10+c-'0';c=getchar();}
	return o*w;
}

namespace dada {

const int N=2e6+10;
int n,deg[N];
ll a[N],p[N];
bool vis[N];
vector<int> e[N];
priority_queue<pair<int,int> > q;
ll Ans;
int Main() {
	n=read();
	for(int i=1;i<=n;i++) a[i]=read();
	for(int x,y,i=1;i<n;i++) {
		x=read(),y=read();
		e[x].push_back(y);
		e[y].push_back(x);
		deg[x]++,deg[y]++;
	}
	for(int i=1;i<=n;i++) if(deg[i]<=1) {
		q.push(make_pair(p[i]=a[i],i));
	}
	for(int i=1;i<=n;i++) vis[i]=1;
	ll tmp=0;
	while(!q.empty()) {
		ll d=q.top().first;
		int x=q.top().second;
		a[x]+=tmp;
		q.pop();
		vis[x]=0;
		if(d<0) {
			// cerr<<"WHY\n";
			tmp+=-d,Ans+=-d,a[x]+=-d,p[x]=0;
		}
		// cerr<<x<<'\n';
		for(int v:e[x]) if(vis[v]) {
			deg[v]--;
			if(!deg[v]) q.push(make_pair(p[v]=a[v]+tmp-a[x],v));
		}
	}
	// cerr<<"  "<<Ans<<"\n";
	// for(int i=1;i<=n;i++) cerr<<a[i]<<' ';
	// cerr<<'\n';
	for(int i=1;i<=n;i++) p[i]=0,vis[i]=1;
	for(int i=1;i<=n;i++) for(int j:e[i]) deg[j]++;
	for(int i=1;i<=n;i++) if(deg[i]<=1) {
		q.push(make_pair(-(p[i]=a[i]),i));
	}
	tmp=0;
	while(!q.empty()) {
		ll d=-q.top().first;
		int x=q.top().second;
		q.pop();
		a[x]+=tmp;
			vis[x]=0;
		if(d>0) {
			// cerr<<d<<'\n';
			tmp-=d,Ans+=d,a[x]-=d,p[x]=0;
		}
		// cerr<<x<<'\n';
		for(int v:e[x]) if(vis[v]) {
			deg[v]--;
			if(!deg[v]) q.push(make_pair(-(p[v]=a[v]+tmp-a[x]),v));
		}
	}
	printf("%lld\n",Ans);
	return 0;
}

void clear() {
	for(int i=1;i<=n;i++) {
		e[i].clear();
		p[i]=a[i]=0;
		deg[i]=0;
	}
	Ans=0;
}





}

int main() {
	// freopen("H.in","r",stdin);
	// freopen("H.out","w",stdout);
	int T=read();
	while(T--) {
		dada::Main();
		dada::clear();
	}
	return 0;
}

/*
cd H
g++ H.cpp -o H -std=c++20 -Wall -O2 -static -lm "-Wl,-stack=512000000"
./H
copy 1.in .in
fc.exe .out 1.ans /n /lb 1 /a
*/

