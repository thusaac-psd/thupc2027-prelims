/*
 *                                                     __----~~~~~~~~~~~------___
 *                                    .  .   ~~//====......          __--~ ~~
 *                    -.            \_|//     |||\\  ~~~~~~::::... /~
 *                 ___-==_       _-~o~  \/    |||  \\            _/~~-
 *         __---~~~.==~||\=_    -_--~/_-~|-   |\\   \\        _/~
 *     _-~~     .=~    |  \\-_    '-~7  /-   /  ||    \      /
 *   .~       .~       |   \\ -_    /  /-   /   ||      \   /
 *  /  ____  /         |     \\ ~-_/  /|- _/   .||       \ /
 *  |~~    ~~|--~~~~--_ \     ~==-/   | \~--===~~        .\
 *           '         ~-|      /|    |-~\~~       __--~~
 *                       |-~~-_/ |    |   ~\_   _-~            /\
 *                            /  \     \__   \/~                \__
 *                        _--~ _/ | .-~~____--~-/                  ~~==.
 *                       ((->/~   '.|||' -_|    ~~-/ ,              . _||
 *                                  -_     ~\      ~~---l__i__i__i--~~_/
 *                                  _-~-__   ~)  \--______________--~~
 *                                //.-~~~-~_--~- |-------~~~~~~~~
 *                                       //.-~~~--\
 *                       ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 *
 *                               神兽保佑            永无 BUG
 */

