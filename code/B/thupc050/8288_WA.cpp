#include<iostream>
#include<cstdio>
#include<algorithm>
#include<vector>
#include<cstring>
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
// #define vector basic_string
#define ll long long
using namespace std;
const int MAXN=2e5+5;
const int N=1.6e7+5;
vector<ll>ha[MAXN];
vector<ll>ha2[MAXN];
vector<pair<int,int> >a;
const int B=13131;
const ll mod1=1e13+7;
int n;
ll p[N];
ll pw[N];
int low[MAXN],dfn[MAXN],dfl;
vector<int>ed[N];
int siz=0;bool fl;
void tarj(int x){
	if(!fl)return;
	siz+=(x<=n);
	dfn[x]=low[x]=++dfl;
	for(auto u:ed[x]){
		if(!dfn[u]){
			tarj(u);
			low[x]=min(low[x],low[u]);
		}else{
			low[x]=min(low[x],dfn[u]);
		}
	}
	if(low[x]==dfn[x]){
		if(x!=1){
//			printf("%d\n",x);
			fl=false;
		}
	}
}
int len=0;
bool check(int x){
	dfl=0;
	for(int i=1;i<=n+len;i++){
		ed[i].clear();dfn[i]=low[i]=0;
		ed[i].shrink_to_fit();
	}
	int d;
	for(int i=1;i<=n;i++){
		d=ha2[i].size();
		for(int j=x-1;j<d;++j){
			if(ha2[i][j]!=-1){
				ed[ha2[i][j]+n].push_back(i);
			}
		}
	}
	for(int i=1;i<=n;i++){
		d=ha[i].size();
		for(int j=x-1;j<d;++j){
			if(!ed[ha[i][j]+n].empty())ed[i].push_back(ha[i][j]+n);
		}
	}
	siz=0;fl=true;
	tarj(1);
//	int pp;
//	for(int i=1;i<=n;i++){
//		d=ha2[i].size();
//		for(int j=x-1;j<d;++j){
//			if(ha2[i][j]!=-1){
//				pp=ha2[i][j]+n;
//				ed[pp].clear();dfn[pp]=low[pp]=0;
//				ed[pp].shrink_to_fit();
//			}
//		}
//	}
	if(siz==n&&fl)return true;
	return false;
}
int a1[MAXN];
bool cmp(int x,int y){
	return ha[x].size()>ha[y].size();
}
void mad(int nl){
	int tlen=len;
	for(int ii=1,i;ii<=n;ii++){
		i=a1[ii];
		if(ha[i].size()<=nl){
			break;
		}
		p[++len]=ha[i][nl];
	}
	sort(p+tlen+1,p+len+1);
	len=unique(p+tlen+1,p+len+1)-p-1;
//	printf("%d\n",nl);
//	printf("%d\n",len);
	for(int ii=1,i;ii<=n;ii++){
		i=a1[ii];
		if(ha[i].size()<=nl)break;
		ha[i][nl]=lower_bound(p+tlen+1,p+1+len,ha[i][nl])-p;
		int t=upper_bound(p+tlen+1,p+1+len,ha2[i][nl])-p-1;
		if(p[t]==ha2[i][nl]){
			ha2[i][nl]=t;
		}else{
			ha2[i][nl]=-1;
		}
//		printf("%d %lld %lld\n",i,ha[i][nl],ha2[i][nl]);
	}
}
int main(){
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
//		s="";for(int j=1;j<=509;j++){
//			s+='a';
//		}
//		s+=((rand()&1)?'b':'a');for(int j=1;j<=509;j++)s+='a';
		minl=min(minl,(int)s.length());
		for(int j=0;j<s.length();j++){
			if(!j){
				ha[i].push_back(s[j]);
			}else{
				ll v=ha[i].back();
				ha[i].push_back((v*B+s[j])%mod1);
			}
//			p[++len]=ha[i].back();
		}
		for(int j=s.length()-1;j>=0;j--){
			if(j==s.length()-1){
				ha2[i].push_back(s[j]);
			}else{
				ll v=ha2[i].back();
				ha2[i].push_back((v+s[j]*pw[s.length()-j-1]%mod1)%mod1);
			}
		}
	}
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
	int l=1,r=minl;
	if(!check(1)){
		cout<<0;
		return 0;
	}
	while(l<r){
		int mid=(l+r+1)>>1;
		if(check(mid)){
			l=mid;
		}else{
			r=mid-1;
		}
	}
	cout<<l;
}