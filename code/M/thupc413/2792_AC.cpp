#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define db double
inline ll read(){
	char ch=getchar(); ll a=0; int fg=0;
	while(ch>'9'||ch<'0') {	if(ch=='-') fg=1;ch=getchar();	}
	while('0'<=ch&&ch<='9') a=(a<<1)+(a<<3)+(ch^48),ch=getchar();
	if(fg) a=-a; return a;
}
#define mod 998244353
#define MAXN 200010
int n,m;
void MAIN(){
	;
}
signed main(){
	#ifdef freopen_flag
	freopen("test.in","r",stdin);
	#endif
	int _T=1;
	//_T=read();
	string s="Mirror";
	cout<<s<<endl;
	//while(_T--) MAIN();
	return 0;
}