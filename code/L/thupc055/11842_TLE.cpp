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
int fa3[2005][11];
void dfs_init(int x,int f){
	fa3[x][0]=f;
	for(auto v:e[x]){
		if(v==f)continue;
		dep[v]=dep[x]+1;
		dfs_init(v,x);
	}
}
int d;
int stk[2005],tp;
int R[2005];
void Get(int x,int f){
	stk[++tp]=x;R[x]=0;
	if(tp>=(d-1))R[x]=stk[tp-(d-1)];
	l[x]=++tot;fa[x]=f;fa2[x][0]=f;
	for(auto v:e[x]){
		if(v==f)continue;
		dep[v]=dep[x]+1;
		Get(v,x);
	}
	r[x]=tot;tp--;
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
int LCA(int x,int y){
	if(dep[x]<dep[y])swap(x,y);
	int dif=dep[x]-dep[y];
	for(int i=0;i<11;i++)if(dif&(1<<i))x=fa3[x][i];
	if(x==y)return x;
	for(int i=10;i>=0;i--)if(fa3[x][i]!=fa3[y][i]){
		x=fa3[x][i],y=fa3[y][i];
	}
	return fa3[x][0];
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
int L[2005][2005];
int rdep[2005];
int check(int x,int y){
	return rdep[x]>rdep[y]?x:y;
}
int lca(int x,int y,int C1){
	int v=check(L[x][C1],L[y][C1]);
	v=check(v,L[x][y]);
	return v;
}
void get(int x,int y){
	if(L[x][y]!=-1)return;
	if(x==y){
		L[x][y]=x;
		return;
	}
	if(x==1||y==1){
		L[x][y]=1;
		return;
	}
	if(dep[x]<dep[y]){
		get(y,x);
		L[x][y]=L[y][x];
		return;
	}
	get(fa3[x][0],y);
	L[x][y]=L[fa3[x][0]][y];
}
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
	d=-k/2;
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
	dep[1]=0;
	dfs_init(1,0);
	for(int i=1;i<11;i++)for(int j=1;j<=n;j++){
		fa3[j][i]=fa3[fa3[j][i-1]][i-1];
	}
	for(int i=1;i<=n;i++)rdep[i]=dep[i];
	for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)L[i][j]=-1;
	for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)get(i,j);
	for(int C1=1;C1<=n;C1++){
		tp=0;
		tot=dep[C1]=0;Get(C1,0);/*
		for(int i=1;i<11;i++)for(int j=1;j<=n;j++){
			fa2[j][i]=fa2[fa2[j][i-1]][i-1];
		}*/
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
			if(cand.empty()||want[i]>cand.back())continue;
			int x=lower_bound(cand.begin(),cand.end(),want[i])-cand.begin()+1;
			if(cand[x-1]!=want[i])continue;
			mp[x].push_back(i);
		}
		for(int i=0;i<(int)cand.size();i++){
			int A0=cand[i];
			vector<int> all;
			all.push_back(C1);
			for(auto v:mp[i+1]){
				int val=R[v];
				all.push_back(v),all.push_back(fa2[val][0]);
				all.push_back(val);
			}
			sort(all.begin(),all.end(),[&](int x,int y){
				return l[x]<l[y];
			});
			int len=unique(all.begin(),all.end())-all.begin();
			all.resize(len);
  			int tp=0;
  			stk[++tp]=C1;
  			vector<int> ne;ne.push_back(C1);
    		for(int j=0;j<(int)all.size();j++){
    			if(all[j]==C1)continue;
    			int L=lca(all[j],stk[tp],C1);
    			ne.push_back(L);
    			ne.push_back(all[j]);
    			if(L!=stk[tp]){
    				while(l[L]<l[stk[tp-1]]){
    					G[stk[tp-1]].push_back(stk[tp]);
    					tp--;	
    				}
    				if(l[L]>l[stk[tp-1]]){
    					G[L].push_back(stk[tp]);
    					stk[tp]=L;
    				}
    				else{
    					G[L].push_back(stk[tp--]);
    				}
    			}
    			stk[++tp]=all[j];
    		}
    		for(int j=1;j<tp;j++)G[stk[j]].push_back(stk[j+1]);
			len=unique(ne.begin(),ne.end())-ne.begin();
			ne.resize(len);
			for(auto v:ne)key[v]=(want[v]==A0),cnt[v]=0;
			for(auto v:mp[i+1]){
				if(key[v]){
					cnt[R[v]]++;
				}
			}
			Root=C1;
			dfs(C1,0);
			res+=dp[C1],res%=mod;
			for(auto v:ne)G[v].clear();
		}
	}
	cout<<res<<"\n";
}
signed main(){
	int t=read();
	while(t--)solve();
	return 0;
}