#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod=1e9+7;
int T;
int p2[100005];
int inv[100005];


int n,k;
int a[10005];
struct node{
	int nex,to;
}e[1000005];
int tot;
int he[10005];
inline void add(int x,int y){
	e[++tot].nex=he[x];
	e[tot].to=y;
	he[x]=tot;
	return;
}

int dep[2005];
int f[2005][13];

int dp[2][2005];

inline void dfs(int x,int fa){
	dep[x]=dep[fa]+1;
	f[x][0]=fa;
	for (int i=1;i<=12;i++){
		f[x][i]=f[f[x][i-1]][i-1];
	}
	for (int i=he[x];i;i=e[i].nex){
		int v=e[i].to;
		if (v==fa){
			continue;
		}
		dfs(v,x);
	}
	return;
}
inline int lca(int x,int y){
	if (dep[x]<=dep[y]){
		swap(x,y);
	}
	for (int i=12;i>=0;i--){
		if (dep[f[x][i]]>=dep[y]){
			x=f[x][i]; 
		}
	}
	if (x==y){
		return x;
	}
	for (int i=12;i>=0;i--){
		if (f[x][i]!=f[y][i]){
			x=f[x][i];
			y=f[y][i]; 
		}
	} 
	return f[x][0];
}
inline int dis(int x,int y){
	int l=lca(x,y);
	return dep[x]+dep[y]-2*dep[l]; 
}
int ans;

inline void DFS(int x,int fa,int rt,int ct,int ds){
	int nt=ct;
	if (a[x]==a[rt]+ds){
		nt++;
		ans=(ans+p2[ct])%mod; 
	}
	for (int i=he[x];i;i=e[i].nex){
		int v=e[i].to;
		if (v==fa){
			continue;
		}
		DFS(v,x,rt,nt,ds+1);
	}
	return;
}
int DS[2005];
int col[2005];
inline void ddfs(int x,int fa,int rt){
	DS[x]=DS[fa]+1;
	col[x]=rt; 
	for (int i=he[x];i;i=e[i].nex){
		int v=e[i].to;
		if (v==fa){
			continue;
		}
		ddfs(v,x,rt);
	}
	return;
}
struct nndd{
	int c,u,d;
};
inline void clear(){
	tot=0;
	ans=0;
	for (int i=1;i<=n;i++){
		he[i]=0;
		dep[i]=0;
		for (int j=0;j<=12;j++){
			f[i][j]=0;
		}
		dp[1][i]=0;
		dp[0][i]=0;
	}
	
	
	return;
}