/*
 * @Description: I want to be the weakest vegetable in the world!
 * @Author: I.Z.
*/
#include<bits/stdc++.h>
using namespace std;
#define MOD         998244353
#define int         long long
#define pii         pair<int,int>
#define all(v)      v.begin(),v.end()
#define pb          push_back
#define REP(i,b,e)  for(int i=(b);i<(int)(e);++i)
#define over(x)     {cout<<(x)<<endl;return;}
#define lowbit(x)   ((x)&(-(x)))
#define cntbit(x)   __builtin_popcount(x)
#define deal(v)     sort(all(v));v.erase(unique(v.begin(),v.end()),v.end())
#define lbound(v,x) lower_bound(all(v),x)-v.begin()
mt19937 sd(random_device{}());
int qpow(int a,int b,int m=MOD,int res=1){
	a%=m;
	while(b>0)res=(b&1)?(res*a%m):(res),a=a*a%m,b>>=1;
	return res;
}
int exgcd(int x,int y,int &a,int &b){
	if(y==0){
		a=1;b=0;
		return x;
	}
	int d=exgcd(y,x%y,a,b);
	int z=b;
	b=a-b*(x/y);
	a=z;
	return d;
}
int _x_,_y_;
inline int inverse(int x,int y=MOD){
	exgcd(x,y,_x_,_y_);
	return (_x_+y)%y;
}
int fac[2000005],inv[2000005];
void init(int n){
	fac[0]=inv[0]=1;
	REP(i,1,n+1)fac[i]=fac[i-1]*i%MOD;
	inv[n]=qpow(fac[n],MOD-2);
	for(int i=n-1;i>=1;--i)inv[i]=inv[i+1]*(i+1)%MOD;
}
int binom(int x,int y){
	return x<y||y<0? 0:fac[x]*inv[y]%MOD*inv[x-y]%MOD;
}
string s;
int n;
vector<int>ans;
void check(vector<int>a,string s){
	string t=string(n,'0');
	for(auto i:a){
		for(int j=i-1;j>=0;--j)if(t[j]==t[i]){
			t[j]^=1;break;
		}
		REP(j,i+1,n)if(t[j]==t[i]){
			t[j]^=1;break;
		}
		t[i]^=1;
	}
	if(s!=t||a.size()>=n){
		cout<<s<<' '<<t<<' '<<a.size()-n<<endl;
//		for(auto i:a)cout<<i<<' ';
//		cout<<endl;
	}
}
void Main(){
	cin>>n>>s;string ss=s;
	ans.clear();
	int ok=-1;
	REP(i,0,n){
		int pok=1;
		if(i!=n-1&&s[i+1]!=s[i])pok=0;
		if(i&&s[i-1]!=s[i])pok=0;
		if(pok){
			if(s[i]=='0'&&ok!=-1&&s[ok]=='1')continue;
			if(ok==-1||i<n-1)ok=i;
		}
	}
	if(ok==-1)over(-1)
	int l=ok,r=ok;
	if(s[ok]=='1'){
		ans.pb(ok);
		s[ok]='0';
		if(ok)s[ok-1]='0';
		if(ok+1<n)s[ok+1]='0';
	}
	while(l&&s[l-1]=='0')--l;
	while(r+1<n&&s[r+1]=='0')++r;
	int ll=n,rr=-1,l2=n,r2=-1;
	REP(i,0,n)if(s[i]=='1'){
		rr=i;ll=min(ll,i);
	}else{
		r2=i;l2=min(l2,i);
	}
//	cout<<l<<' '<<r<<' '<<s<<' '<<ans.size()<<endl;
	while(l&&r+1<n){
		if(l==2&&s[l-2]=='1'){
			ans.pb(0);s[0]=s[1]='0';
			break;
		}
		int op=0;
//		cout<<l2<<' '<<r2<<' '<<l<<' '<<r<<endl;
		if(l2>=l&&r2<=r){//两边全 1
			if(l&1)op=1;
		}
		if(l>=2&&s[l-2]=='1'&&(l%2==0||(r+2>=n||s[r+2]=='0'))){
			ans.pb(r-1);ans.pb(l-1);ans.pb(r);
			s[r+1]='0';s[l-1]=s[l-2]='0';
		}else if(r+2<n&&s[r+2]=='1'){
			ans.pb(l+1);ans.pb(l);ans.pb(r+1);
			s[r+1]=s[r+2]='0';s[l-1]='0';
		}else if(l-1>ll||(r==n-2)){
			ans.pb(l+1);ans.pb(l);
			s[l-1]='0';s[r]='1';--r;
		}else{
			ans.pb(r-1);ans.pb(r);
			s[r+1]='0';s[l]='1';++l;
		}
		while(l&&s[l-1]=='0')--l;
		while(r+1<n&&s[r+1]=='0')++r;
//		cout<<l<<' '<<r<<' '<<s<<' '<<ans.size()<<endl;
	}
	int op=0;
	if(r==n-1){
		op=1;
		for(auto &i:ans)i=n-i-1;
		reverse(all(s));
		l=n-l-1;r=n-r-1;swap(l,r);
	}
//	cout<<s<<endl;
	int curop=-1;
	while(r+1<n){
		while(r+1<n&&s[r+1]=='0')++r;
		if(r==n-1)break;
		int x=r+1;while(x+1<n&&x-r<=3&&s[x+1]=='1')++x;
		if(x-r>=3){
			r+=3;ans.pb(r-1);
			s[r]=s[r-1]=s[r-2]='0';
		}else if(x-r==2){
			if(curop!=-1){
//				cout<<'!'<<r<<' '<<x<<endl;
				ans.pb(2);
				ans.pb(1);ans.pb(r+1);
				s[r+1]=s[r+2]='0';r+=2;
				curop=-1;
				continue;
			}
			if(x==n-1){
				ans.pb(n-1);
				break;
			}
			if(r==1){
				ans.pb(0);ans.pb(2);
				curop=1;
				s[2]=s[3]='0';r+=2;
			}else{
				ans.pb(1);ans.pb(0);ans.pb(r+1);
				s[r+1]=s[r+2]='0';
				r+=2;
			}
		}else{
			if(curop!=-1){
				ans.pb(r-1);ans.pb(r);ans.pb(0);s[r+1]='0';
				curop=-1;continue;
			}
			ans.pb(r-1);ans.pb(r);
			s[++r]='0';
		}
		while(r+1<n&&s[r+1]=='0')++r;
//		cout<<s<<' '<<l<<' '<<r<<' '<<ans.size()<<endl;
	}
	if(curop!=-1){
		ans[ans.size()-1]=1;ans.pb(1);ans.pb(2);
	}
//	cout<<s<<' '<<l<<' '<<r<<' '<<ans.size()<<endl;
	if(op){
		for(auto &i:ans)i=n-i-1;
	}
	reverse(all(ans));
//	check(ans,ss);
	cout<<ans.size()<<endl;
	for(auto i:ans)cout<<i+1<<' ';
	cout<<endl;
}
void TC() {
    int tc=1;
    cin>>tc;
	while(tc--){
		Main();
		cout.flush();
	}
}
signed main() {
//	freopen("1.in","r",stdin);
	return cin.tie(0),cout.tie(0),ios::sync_with_stdio(0),TC(),0;
}
/*
1. CLEAR the arrays (ESPECIALLY multitests)
2. DELETE useless output
 */