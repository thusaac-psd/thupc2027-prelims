#include<bits/stdc++.h>
#define int long long
using namespace std;

int n,m,frm[600005],to[600005],val[600005],c[600005];
int S,K,ans;
vector<int>mp[600005],nmp[600005];
int cnt[600005];
bool vis1[600005],vis2[600005],targ[600005],knw[600005];

void dfs1(int x){
	if(vis1[x])return;
	vis1[x]=1;
	for(auto uu:mp[x])dfs1(to[uu]);
}

void dfs2(int x){
	if(vis2[x])return;
	vis2[x]=1;
	for(auto uu:nmp[x])dfs2(frm[uu]);
}

bool cmp(int x,int y){
	return val[x]<val[y];
}

void perform(int x){
	knw[x]=1;cnt[frm[x]]--;cnt[to[x]]--;
	if(cnt[frm[x]]==1){
		for(auto uu:mp[frm[x]])if(!knw[uu])perform(uu);
		for(auto uu:nmp[frm[x]])if(!knw[uu])perform(uu);
	}
	if(cnt[to[x]]==1){
		for(auto uu:mp[to[x]])if(!knw[uu])perform(uu);
		for(auto uu:nmp[to[x]])if(!knw[uu])perform(uu);
	}
}

signed main(){
	cin.tie()->sync_with_stdio(0);
	cin>>n>>m;++n;
	for(int i=1;i<=m;i++){
		int x,y,v;cin>>x>>y>>v;
		frm[i]=x;to[i]=y;val[i]=v;c[i]=i;
		cnt[x]++;cnt[y]++;
		mp[x].push_back(i);nmp[y].push_back(i);
	}
	cin>>S>>K;
	for(int i=1;i<=K;i++){
		int x;cin>>x;targ[x]=1;
		++m;
		frm[m]=x;to[m]=n;val[m]=1000000005;c[m]=m;
		cnt[x]++;cnt[n]++;
		mp[x].push_back(m);nmp[n].push_back(m);
	}
	dfs1(S);dfs2(n);
	for(int i=1;i<=m;i++)if(!knw[i]){
		if(!vis1[frm[i]]||!vis2[to[i]])perform(i);
	}
	for(int i=1;i<=m;i++)if(!knw[i]){
		if(cnt[to[i]]==1||cnt[frm[i]]==1)perform(i);
	}
	sort(c+1,c+m+1,cmp);
	for(int ii=1;ii<=m;ii++){
		int i=c[ii];
		if(knw[i])continue;
		perform(i);ans+=val[i];
	}
	cout<<ans;return 0;
}
