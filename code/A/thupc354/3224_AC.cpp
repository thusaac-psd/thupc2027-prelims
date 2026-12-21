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
int T,n,num[30];
string s;
void solve(){
	rep(i,0,25)num[i]=0;
	cin>>s,n=s.size(),s=' '+s;
	rep(i,1,n)num[s[i]-'a']^=1;
	cin>>s,n=s.size(),s=' '+s;
	rep(i,1,n)num[s[i]-'a']^=1;
	rep(i,0,25)if(num[i])return putchar('0'),void();
	putchar('1');
}
signed main(){
	reinvnt_WBJ0429_NICKSON_AK_THUPC2026
	hyc_qcz_jmr_baoyouwo_AC
//	freopen("qqq.out","w",stdout);
	read(T);rep(i,1,T)solve();
	made_by_ztyroy
}
