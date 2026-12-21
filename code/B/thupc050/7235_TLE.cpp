#include<iostream>
#include<cstdio>
#include<algorithm>
#include<vector>
#include<cstring>
#define vector basic_string
#define ll long long
using namespace std;

bool ppp;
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
		ed[i].clear();dfn[i]=low[i]=0,ed[i].shrink_to_fit();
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
	if(siz==n&&fl)return true;
	return false;
}

bool qqq;
int main(){
	cerr<<((&ppp)-(&qqq))/1048576.0<<"\n";
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(nullptr);
	cin>>n;
	pw[0]=1;
	for(int i=1;i<N;i++){
		pw[i]=pw[i-1]*B%mod1;
	}
	int minl=1e9+7;
	for(int i=1;i<=n;i++){
		string s;
		cin>>s;
		if(n==1){
			cout<<s.size(),exit(0);
		}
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
			p[++len]=ha[i].back();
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
	sort(p+1,p+1+len);
	len=unique(p+1,p+1+len)-p-1;
	for(int i=1;i<=n;i++){
		for(int j=0;j<ha[i].size();j++){
			int l=1,r=len,t,mid;
			while(l<=r){
				mid=l+r>>1;
				if(p[mid]>=ha[i][j]) t=mid,r=mid-1;
				else l=mid+1;
			}
			ha[i][j]=t;
			t=1;
			l=1,r=len;
			while(l<=r){
				mid=l+r>>1;
				if(p[mid]>=ha2[i][j]) t=mid,r=mid-1;
				else l=mid+1;
			}
//			ha[i][j]=lower_bound(p+1,p+1+len,ha[i][j])-p;
//			t=upper_bound(p+1,p+1+len,ha2[i][j])-p-1;
			if(p[t]==ha2[i][j])ha2[i][j]=t;
			else ha2[i][j]=-1;
//			printf("%lld %lld\n",ha[i][j],ha2[i][j]);
		}
//		printf("\n\n");
	}
//	check(2);
	if(n>4) return 0;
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