inline void solve(){ 
	clear(); 
	cin>>n>>k;
	for (int i=1;i<n;i++){
		int x,y;
		cin>>x>>y;
		add(x,y);
		add(y,x);
	}
	for (int i=1;i<=n;i++){
		cin>>a[i];
	}
	dfs(1,0);
	if (k>0){
		int res=n;
		for (int x=1;x<=n;x++){
			for (int y=x+1;y<=n;y++){
				if (abs(a[x]-a[y])==dis(x,y)+k){
					res=(res+1)%mod; 
				}
			}
		}
		cout<<res<<'\n';
		return;
	}
	else if (k==0){
		ans=n;
		for (int x=1;x<=n;x++){
			for (int i=he[x];i;i=e[i].nex){
				int v=e[i].to;
				DFS(v,x,x,0,1);
			}
		}
		cout<<ans<<"\n";
	}
	else{
		ans=n;
		for (int x=1;x<=n;x++){
			for (int y=x+1;y<=n;y++){
				if (abs(a[x]-a[y])==dis(x,y)+k){
					ans=(ans+1)%mod; 
				}
			}
		}
		k*=-1;
		if (k%2==0){
			int d=k/2;
			if (d<=n){
				for (int x=1;x<=n;x++){
					DS[x]=0;
					col[x]=0;
					for (int i=he[x];i;i=e[i].nex){
						int v=e[i].to;
						ddfs(v,x,v);
					}
					
					map<int,map<int,int> >mp1;
					map<int,map<int,int> >mp2;
					mp1.clear();
					mp2.clear();
					for (int v=1;v<=n;v++){
						if (v==x){
							continue;
						}
						if (DS[v]==d){
							mp1[a[v]][col[v]]++;
						}	
						else if (DS[v]>d){
							int dd=DS[v]-d;
							int w1=a[v]-dd;
							int w2=a[v]+dd;
							mp2[w1][col[v]]++;
							mp2[w2][col[v]]++;
						}
					}
					
					for (map<int,map<int,int> >::iterator it=mp1.begin();it!=mp1.end();it++){
						int w=(*it).first;
						map<int,int>bb=(*it).second;
						int w1=0;
						int w2=0;
						int w3=1;
						for (map<int,int>::iterator ti=bb.begin();ti!=bb.end();ti++){
							int ww=(*ti).second;
							w2=(w2+w1*ww%mod)%mod;
							w1=(w1+ww)%mod;
							w3=(w3*(1+ww)%mod);
						}
						int w4=((w3-1-w1-w2)%mod+mod)%mod;
						
						if (mp2.find(w)!=mp2.end()){
							map<int,int>mm=mp2[w];
							for (map<int,int>::iterator ti=mm.begin();ti!=mm.end();ti++){
								int j=(*ti).first;
								int ww=(*ti).second%mod;
								int iw;
								if (bb.count(j)){
									int c=bb[j];
									int cc=w3*inv[1+c]%mod;
									int rc=(w1-c+mod)%mod; 
									iw=(cc-1-rc+mod)%mod;
								}
								else{
									iw=(w3-1-w1+mod)%mod;
								}
								w4=(w4+ww*iw%mod)%mod;
							}
						}
						ans=(ans+w4)%mod;
					}
					map<int,map<int,nndd> >mp;
					mp.clear();
					
					for (int v=1;v<=n;v++){
						if (v==x){
							continue;
						}
						if (DS[v]==d){
							mp[a[v]][col[v]].c++;
						}
						else if (DS[v]>d){
							int dd=DS[v]-d;
							mp[a[v]-dd][col[v]].u++;
							mp[a[v]+dd][col[v]].d++;
						}
					}
					
					for (map<int,map<int,nndd> >::iterator it=mp.begin();it!=mp.end();it++){
						map<int,nndd>mm=(*it).second;
						int w0=1;
						int sd=0;
						int su=0;
						int sdu=0;
						int sui=0;
						int sdi=0;
						int sdui=0;
						
						for (map<int,nndd>::iterator ti=mm.begin();ti!=mm.end();ti++){
							nndd ww=(*ti).second;
							int c=ww.c;
							int u=ww.u;
							int d=ww.d;
							w0=(w0*(1+c))%mod;
							su=(su+u)%mod;
							sd=(sd+d)%mod;
							sdu=(sdu+u*d%mod)%mod;
							int iv=inv[1+c];
							sui=(sui+u*iv%mod)%mod;
							sdi=(sdi+d*iv%mod)%mod;
							sdui=(sdui+u*d%mod*iv%mod*iv%mod)%mod;
						}
						int t0=(sui*sdi%mod-sdui+mod)%mod;
						int t1=(su*sd%mod-sdu+mod)%mod;
						int ssm=(w0*t0%mod-t1+mod)%mod;
						ans=(ans+ssm)%mod;
					}
				}
				
			}
		}
		cout<<ans<<"\n";
	}
	return;
}



signed main(){
//	freopen("A.in","r",stdin); 
	p2[0]=1;
	for (int i=1;i<=6000;i++){
		p2[i]=p2[i-1]*2%mod;
	}
	inv[1]=1;
	for (int i=2;i<=4000;i++){
		inv[i]=(mod-mod/i)*(inv[mod%i])%mod;
	}
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>T;
	while(T--){
		solve();
	}
	return 0;
}


