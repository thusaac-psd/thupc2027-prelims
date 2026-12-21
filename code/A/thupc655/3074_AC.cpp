#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define ull unsigned long long
#define mk make_pair
#define lowbit(x) (x&(-x))
#define pb emplace_back
#define pr pair<int,int>
#define let const auto
#define all(A) A.begin(),A.end()
int read(){
	int x=0,f=1; char c=getchar();
	while(('0'>c||c>'9')&&c!='-') c=getchar();
	if(c=='-') f=0,c=getchar();
	while('0'<=c&&c<='9') x=(x<<1)+(x<<3)+(c^48),c=getchar();
	return f?x:-x;
}
const int N=1e6+5;
char s[N];
int main(){
	string ans="";
	int T=read();
	while(T--){
		int p=0,q=0;
		scanf("%s",s+1);
		int n=strlen(s+1);
		for(int i=1; i<=n; i++) p^=1<<(s[i]-'a');
		scanf("%s",s+1);
		n=strlen(s+1);
		for(int i=1; i<=n; i++) q^=1<<(s[i]-'a');
		if(p==q) ans+='1';
		else ans+='0';
	} 
	cout<<ans<<'\n';
	return 0;
}
