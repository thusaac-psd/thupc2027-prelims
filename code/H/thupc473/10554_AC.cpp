#include <iostream>
#include <vector>
using namespace std;
const long long inf=4000000000000000000;
const int MAXN=2000005;
int t,n,u,v;
long long a[MAXN],d[MAXN],mx0[MAXN],mx1[MAXN],hb,s0,s1,ls,ans;
vector<int> g[MAXN];
void dfs1(int id,int f){
	d[id]=a[f]-a[id];
	mx0[id]=mx1[id]=0;
	for(int i = 0;i < g[id].size();i++){
		if(g[id][i]==f) continue;
		dfs1(g[id][i],id);
		mx0[id]=max(mx0[id],mx0[g[id][i]]);
		mx1[id]=max(mx1[id],mx1[g[id][i]]);
	}
	if(d[id]>0) mx1[id]+=d[id];
	else mx0[id]-=d[id];
}
void dfs2(int id,int f){
	if(d[id]<0){
		if(s1>=-d[id]){
			hb-=d[id];
			s1+=d[id];
		}
		else{
			hb+=s1;
			s0+=-d[id]-s1;
			ls+=-d[id]-s1;
			s1=0;
		}
	}
	else{
		if(s0>=d[id]){
			hb+=d[id];
			s0-=d[id];
		}
		else{
			hb+=s0;
			s1+=d[id]-s0;
			ls+=d[id]-s0;
			s0=0;
		}
	}
	if(g[id].size()==1 && f){
		ans=min(ans,ls);
		return ;
	}
	long long p0,q0,p1,q1,_hb,_s0,_s1,_ls,l0,l1;
	p0=q0=p1=q1=0;
	for(int i = 0;i < g[id].size();i++){
		if(g[id][i]==f) continue;
		if(mx0[g[id][i]]>p0){
			q0=p0;
			p0=mx0[g[id][i]];
		}
		else if(mx0[g[id][i]]>q0) q0=mx0[g[id][i]];
		if(mx1[g[id][i]]>p1){
			q1=p1;
			p1=mx1[g[id][i]];
		}
		else if(mx1[g[id][i]]>q1) q1=mx1[g[id][i]];
	}
	for(int i = 0;i < g[id].size();i++){
		if(g[id][i]==f) continue; 
		_hb=hb;
		_s0=s0;
		_s1=s1;
		_ls=ls;
		if(mx0[g[id][i]]==p0) l0=q0;
		else l0=p0;
		if(mx1[g[id][i]]==p1) l1=q1;
		else l1=p1;
		if(s1<l0){
			l0-=s1;
			if(hb>=l0){
				ls+=l0;
				hb-=l0;
				s0+=l0;
				s1+=l0;
			}
			else{
				ls+=hb+(l0-hb)*2;
				s0+=l0;
				s1+=l0;
				hb=0;
			}
		}
		if(s0<l1){
			l1-=s0;
			if(hb>=l1){
				ls+=l1;
				hb-=l1;
				s0+=l1;
				s1+=l1;
			}
			else{
				ls+=hb+(l1-hb)*2;
				s1+=l1;
				s0+=l1;
				hb=0;
			}
		}
		dfs2(g[id][i],id);
		ls=_ls;
		hb=_hb;
		s0=_s0;
		s1=_s1; 
	}
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin >> t;
	while(t--){
		cin >> n;
		for(int i = 1;i <= n;i++){
			cin >> a[i];
			g[i].clear();
		}
		if(n==1){
			cout << max(a[1],-a[1]) << "\n";
			continue;
		}
		for(int i = 1;i < n;i++){
			cin >> u >> v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		dfs1(1,0);
		hb=s0=s1=ls=0;
		ans=inf;
		dfs2(1,0);
		cout << ans << "\n";
	}
	return 0;
}