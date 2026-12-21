#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=2e5+10;
ll read();

struct node{int l,r;};
node a[N];
bool b[N];
int m=0;
int main(){
	ll n=read(),m=n/2+1;
	cout<<m<<'\n';
	for(int i=1;i<=m;i++){
		a[i]={i,n-m+i};
		cout<<a[i].l<<' '<<a[i].r<<'\n';
	}ll ans=0;fflush(stdout);
	string s;cin>>s;
	for(int i=1;i<=m;i++){
		b[i]=(s[i-1]-'0');
//		cout<<b[i]<<' ';
	}
	for(int i=1;i<=m;i++){
		int l=a[i].l,r=a[i].r;
		if(i+1<=m&&!b[i]&&b[i+1])ans=r+1;
		if(i-1>=1&&b[i-1]&&!b[i])ans=l-1;
	}if(ans==0)ans=m; cout<<ans<<'\n';fflush(stdout);
	
    return !"ysNB";
}
ll read(){
	ll x=0,f=1;char ch=getchar();
    while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
    while(ch>='0'&&ch<='9'){x=(x<<3)+(x<<1)+ch-'0';ch=getchar();}
    return x*f;
}

