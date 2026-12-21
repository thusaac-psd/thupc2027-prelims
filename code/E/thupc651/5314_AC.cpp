#include<bits/stdc++.h>
#define int long long
#define fi first
#define se second
#define pii pair<int,int>
using namespace std;
const int xx=1e6+5e2;
const int mod=1e9+7;
const int inf=8e18+7;
int read(){
	int x=0,f=1;
	char ch=getchar();
	while(ch<'0'||ch>'9'){
		if(ch=='-') f=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9'){
		x=x*10+ch-48;
		ch=getchar();
	}
	return x*f;
}
void write(int x)
{
    if(x<0)
        putchar('-'),x=-x;
    if(x>9)
        write(x/10);
    putchar(x%10+'0');
    //return;
}
struct node{
	int nex,fro,to,val;
}e[xx<<1];
int he[xx];
int tot;
void add(int u,int v,int w){
	e[++tot].nex=he[u];
	e[tot].fro=u;
	e[tot].to=v;
	e[tot].val=w;
	he[u]=tot;
}
int jc[xx],inv[xx];
void jc_init(int h,int w){
	jc[0]=1,inv[0]=inv[1]=1;
	for(int i=1;i<=h+w;++i){
		jc[i]=1ll*jc[i-1]*i%mod;
		if(i>=2){
			inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;
		}
	}
	for(int i=1;i<=h+w;++i){
		inv[i]=(1ll*inv[i-1]*inv[i])%mod;
	}
}
int C(int n,int m){
	if(m>n) return 0;
	return (jc[n]*inv[m]%mod*inv[n-m]%mod);
}
int A(int n,int m){
	if(m>n) return 0;
	return (jc[n]*inv[n-m]%mod);
}
int ksm(int a,int b,int p){
	if(b==0) return 1;
	if(b==1) return a%p;
	int ans=ksm(a,b/2,p);
	ans=ans*ans%p;
	if(b&1) ans=ans*a%p;
	return ans%p;
}
int n;
void solve(){
	n=read();
	cout<<ceil((double)n/2)<<'\n';
	int l=1,r=n/2;
	while(r<=n-1){
		cout<<l<<' '<<r<<'\n';
		++l,++r;
	}
	fflush(stdout);
	string ans;
	cin>>ans;
	ans.push_back('0');
	int ret=0;
	bool flag=0;
	for(int i=0;i<ans.size();++i){
		if(ans[i]=='1'){
			if(i&&ans[i-1]=='0'){
				cout<<i+n/2;
				return;
			}
			else if(i<ans.size()-1&&ans[i+1]=='0'){
				cout<<i+1<<'\n';
				return;
			}
		}
	}
	cout<<n;
}
signed main(){
	int T=1;
	//cin>>T;
	while(T--) solve();
	return 0;
}
