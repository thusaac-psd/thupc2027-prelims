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
int T,a,cnt;
vector<int>st,tar;
bool check(){
	return ((st[1]%2+2)%2==(tar[1]%2+2)%2)&((st[2]%2+2)%2==(tar[2]%2+2)%2)&
	(st[1]-tar[1]==st[3]-tar[3]&&st[1]-tar[1]==st[5]-tar[5])&
	(st[2]-tar[2]==st[4]-tar[4]&&st[2]-tar[2]==st[6]-tar[6])&
	(((st[1]-tar[1])%2+2)%2==0&&((st[2]-tar[2])%2+2)%2==0)&
	((((st[1]-tar[1])/2)%3+3)%3==(((st[2]-tar[2])/2)%3+3)%3);
}

void A(){st[1]=st[3]+st[5]-st[1],st[2]=st[4]+st[6]-st[2];} 
void B(){st[3]=st[1]+st[5]-st[3],st[4]=st[2]+st[6]-st[4];} 
void C(){st[5]=st[1]+st[3]-st[5],st[6]=st[2]+st[4]-st[6];} 
void solve(){
	vector<int>().swap(st),st.emplace_back(0);rep(i,1,6)read(a),st.emplace_back(a);
	vector<int>().swap(tar),tar.emplace_back(0);rep(i,1,6)read(a),tar.emplace_back(a);
	if(check())return printf("Yes\n"),void();
	A();if(check())return printf("Yes\n"),void();A();
	B();if(check())return printf("Yes\n"),void();B();
	C();if(check())return printf("Yes\n"),void();C();
	B(),A();if(check())return printf("Yes\n"),void();A(),B();
	A(),B();if(check())return printf("Yes\n"),void();B(),A();
	C(),A();if(check())return printf("Yes\n"),void();A(),C();
	A(),C();if(check())return printf("Yes\n"),void();C(),A();
	B(),C();if(check())return printf("Yes\n"),void();C(),B();
	C(),B();if(check())return printf("Yes\n"),void();B(),C();
	printf("No\n");
}
signed main(){
	reinvnt_WBJ0429_NICKSON_AK_THUPC2026
	hyc_qcz_jmr_baoyouwo_AC
	read(T);rep(i,1,T)solve(); 
	made_by_ztyroy
}
