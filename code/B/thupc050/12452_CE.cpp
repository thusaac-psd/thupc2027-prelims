#include<bits/stdc++.h>
#pragma GCC optimize(3)
#pragma GCC target("avx")
#pragma GCC optimize("Ofast")
#pragma GCC optimize("inline")
#pragma GCC optimize("-fgcse")
#pragma GCC optimize("-fgcse-lm")
#pragma GCC optimize("-fipa-sra")
#pragma GCC optimize("-ftree-pre")
#pragma GCC optimize("-ftree-vrp")
#pragma GCC optimize("-fpeephole2")
#pragma GCC optimize("-ffast-math")
#pragma GCC optimize("-fsched-spec")
#pragma GCC optimize("unroll-loops")
#pragma GCC optimize("-falign-jumps")
#pragma GCC optimize("-falign-loops")
#pragma GCC optimize("-falign-labels")
#pragma GCC optimize("-fdevirtualize")
#pragma GCC optimize("-fcaller-saves")
#pragma GCC optimize("-fcrossjumping")
#pragma GCC optimize("-fthread-jumps")
#pragma GCC optimize("-funroll-loops")
#pragma GCC optimize("-fwhole-program")
#pragma GCC optimize("-freorder-blocks")
#pragma GCC optimize("-fschedule-insns")
#pragma GCC optimize("inline-functions")
#pragma GCC optimize("-ftree-tail-merge")
#pragma GCC optimize("-fschedule-insns2")
#pragma GCC optimize("-fstrict-aliasing")
#pragma GCC optimize("-fstrict-overflow")
#pragma GCC optimize("-falign-functions")
#pragma GCC optimize("-fcse-skip-blocks")
#pragma GCC optimize("-fcse-follow-jumps")
#pragma GCC optimize("-fsched-interblock")
#pragma GCC optimize("-fpartial-inlining")
#pragma GCC optimize("no-stack-protector")
#pragma GCC optimize("-freorder-functions")
#pragma GCC optimize("-findirect-inlining")
#pragma GCC optimize("-fhoist-adjacent-loads")
#pragma GCC optimize("-frerun-cse-after-loop")
#pragma GCC optimize("inline-small-functions")
#pragma GCC optimize("-finline-small-functions")
#pragma GCC optimize("-ftree-switch-conversion")
#pragma GCC optimize("-foptimize-sibling-calls")
#pragma GCC optimize("-fexpensive-optimizations")
#pragma GCC optimize("-funsafe-loop-optimizations")
#pragma GCC optimize("inline-functions-called-once")
#pragma GCC optimize("-fdelete-null-pointer-checks")
#define vector basic_string
//#define push_back emplace_back
#define length size
#define ll long long
using namespace std;
const int MAXN=2e5+5;
const int N=1.6e7+5,M=3e7+5;
vector<int>ha[MAXN];
vector<int>ha2[MAXN];
vector<pair<int,int> >a;
const int B=13131;
const ll mod1=1e9+9;
int n;
int p[N];
ll pw[N];
int low[N],dfn[N],dfl;
int siz=0;bool fl;
int hea[N],ve[M],nex[M],tim;
inline void add(int u,int v){
	ve[++tim]=v,nex[tim]=hea[u],hea[u]=tim;
}
inline void tarj(int x){
	if(!fl)return;
	siz+=(x<=n);
	dfn[x]=low[x]=++dfl;
	int u;
	for(int i=hea[x];i;i=nex[i]){
		u=ve[i];
		if(!dfn[u]){
			tarj(u);
			if(!fl)return;
			low[x]=min(low[x],low[u]);
		}else{
			low[x]=min(low[x],dfn[u]);
		}
	}
	if(low[x]==dfn[x]){
		if(x!=1){
//			printf("%d\n",x);
			fl=false;
			return;
		}
	}
}
int len=0;
bool check(int x){
	cerr<<"ppp\n";
	dfl=tim=0;
	for(int i=1;i<=n+len;++i){
		hea[i]=0,dfn[i]=low[i]=0;
	}
	register int j;
	int d;
	for(int i=1;i<=n;++i){
		d=ha2[i].size();
		for(j=x-1;j<d;++j){
			if(ha2[i][j]!=-1){
				add(ha2[i][j]+n,i);
			}
		}
	}
	for(int i=1;i<=n;++i){
		d=ha[i].size();
		for(j=x-1;j<d;++j){
			if(hea[ha[i][j]+n])add(i,ha[i][j]+n);
		}
	}
	siz=0;fl=true;
	tarj(1);
	if(siz==n&&fl)return true;
	return false;
}
int a1[MAXN];
bool cmp(int x,int y){
	return ha[x].size()>ha[y].size();
}
int q[N],pl;
void mad(int nl){
	int tlen=len;
	for(int ii=1,i;ii<=n;++ii){
		i=a1[ii];
		if(ha[i].size()<=nl){
			break;
		}
		p[++len]=ha[i][nl];
	}
	int fll=0;
	sort(p+tlen+1,p+len+1);
	len=unique(p+tlen+1,p+len+1)-p-1;
	for(int ii=1,i;ii<=n;ii++){
		i=a1[ii];
		if(ha[i].size()<=nl)break;
		ha[i][nl]=lower_bound(p+tlen+1,p+1+len,ha[i][nl])-p;
		int t=upper_bound(p+tlen+1,p+1+len,ha2[i][nl])-p-1;
		if(p[t]==ha2[i][nl]){
			ha2[i][nl]=t;
			fll=1;
		}else{
			ha2[i][nl]=-1;
		}
//		printf("%d %lld %lld\n",i,ha[i][nl],ha2[i][nl]);
	}
	if(fll&&ha[a1[2]].size()>nl) q[++pl]=nl+1;
}
int main(){
//	freopen("input.txt","r",stdin);
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	cin>>n;
	pw[0]=1;
	for(int i=1;i<N;i++){
		pw[i]=pw[i-1]*B%mod1;
	}
	int minl=1e9+7;
	int tot=0;
	for(int i=1;i<=n;i++){
		string s;
		cin>>s;tot+=s.length();
		int ss=s.length();
//		s="";for(int j=1;j<=509;j++){
//			s+='a';
//		}
//		s+=((rand()&1)?'b':'a');for(int j=1;j<=509;j++)s+='a';
		minl=min(minl,ss);
		ll sum=0;
		for(int j=0;j<ss;j++){
			sum=(sum*B+s[j])%mod1;
			ha[i].push_back(sum);
		}
		sum=0;
		for(int j=ss-1;j>=0;j--){
			sum=(sum+s[j]*pw[ss-j-1])%mod1;
			ha2[i].push_back(sum);
		}
	}
//	cout<<"ere"<<endl;
	if(n==1){
		printf("%d",ha[1].size());
		return 0;
	}
//	sort(p+1,p+1+len);
//	len=unique(p+1,p+1+len)-p-1;
	int maxl=0;
	for(int i=1;i<=n;i++)a1[i]=i,maxl=max(maxl,(int)ha[i].size());
	sort(a1+1,a1+1+n,cmp);
	for(int i=0;i<maxl;i++){
		mad(i);
	}
//	check(2);return 0;
//cout<<"here"<<endl;
	int l=1,r=pl;
	if(!check(1)){
		cout<<0;
		return 0;
	}if(!check(q[min(10000,pl)])){
		r=min(10000,pl);
	while(l<r){
		int mid=(l+r+1)>>1;
		if(check(q[mid])){
			l=mid;
		}else{
			r=mid-1;
		}
	}
	cout<<q[l];
	exit(0);
	}
	}if(!check(q[min(100000,pl)])){
		r=min(100000,pl);
	while(l<r){
		int mid=(l+r+1)>>1;
		if(check(q[mid])){
			l=mid;
		}else{
			r=mid-1;
		}
	}
	cout<<q[l];
	exit(0);
	}
	while(l<r){
		int mid=(l+r+1)>>1;
		if(check(q[mid])){
			l=mid;
		}else{
			r=mid-1;
		}
	}
	cout<<q[l];
}