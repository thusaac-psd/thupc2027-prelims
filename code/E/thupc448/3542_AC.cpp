#include<bits/stdc++.h>
#define int long long
#define double long double
using namespace std;
inline int read(){char c=getchar();int f=1,ans=0;while(c<48||c>57) f=(c==45?f=-1:1),c=getchar();while(c>=48&&c<=57) ans=(ans<<1)+(ans<<3)+(c^48),c=getchar();return ans*f;}
const int N=1e5+10;
int n,l[N],r[N],a[N],b[N]; 
inline void solve(){
	int n=read();
	if (n==2){
		puts("1\n1 1");fflush(stdout);
		int x=read();
		printf("%lld\n",x?1:2);
		fflush(stdout);
		return ;
	}
	int x=(n+1)/2;
	printf("%lld\n",n-x+(n&1));int cnt=n-x+(n&1);
	for (int i=1;i<=n-x+(n&1);i++) printf("%lld %lld\n",i,i+x-1),l[i]=i,r[i]=i+x-1;
	fflush(stdout);
	string s;cin>>s;
	int cntt=0;for (auto i:s) if (i=='1') cntt++;
	for (int i=0;i<cnt;i++) if (s[i]=='1') a[l[i+1]]++,a[r[i+1]+1]--;else b[l[i+1]]++,b[r[i+1]+1]--;
	for (int i=1;i<=n;i++) a[i]+=a[i-1],b[i]+=b[i-1];
//	cout <<a[1]<<" "<<b[1]<<endl;
	for (int i=1;i<=n;i++) if (a[i]==cntt&&!b[i]){
		printf("%lld\n",i);fflush(stdout);
		return ;
	} 
	cout <<n<<endl;fflush(stdout);
} 
main(){
	int T=1;
	while(T--) solve();
    return 0;
}