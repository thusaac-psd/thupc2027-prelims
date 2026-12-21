#include<bits/stdc++.h>
#define fi first
#define se second
using namespace std;
using ll=long long;
using pii=pair<int,int>;
inline void read(auto &a){
	a=0;register char c=getchar();bool ff=0;
	while(c<'0'||'9'<c){if(c=='-') ff=1;c=getchar();}
	while('0'<=c&&c<='9'){a=(a<<3)+(a<<1)+(c^48);c=getchar();}
	if(ff) a=-a;
}
inline void write(auto a){
	if(a<0) putchar('-'),a=-a;
	if(a>9) write(a/10);
	putchar(a%10^48);
}
inline void write(auto a,char c){
	write(a);putchar(c);
}
namespace SHEEP{
	string s1,s2; 
	int t[30];
	void solve(){
		cin>>s1>>s2;
		for(int i=0;i<30;i++) t[i]=0;
		for(auto i:s1) t[i-'a']++;
		for(auto i:s2) t[i-'a']--;
		for(int i=0;i<30;i++) if(t[i]%2){
			putchar('0');return ;
		}
		putchar('1');
	}
}
int main(){
//	int _=clock();
//	freopen(".in","r",stdin);
//	freopen(".out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	int T=1;
	cin>>T; 
	while(T--) SHEEP::solve();
//	cerr<<clock()-_<<endl;
	return 0;
}





