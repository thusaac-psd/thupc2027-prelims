#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
//#define int long long
//#define endl '\n'
const int N=200009;
const int INF=0x3f3f3f3f;
const int mod=998244353;
inline int read(){
	int s=0,f=1;
	char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-')f=-1; ch=getchar();}
	while(ch>='0'&&ch<='9'){s=(s<<1)+(s<<3)+(ch^48); ch=getchar();}
	return s*=f;
}
inline void write(int x){
	if(x>9)write(x/10);
	putchar(x%10+48);
}
inline void print(int x){
	if(x<0){putchar('-'); x=-x;}
	write(x);
}
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
template<class T> T rnd(T l,T r){return uniform_int_distribution<T>(l,r)(rng);}
inline void file(){
	freopen(".in","r",stdin);
	freopen(".out","w",stdout);
}
int n,m,k;
char s[N];
int a[N];
signed main(){
	n=read();
	m=(n+1)/2; k=(n-1)/2;
	cout<<m<<'\n'; cout.flush();
	for(int i=1;i<=m;i++){
		cout<<i<<' '<<i+k<<'\n'; cout.flush();
	}
	scanf("%s",s+1);
	for(int i=1;i<=m;i++)a[i]=s[i]-'0';
	if(a[1]&&a[m]){cout<<(n+1)/2; cout.flush(); return 0;}
	if(a[1]==0&&a[m]==0){cout<<n; cout.flush(); return 0;}
	if(a[1]){
		int t=-1;
		for(int i=1;i<=m;i++){
			if(!a[i]){
				t=i;
				break;
			}
		}
		cout<<t-1; cout.flush();
	}
	else{
		int t=m;
		for(int i=m;i>=1;i--){
			if(!a[i]){
				t=i;
				break;
			}
		}
		cout<<t+k+1; cout.flush();
	}
	return 0;
}