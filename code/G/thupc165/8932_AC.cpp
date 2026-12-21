#include<bits/stdc++.h>
#define int long long
using namespace std;

int n,m,frm[600005],to[600005],val[600005],c[600005];
int S,K,ans;
vector<int>mp[600005],nmp[600005],omp[600005];
int cnt[600005],sett[600005];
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

int Find(int x){
	return sett[x]=sett[x]==x?x:Find(sett[x]);
}

signed main(){
	cin.tie()->sync_with_stdio(0);
	cin>>n>>m;++n;
	for(int i=1;i<=m;i++){
		int x,y,v;cin>>x>>y>>v;
		frm[i]=x;to[i]=y;val[i]=v;c[i]=i;
		mp[x].push_back(i);nmp[y].push_back(i);
	}
	cin>>S>>K;
	for(int i=1;i<=K;i++){
		int x;cin>>x;targ[x]=1;
		++m;
		frm[m]=x;to[m]=n;val[m]=1000000005;c[m]=m;
		mp[x].push_back(m);nmp[n].push_back(m);
	}
	dfs1(S);dfs2(n);
	for(int i=1;i<=m;i++){
		if(vis1[frm[i]]&&vis2[to[i]]){
			ans+=val[i];
			omp[frm[i]].push_back(i);
			omp[to[i]].push_back(i);
		}
	}
	for(int i=1;i<=n;i++){sett[i]=i;cnt[i]=0;}
	sort(c+1,c+m+1,cmp);
	for(int ii=m;ii>=1;ii--){
		int i=c[ii];if(!vis1[frm[i]]||!vis2[to[i]])continue;
		int x=Find(frm[i]),y=Find(to[i]);
		if(x==y){
			if(0){
				cnt[x]=1;ans-=val[i];
			}
		}
		else{
			if(cnt[x]+cnt[y]<1){
				sett[x]=y;cnt[y]+=cnt[x];ans-=val[i];
			}
		}
	}
	cout<<ans;return 0;
}
