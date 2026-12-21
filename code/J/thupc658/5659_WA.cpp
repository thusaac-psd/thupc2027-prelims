#include<bits/stdc++.h>
#define Gc() getchar()
#define Me(x,y) memset(x,y,sizeof(x))
#define Mc(x,y) memcpy(x,y,sizeof(x))
#define d(x,y) ((m)*(x-1)+(y))
#define R(n) (rnd()%(n)+1)
#define Pc(x) putchar(x)
#define LB lower_bound
#define UB upper_bound
#define fi first
#define se second
#define eb emplace_back
#define all(x) x.begin(),x.end()
using namespace std;using ll=long long;using db=double;using lb=long db;using ui=unsigned;using ull=unsigned long long;using pii=pair<int,int>;
const int N=3e5+5,M=(1<<20)+5,K=1000+5,mod=998244353,Mod=mod-1;const db eps=1e-9;const int INF=1e9+7;mt19937 rnd(28382);
#define Tp template<typename T>
#define Ts template<typename T,typename... Ar>
namespace Debug{
	Tp void _debug(char* f,T t){cerr<<f<<'='<<t<<endl;}
	Ts void _debug(char* f,T x,Ar... y){while(*f!=',') cerr<<*f++;cerr<<'='<<x<<",";_debug(f+1,y...);}
	#ifdef LOCAL
	#define gdb(...) _debug((char*)#__VA_ARGS__,__VA_ARGS__)
	#else 
	#define gdb(...) void()
	#endif
}using namespace Debug;
int t;
char s[N];
int n;
vector<tuple<int,int,int> > ans;
void work(int x,int y,int z){
	s[x]^=1; s[y]^=1; s[z]^=1;
	if(!ans.empty()&&make_tuple(x,y,z)==ans.back()) ans.pop_back();
	else ans.emplace_back(x,y,z);
}
void Solve(){
	ans.clear();
	scanf("%d",&n);
	scanf("%s",s+1);
	// cerr<<n<<'\n'<<(s+1)<<'\n';
	int l=-1,r=-1;
	if(r==-1&&s[n]==s[n-1]&&s[n-1]!=s[n-2]){
		if(s[n]=='1') work(n-1,n,n+1);
		l=n-1;r=n+1;
	}
	for(int i=n-1;i>1;i--) if(s[i-1]==s[i]&&s[i]==s[i+1]){
		l=i-1; r=i+1;
		break;
	}
	if(l==-1&&s[1]==s[2]){
		if(s[1]=='1') work(0,1,2);
		l=0; r=2;
	}
	if(l==-1){
		puts("-1");
		return;
	}
	auto extend=[&](){
		while(r<n&&s[r+1]=='0') r++;
		while(r+3<=n&&s[r+1]==s[r+2]&&s[r+2]==s[r+3]){
			work(r+1,r+2,r+3);
			while(r<n&&s[r+1]=='0') r++;
		}
		while(l>1&&s[l-1]=='0') l--;
		while(l>=4&&s[l-1]==s[l-2]&&s[l-2]==s[l-3]){
			work(l-3,l-2,l-1);
			while(l>1&&s[l-1]=='0') l--;
		}
	};
	if(s[l]=='1'){
		work(l,l+1,l+2);
	}
	extend();
	while(r<n){
		if(r+3<=n&&s[r+1]==s[r+2]&&s[r+2]==s[r+3]){
			work(r+1,r+2,r+3);
		}else if(r+2<=n&&s[r+1]==s[r+2]){
			if(l<=1){
				work(0,r+1,r+2);
			}else{
				work(l,l+1,r);
				work(r,r+1,r+2);
				l+=2;
			}
		}else{
			if(l<=1){
				work(0,r-1,r);
				work(r-1,r,r+1);
			}else{
				work(l,r-1,r);
				work(r-1,r,r+1);
			}
			l++;
		}
		extend();
	}
	// cerr<<l<<' '<<r<<' '<<ans.size()<<'\n';
	while(l>1){
		if(l>=4&&s[l-1]==s[l-2]&&s[l-2]==s[l-3]){
			work(l-3,l-2,l-1);
		}else if(l>=3&&s[l-1]==s[l-2]){
			work(l-2,l-1,n+1);
		}else{
			work(l,l+1,n+1);
			work(l-1,l,l+1);
		}
		extend();
	}
	// cerr<<l<<' '<<r<<'\n';
	// for(int i=1;i<=n;i++) cerr<<s[i]; cerr<<'\n';
	while(r+3<=n){
		work(r+1,r+2,r+3);
		extend();
	}
	if(r+2==n){
		work(n-1,n,n+1);
	}else if(r+1==n){
		work(0,n-2,n-1);
		work(n-2,n-1,n);
	}
	for(int i=1;i<=n;i++) assert(s[i]=='0');
	assert(ans.size()<=n-1);
	reverse(all(ans));
	printf("%d\n",int(ans.size()));
	for(auto i:ans) printf("%d ",get<1>(i)),assert(get<1>(i)>=1&&get<1>(i)<=n); printf("\n");
}
int main(){
	int t=1;
	scanf("%d",&t);
	while(t--) Solve();
}