#include <bits/stdc++.h>
#define ll long long
#define ull unsigned ll
#define mod0 1000000009
#define mod1 998244353
#define N 150010
#define M 15000010
#define P 16777216
using namespace std;
struct HashTable{
	ull val[P];
	int st[P],nxt[P],cnt,res[P];
	void init(){
		cnt=0;
		memset(st,-1,sizeof(st));
		memset(nxt,-1,sizeof(nxt));
		return;
	}
	int ins(ull x,int &t){
		int plc=x&(P-1);
		for(int i=st[plc];i>=0;i=nxt[i]) if(val[i]==x) return res[i];
		val[cnt]=x;
		res[cnt]=t++;
		nxt[cnt]=st[plc];
		st[plc]=cnt++;
		return t-1;
	}
	int getv(ull x){
		int plc=x&(P-1);
		for(int i=st[plc];i>=0;i=nxt[i]) if(val[i]==x) return res[i];
		return -1;
	}
}mp;
const int B0=114511;
const int B1=19260817;
int n,cnt,cnt0,lst[N],num[M],st[M],to[M],pw0[M],pw1[M],idx[M],cur[N];
bool vis[N],vis2[M];
string s[N];
vector<int> pre[N],suf[N];
int solve(){
    memset(vis2,false,sizeof(vis2));
    memset(num,0,sizeof(num));
    for(int i=0;i<n;i++) lst[i]=s[i].size(),vis[i]=false;
    for(int i=0;i<n;i++) for(auto &x:suf[i]) if(x>=0) num[x]++;
    for(int i=0;i<cnt;i++) st[i+1]=st[i]+num[i];
    for(int i=0;i<n;i++) for(auto &x:suf[i]) if(x>=0) to[st[x]++]=i;
    for(int i=cnt;i;i--) st[i]=st[i-1];
    st[0]=0;
    vis[0]=true;
    int tp=0;
    cur[tp++]=0;
    for(int L=s[0].size();L;L--){
        for(int _=0;_<tp;_++){
            int i=cur[_];
            while(lst[i]>=L){
                int x=pre[i][--lst[i]];
                if(x>=0&&(!vis2[x])){
                    vis2[x]=true;
                    int l=st[x],r=st[x+1];
                    for(int j=l;j<r;j++) if(!vis[to[j]]){
                        vis[to[j]]=true;
                        cur[tp++]=to[j];
                    }
                }
            }
        }
        if(tp>=n) return L;
    }
    return 0;
}
mt19937_64 rnd(114514);
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    pw0[0]=pw1[0]=1;
    for(int i=1;i<M;i++){
        pw0[i]=(1ll*pw0[i-1]*B0)%mod0;
        pw1[i]=(1ll*pw1[i-1]*B1)%mod1;
    }
    // n=1000;
    // for(int j=0;j<n;j++) for(int i=0;i<15000000/n;i++) s[j]+=rnd()%26+'a';
    cin>>n;
    for(int i=0;i<n;i++){
        cin>>s[i];
        pre[i].assign(s[i].size(),0);
        suf[i].assign(s[i].size(),0);
    }
    cnt=0;
    mp.init();
    for(int i=0;i<n;i++){
        int sz=s[i].size();
        for(int j=0,v0=0,v1=0;j<sz;j++){
            v0=(1ll*v0*B0+s[i][j]+123)%mod0;
            v1=(1ll*v1*B1+s[i][j]+987)%mod1;
            ll v=1ll*v0*mod1+v1;
            pre[i][j]=mp.ins(v,cnt);
        }
    }
    for(int i=0;i<n;i++){
        int sz=s[i].size();
        for(int j=sz-1,v0=0,v1=0;j>=0;j--){
            v0=(1ll*v0+1ll*(s[i][j]+123)*pw0[sz-j-1])%mod0;
            v1=(1ll*v1+1ll*(s[i][j]+987)*pw1[sz-j-1])%mod1;
            ll v=1ll*v0*mod1+v1;
            int o=mp.getv(v);
            suf[i][sz-j-1]=o;
            if(o>=0) vis2[o]=true;
        }
    }
    cnt0=0;
    for(int i=0;i<cnt;i++){
        if(vis2[i]) idx[i]=cnt0++;
        else idx[i]=-1;
    }
    swap(cnt,cnt0);
    for(int i=0;i<n;i++){
        for(auto &x:pre[i]) x=idx[x];
        for(auto &x:suf[i]) if(x>=0) x=idx[x];
    }
    int ans=solve();
    for(int i=0;i<n;i++) swap(pre[i],suf[i]);
    ans=min(ans,solve());
    cout<<ans<<'\n';
    return 0;
}