#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
using namespace std;
typedef long long ll;
inline ll read(){
	ll n=0, f=1;
	char c=getchar();
	while(c<'0'||c>'9') {if(c=='-') f=-1; c=getchar();}
	while(c<='9'&&c>='0') n=(n<<1)+(n<<3)+c-'0',c=getchar();
	return n*f;
}
const int N=2e5+5;
int n;
int a[N];
int b[61][61];
void solve(){
	n=read();
	int qwq=-1,ok=-1;
	int mc=0,md=0;
	memset(b,0,sizeof(b));
	int sum=0;
	for(int i=1;i<=n;i++){
		int x=read();
		sum+=x;
		a[i]=x;
		int c=0,d=0;
		while(x%2==0) x>>=1,c++;
		while(x%3==0) x/=3,d++;
		if(x!=qwq) qwq=x,ok++;
		b[c][d]++;
		mc=max(mc,c);
		md=max(md,d);
	}
	if(ok!=0) {puts("NO"); return;}
	int c_=0,d_=0,tmp=sum;
	while(tmp%2==0) tmp>>=1,c_++;
	while(tmp%3==0) tmp/=3,d_++;
	if(tmp!=qwq || mc>c_ || md>d_) {puts("NO"); return;}
	struct info {int x,y,t;};
	vector<info> ans;
	for(int x=0;x<c_;x++){
		for(int y=d_;y>=0;y--){
			int &v=b[x][y];
			while(v>=2){
				v-=2;
				b[x+1][y]++;
				ans.push_back({x,y,2});
			}
			if(!v) continue;
			int rest=1;
			for(int k=y-1;k>=0;k--){
				while(rest && b[x][k]>=3){
					b[x][k]-=3;
					rest--;
					ans.push_back({x,k,3});
				}
				if(!rest) break;
				if(rest>n) break;
				for(int i=1;i<=rest;i++) ans.push_back({x,k,3});
				if((int)ans.size()>n) {puts("NO"); return;}
				rest=rest*3-b[x][k];
				b[x][k]=0;
			}
			if(rest) {puts("NO"); return;}
			v=0;
			b[x+1][y]++;
			ans.push_back({x,y,2});
		}
	}
	for(int y=0;y<d_;y++){
		if(!b[c_][y]) continue;
		if(b[c_][y]%3) {puts("NO"); return;}
		while(b[c_][y]>=3){
			b[c_][y]-=3, b[c_][y+1]++;
			ans.push_back({c_,y,3});
		}
	}
	puts("YES");
	sort(ans.begin(),ans.end(),[] (const info &x,const info &y) {return x.x!=y.x ? x.x<y.x : x.y<y.y;});
	static ll pw2[61],pw3[40];
	pw2[0]=pw3[0]=1;
	for(int i=1;i<=c_;i++) pw2[i]=pw2[i-1]*2;
	for(int i=1;i<=d_;i++) pw3[i]=pw3[i-1]*3;
	printf("%d\n",signed(ans.size()));
	map<int,vector<int>> S;
	for(int i=1;i<=n;i++) S[a[i]].push_back(i);
	for(auto [x,y,z]:ans){
		int v=pw2[x]*pw3[y]*qwq;
		int w=v*z;
		auto &v1=S[v];
		auto &v2=S[w];
		int mn=n+1;
		printf("%lld ",z);
		for(int i=0;i<z;i++){
			int id=v1.back();
			printf("%lld ",id);
			mn=min(mn,id), v1.pop_back();
		}
		v2.push_back(mn);
		puts("");
	}
	return;
}
signed main(){
	int T=read();
	while(T--){
		solve();
	}

	return 0;
}