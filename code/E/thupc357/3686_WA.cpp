#include<bits/stdc++.h>
#define int long long
// #define endl '\n'
using namespace std;
// namespace Fast_IO{
// 	int read(){
// 		int x=0;bool f=0;char c=getchar();
// 		while(!isdigit(c)){if(c=='-')f=1;c=getchar();}
// 		while(isdigit(c))x=x*10+(c^48),c=getchar();
// 		return f?-x:x;
// 	}
// 	void write(int x){
// 		if(x<0)putchar('-'),x=-x;
// 		if(x>9)write(x/10);
// 		putchar(x%10+48);
// 		return;
// 	}
// }using namespace Fast_IO;
const int N=5e5+5;
const int inf=1e18;
signed Main(){
	int n;
	cin>>n;
	cout<<n<<endl;
	for(int i=1;i<=n;i++)
		cout<<i<<' '<<i<<endl;
	string s;
	cin>>s;
	for(int i=1;i<=n;i++)
		if(s[i-1]=='1'){
			cout<<i<<endl;
			return 0;
		}
	return 0;
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	// freopen("in.in","r",stdin);
	// freopen("out.out","w",stdout);
	clock_t Start=clock();
	int Tc,T=1;
	while(T--)
		Main();
	// flush();
	cerr<<(double)(clock()-Start)/CLOCKS_PER_SEC<<endl;
	return 0;
}