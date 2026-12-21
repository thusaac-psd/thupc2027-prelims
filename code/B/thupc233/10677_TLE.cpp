//Linkwish's code
#include<bits/stdc++.h>
#define endl '\n'
#define si inline
#define fi first
#define se second
using namespace std;
typedef long long ll;typedef __int128 li;typedef long double ld;
typedef pair<int,int> pii;typedef pair<ll,ll> pll;typedef unsigned long long ull;
typedef const int ci;typedef const ll cl;ci iinf=INT_MAX;cl linf=1e18;
template<typename T>si bool gmax(T &x,const T y){if(x<y)return x=y,true;return false;}
template<typename T>si bool gmin(T &x,const T y){if(y<x)return x=y,true;return false;}

bool st;

namespace LinkWish{

    //#define MULTITASKS

    int NowCase,TotalCase;
    si void SetTestCase(int Case){NowCase=Case;}

	ci N=15300005,M=150005;

	int n;
	string s[M];

	struct edge{
		int to,nxt,v;
		si edge(int tt=0,int nn=0,int vv=iinf){to=tt,nxt=nn,v=vv;}
	}e[N*2];
	int head[N],tot;
	int len[N];

	si void add(int x,int y,int v=iinf){
		//cerr<<"ADD "<<x<<' '<<y<<' '<<v<<' '<<len[x]<<' '<<len[y]<<endl;
		e[++tot]=edge(y,head[x],v);
		head[x]=tot;
	}


	ci base1=998244853,mod1=1e9+9;
	ci base2=998244353,mod2=1e9+7;

	int cnt;

	int nv1[M],nv2[M];
	int pv1[M],pv2[M];

	int lim;
	bool vis[N];
	int dfn[N],low[N];

	int stk[N],top;
	int flag[N];

	int sign,amt;
	void tarjan(int x){
		int to,now;
		dfn[x]=low[x]=++sign;
		stk[++top]=x,vis[x]=true;
		for(int i=head[x];i;i=e[i].nxt){
			to=e[i].to;
			if(e[i].v>=lim&&len[to]>=lim){
				//cerr<<"GO "<<x<<' '<<to<<endl;
				if(!dfn[to]){
					tarjan(to);
					low[x]=min(low[x],low[to]);
				}
				else if(vis[to])low[x]=min(low[x],low[to]);
			}
		}
		//cerr<<"TARJ "<<x<<' '<<dfn[x]<<' '<<low[x]<<endl;
		if(dfn[x]==low[x]){
			amt++;
			do{
				now=stk[top--];
				flag[now]=amt;
				vis[now]=false;
			}while(now!=x);
		}
	}

	si bool check(int k){
		lim=k,sign=amt=0;
		
		for(int i=1;i<=cnt;i++)flag[i]=0,dfn[i]=low[i]=0,vis[i]=false;

		//cerr<<"CHECK "<<k<<endl;
		//for(int i=1;i<=cnt;i++){
		//	if(len[i]>=k)cerr<<i<<' '<<flag[i]<<endl;
		//}

		tarjan(1);

		for(int i=2;i<=n;i++)if(flag[i]!=flag[1])return false;

		return true;
	}
	
	pll tmp[M<<1];
	int nc;

	int pp[M<<1];
	int qq[M<<1];
	int curp,curq;

    void Main(){
		cin>>n;
		for(int i=1;i<=n;i++)len[i]=iinf;
		cnt=n;

		int mxl=0,sxl=0,mnl=iinf;
		for(int i=1;i<=n;i++){
			cin>>s[i],s[i]=' '+s[i];
			int k=s[i].size()-1;
			if(k>mxl)sxl=mxl,mxl=k;
			else if(k>sxl)sxl=k;
			gmin(mnl,k);
		}

		if(n==1){
			cout<<s[1].size()-1<<endl;
			return ;
		}

		vector<int> pos(n);
		iota(pos.begin(),pos.end(),1);
		sort(pos.begin(),pos.end(),[&](int x,int y){return s[x].size()>s[y].size();});

		int pw1=1,pw2=1;
		for(int i=1;i<=n;i++)nv1[i]=nv2[i]=pv1[i]=pv2[i]=0;

		//cerr<<"MXL "<<mxl<<endl;
		for(int l=1;l<=sxl;l++){
			//cerr<<"LEN "<<l<<endl;
			nc=0;
			for(int i:pos){
				if((int)s[i].size()<=l)break;
				int k=s[i][l]-'a';
				nv1[i]=(1ll*nv1[i]*base1+k)%mod1;
				nv2[i]=(1ll*nv2[i]*base2+k)%mod2;
				tmp[++nc]=pll(1000000000ll*nv1[i]+nv2[i],i);

				k=s[i][s[i].size()-l]-'a';
				pv1[i]=(pv1[i]+1ll*pw1*k)%mod1;
				pv2[i]=(pv2[i]+1ll*pw2*k)%mod2;
				tmp[++nc]=pll(1000000000ll*pv1[i]+pv2[i],-i);
			}
			sort(tmp+1,tmp+1+nc);
			ll las=-1;
			curp=0,curq=0;
			auto clear=[&](){
				if(curp!=0&&curq!=0){
					if(1ll*curp*curq-curp-curq<=100){
						for(int i=1;i<=curp;i++)
							for(int j=1;j<=curq;j++)
								add(pp[i],qq[j],l);
					}
					else{
						len[++cnt]=l;
						for(int i=1;i<=curp;i++)add(pp[i],cnt);
						for(int i=1;i<=curq;i++)add(cnt,qq[i]);
					}
				}
			};
			for(int I=1;I<=nc;I++){
				auto [val,id]=tmp[I];
				if(val!=las){
					clear();
					las=val,curp=curq=0;
				}
				if(id<0)qq[++curq]=-id;
				else pp[++curp]=id;
			}
			clear();

			pw1=1ll*pw1*base1%mod1;
			pw2=1ll*pw2*base2%mod2;
		}
		//cerr<<cnt<<' '<<tot<<endl;
		//return ;

		int l=1,r=mnl,mid,res=0;
		while(l<=r){
			int mid=(l+r)>>1;
			if(check(mid))res=mid,l=mid+1;
			else r=mid-1;
		}

		cout<<res<<endl;
    }

    void mian(){
        #ifdef MULTITASKS
        cin>>TotalCase;
        for(int i=1;i<=TotalCase;i++)SetTestCase(i),Main();
        #else
        TotalCase=1,SetTestCase(1),Main();
        #endif
    }
}

bool ed;

signed main(){
    //cerr<<(&st-&ed)/1024.0/1024<<endl;
    //#ifndef ONLINE_JUDGE
    //freopen("in.in","r",stdin);
	//// freopen("out.out","w",stdout);
    //#endif
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    LinkWish::mian();
	//cerr<<"TIM: "<<1.0*clock()/CLOCKS_PER_SEC<<endl;
    return 0;
}