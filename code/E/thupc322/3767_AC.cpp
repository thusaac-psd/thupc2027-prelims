#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=4e5+5;
int read(){
	int ret=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-')f=-f;ch=getchar();}
	while(ch>='0'&&ch<='9')ret=ret*10+ch-'0',ch=getchar();
	return ret*f;
}
void write(int x){
	if(x<0)putchar('-'),x=-x;
	if(x>9)write(x/10);
	putchar(x%10+'0');
}
int n;
signed main(){
	n=read();
	if(n%2==0){
		int m=n/2;
		cout<<n/2<<endl;
		for(int i=1;i<=n/2;i++)cout<<i<<" "<<i+n/2-1<<endl;
		string s;cin>>s;
		int pre=0,suf=0;
		for(int i=0;i<m;i++)if(s[i]=='1')pre++;else break;
		for(int i=m-1;i>=0;i--)if(s[i]=='1')suf++;else break;
		if(pre==suf && pre==0){cout<<n<<endl;return 0;}
		if(pre==suf && pre==m){cout<<n/2<<endl;return 0;}
		if(pre!=0){cout<<pre<<endl;return 0;}
		if(suf!=0){cout<<n-suf<<endl;return 0;}
	}
	if(n%2==1){
		int m=(n+1)/2;
		cout<<(n+1)/2<<endl;
		for(int i=1;i<=m;i++)cout<<i<<" "<<i+n/2<<endl;
		string s;cin>>s;int pre=0,suf=0;
		for(int i=0;i<m;i++)if(s[i]=='1')pre++;else break;
		for(int i=m-1;i>=0;i--)if(s[i]=='1')suf++;else break;
		if(pre==suf && pre==m){cout<<(n+1)/2<<endl;return 0;}
		if(pre!=0){cout<<pre<<endl;return 0;}
		if(suf!=0){cout<<n+1-suf<<endl;return 0;}
	}
	return 0;
}