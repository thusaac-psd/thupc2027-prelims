#include<bits/stdc++.h>

#define reinvnt_WBJ0429_NICKSON_AK_THUPC2026
#define hyc_qcz_jmr_baoyouwo_AC

#define made_by_ztyroy return 0;
#define int long long

#define rep(i,f,s) for(int i=f;i<=s;i++)
#define fep(i,f,s) for(int i=f;i<s;i++)
#define per(i,f,s) for(int i=f;i>=s;i--)
#define pef(i,f,s) for(int i=f;i>s;i--)

namespace FastIO{
	template <typename T> inline void read(T &x){
		x=0;
		T f=1;
		T c=getchar();
		for(;!isdigit(c);c=getchar()){
			if(c=='-'){
				f=-1;
			}
		}
		for(;isdigit(c);c=getchar()){
			x=(x<<1)+(x<<3)+(c^48);
		}
		x*=f;
	}
	template <typename T,typename... Args> inline void read(T &x,Args &...args){
		read(x);
		read(args...);
	}
	template <typename T> inline void print(T x){
		if(x<0){
			putchar('-');
			x=-x;
		}
		if(x>9){
			print(x/10);
		}
		putchar((x%10)^48);
	}
	template <typename T,typename... Args> inline void print(T x,Args ...args){
		print(x);
		putchar('\n');
		print(args...);
	}
}

using namespace std;
using namespace FastIO;
int n;
namespace odd{
	string res;
	void solve(){
		cout<<n/2+1<<endl;
		rep(i,1,n/2+1)cout<<i<<" "<<n/2+i<<endl;
		cin>>res,res=' '+res;fep(i,1,n/2+1){
			if(res[i]=='1'&&res[i+1]=='0')return cout<<i<<endl,void();
			if(res[i]=='0'&&res[i+1]=='1')return cout<<n/2+i+1<<endl,void();
		}
	}
}
namespace even{
	string res;
	void solve(){
		cout<<n/2<<endl;
		rep(i,1,n/2)cout<<i+1<<" "<<n/2+i<<endl;
		cin>>res,res=' '+res;fep(i,1,n/2){
			if(res[i]=='1'&&res[i+1]=='0')return cout<<i+1<<endl,void();
			if(res[i]=='0'&&res[i+1]=='1')return cout<<n/2+i+1<<endl,void();
		}cout<<1<<endl;
	}
}
signed main(){
	reinvnt_WBJ0429_NICKSON_AK_THUPC2026
	hyc_qcz_jmr_baoyouwo_AC
	read(n);
	if(n&1)odd::solve();
	else even::solve();
	made_by_ztyroy
}
