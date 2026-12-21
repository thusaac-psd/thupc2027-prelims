#include<bits/stdc++.h>
using namespace std;
#define int long long
#define bui __builtin_popcountll
#define pii pair<int,int>
#define se second
#define fi first
#define mid ((l+r)>>1)
#define qwq cout<<"----------------------------------------------------------------------";
const int inf=1e18;
int read(){
	int x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
	return x*f;
}
void prt(int x){
	if(x<0)putchar('-'),x=-x;
	if(x<10)putchar(x+'0');
	else prt(x/10),putchar(x%10+'0');
}
int ksm(int x,int y,int mod){
	int ans=1;
	while(y){
		if(y&1ll)ans=ans*x%mod;
		y>>=1;
		x=x*x%mod;
	}
	return ans;
}
const int N=1e6+5;
int gcd(int x,int y){return (y)?gcd(y,x%y):x;}
int max(int x,int y){return (x>y)?x:y;}
int min(int x,int y){return (x<y)?x:y;}
int a[N];
int n,ans,tot;
char c[N]; 
void sl(){
	cin>>n;
	cout<<(n+1)/2<<"\n";
	if(n&1ll){
		for(int i=2;i<=n/2+1;i++){
			cout<<i<<" "<<n-i+1<<endl;fflush(stdout); 
		}
		cout<<"1 "<<n/2<<endl;fflush(stdout);
		scanf("%s",c+1);
		int x=1;
		for(int i=1;i<=n/2;i++){
			if(c[i]=='1')x=i+1;
		}
		if(c[n/2+1]=='1'){
			cout<<x<<endl;
		}
		else cout<<n-x+1<<endl;
		fflush(stdout);
	}else {
		for(int i=2;i<=n/2;i++){
			cout<<i<<" "<<n-i+1<<endl;fflush(stdout); 
		}
		cout<<"1 "<<n/2<<endl;fflush(stdout);
		scanf("%s",c+1);
		int x=1;
		for(int i=1;i<n/2;i++){
			if(c[i]=='1')x=i+1;
		}
		if(c[n/2]=='1'){
			cout<<x<<endl;
		}
		else cout<<n-x+1<<endl;
		fflush(stdout);
	}
}
signed main(){
	int t=1;
//	t=read();
	while(t--)sl();
	return 0;
}
/*
你的变量是否是局部变量？递归之后改掉就不是一个值了？（可持久化）
*/
