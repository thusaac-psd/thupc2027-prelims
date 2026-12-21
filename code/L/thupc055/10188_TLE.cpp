#include<bits/stdc++.h>
using namespace std;
#define int long long
int read(){
	int n=0,f=1;
	char ch=getchar();
	while(!isdigit(ch)){
		if(ch=='-')f=-1;
		ch=getchar();
	}
	while(isdigit(ch)){
		n=n*10+ch-'0';
		ch=getchar();
	}
	return n*f;
}
const int mod=1e9+7;
int n,k;
vector<int> e[2005];
int pw[2005];
int a[2005];
int dep[2005],tot,l[2005],r[2005];
int fa[2005];
int fa2[2005][11];
int inv[2005];
int qkp(int b,int p){
	int r=1;
	while(p){
		if(p&1)(r*=b)%=mod;
		p/=2;
		(b*=b)%=mod;
	}
	return r;
}
void Get(int x,int f){
	l[x]=++tot;fa[x]=f;fa2[x][0]=f;
	for(auto v:e[x]){
		if(v==f)continue;
		dep[v]=dep[x]+1;
		Get(v,x);
	}
	r[x]=tot;
}
bool ok[2005];
int P[2005];
void Get2(int x,int f){
	for(auto v:e[x]){
		if(v==f)continue;
		P[v]=P[x]+ok[v];
		Get2(v,x);
	}
}
int want[2005];
int getkfa(int x,int k){
	for(int i=0;i<11;i++)if(k&(1<<i))x=fa2[x][i];
	return x;
}
int lca(int x,int y){
	if(dep[x]<dep[y])swap(x,y);
	int dif=dep[x]-dep[y];
	for(int i=0;i<11;i++)if(dif&(1<<i))x=fa2[x][i];
	if(x==y)return x;
	for(int i=10;i>=0;i--)if(fa2[x][i]!=fa2[y][i]){
		x=fa2[x][i],y=fa2[y][i];
	}
	return fa2[x][0];
}
vector<int> G[2005];
bool key[2005];
int dp[2005];
int Root;
int cnt[2005];
void dfs(int x,int f){
	dp[x]=0;
	for(auto v:G[x]){
		if(v==f)continue;
		dfs(v,x);
	}
	int cur=1;
	for(auto v:G[x]){
		if(v==f)continue;
		cur*=(cnt[v]+1),cur%=mod;
	}
	if(x!=Root){
		dp[x]+=cur-1,dp[x]%=mod;
	}
	else{
		for(auto v:G[x]){
			if(v==f)continue;
			dp[x]+=dp[v]*(cur*inv[cnt[v]+1]%mod-1)%mod,dp[x]%=mod;
		}
		return;
	}
	for(auto v:G[x]){
		if(v==f)continue;
		dp[x]+=dp[v]*cur%mod*inv[cnt[v]+1]%mod,dp[x]%=mod;
	}
}
int C[2005];
vector<int> mp[2005];
int P2[2005];
void solve(){
	n=read(),k=read();pw[0]=1;
	for(int i=1;i<=n+1;i++)inv[i]=qkp(i,mod-2);
	for(int i=1;i<=n;i++)e[i].clear(),pw[i]=pw[i-1]*2%mod;
	for(int i=1;i<n;i++){
		int u=read(),v=read();
		e[u].push_back(v),e[v].push_back(u);
	}
	for(int i=1;i<=n;i++)a[i]=read();
	if(k>0||k<-2*n||k%2!=0){
		int res=n;
		for(int i=1;i<=n;i++){
			dep[i]=0;Get(i,0);
			for(int j=i+1;j<=n;j++){
				res+=(dep[j]+k)==abs(a[i]-a[j]);
			}
		}
		cout<<res<<"\n";
		return;
	}
	int d=-k/2;
	int res=n;
	vector<int> lsh;
	for(int j=1;j<=n;j++){
		lsh.push_back(a[j]);
	}
	sort(lsh.begin(),lsh.end());
	int len=unique(lsh.begin(),lsh.end())-lsh.begin();
	lsh.resize(len);
	for(int j=1;j<=n;j++){
		P2[j]=lower_bound(lsh.begin(),lsh.end(),a[j])-lsh.begin()+1;
	}
	for(int i=1;i<=n;i++){
		if(!d)continue;
		tot=0,dep[i]=0;Get(i,0);
		for(int j=1;j<=len;j++)mp[j].clear();
		for(int j=1;j<=n;j++){
			if(dep[j]==d){
				//int x=lower_bound(lsh.begin(),lsh.end(),a[j])-lsh.begin()+1;
				mp[P2[j]].push_back(j);
				//mp[a[j]].push_back(j);
			}
		}
		for(int j=1;j<=len;j++){
			for(auto x:e[i])C[x]=0;
			for(auto it:mp[j]){
				for(auto x:e[i]){
					if(l[x]<=l[it]&&r[it]<=r[x]){
						C[x]++;
					}
				}
			}
			int cur=1;
			for(auto x:e[i]){
				cur*=(1+C[x]),cur%=mod;
			}
			for(auto x:e[i])cur-=C[x];
			cur--;
			cur+=mod,cur%=mod;
			//cout<<"CENTER"<<i<<" "
			res+=cur,res%=mod;
		}
	}
	if(d==0){
		for(int i=1;i<=n;i++){
			tot=0;dep[i]=0;Get(i,0);
			for(int j=1;j<=n;j++){
				ok[j]=(a[j]==a[i]+dep[j]);
			}
			P[i]=ok[i];
			Get2(i,0);
			for(int j=1;j<=n;j++){
				if(j==i)continue;
				if(!ok[j])continue;
				//cout<<"add"<<i<<" "<<j<<" "<<P[j]<<"\n";
				res+=pw[P[j]-2];
				res%=mod;
			}
		}
		cout<<res<<"\n";
		return;
	}
	for(int C1=1;C1<=n;C1++){
		tot=dep[C1]=0;Get(C1,0);
		for(int i=1;i<11;i++)for(int j=1;j<=n;j++){
			fa2[j][i]=fa2[fa2[j][i-1]][i-1];
		}
		vector<int> cand;
		for(int i=1;i<=n;i++){
			if(dep[i]>=d){
				want[i]=a[i]-dep[i]+d;
				if(dep[i]==d)cand.push_back(want[i]);
			}
			else want[i]=-(1ll<<60);
		}
		sort(cand.begin(),cand.end());
		int len=unique(cand.begin(),cand.end())-cand.begin();
		cand.resize(len);
		for(int i=1;i<=len;i++)mp[i].clear();
		for(int i=1;i<=n;i++)if(want[i]!=-(1ll<<60)){
			int x=lower_bound(cand.begin(),cand.end(),want[i])-cand.begin()+1;
			if(cand[x-1]!=want[i])continue;
			mp[x].push_back(i);
		}
		for(int i=0;i<(int)cand.size();i++){
			int A0=cand[i];
			vector<int> all;
			all.push_back(C1);
			for(auto v:mp[i+1]){
				int val=getkfa(v,d-1);
				all.push_back(v),all.push_back(fa2[val][0]);
				all.push_back(val);
			}
			sort(all.begin(),all.end(),[&](int x,int y){
				return l[x]<l[y];
			});
			len=unique(all.begin(),all.end())-all.begin();
			all.resize(len);
			vector<int> ne=all;
			for(int i=0;i<(int)all.size()-1;i++){
				ne.push_back(lca(all[i],all[i+1]));
			}
			sort(ne.begin(),ne.end(),[&](int x,int y){
				return l[x]<l[y];
			});
			len=unique(ne.begin(),ne.end())-ne.begin();
			ne.resize(len);
			for(auto v:ne)G[v].clear();
			if(C1==3&&A0==-6){
				//for(auto v:ne)cout<<v<<' ';
				//cout<<"\n";
			}
			for(int i=0;i<(int)ne.size()-1;i++){
				if(C1==3&&A0==-6){
					//cout<<lca(ne[i],ne[i+1])<<"to"<<ne[i+1]<<"\n";
				}
				G[lca(ne[i],ne[i+1])].push_back(ne[i+1]);
			}
			for(auto v:ne)key[v]=(want[v]==A0),cnt[v]=0;
			for(auto v:ne){
				if(key[v]){
					if(C1==3&&A0==-6){
						//cout<<v<<' ';
					}
					cnt[getkfa(v,d-1)]++;
				}
			}
			//cout<<"\n";
			Root=C1;
			dfs(C1,0);
			//cout<<C1<<' '<<A0<<' '<<dp[C1]<<"\n";
			res+=dp[C1],res%=mod;
		}
	}
	cout<<res<<"\n";
}
signed main(){
	int t=read();
	while(t--)solve();
	return 0;
}