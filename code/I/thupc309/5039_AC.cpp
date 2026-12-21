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
int a[4][2],b[4][2];
#define Int __int128
bool check(Int x,Int y,Int X,Int Y,Int a,Int b){
	/*
	ix+jX=a
	iy+jY=b
	ixy+jXy=ay
	ixy+jxY=xb
	*/
	if((x*b-a*y)%(X*y-x*Y))return 0;
	Int j=(x*b-a*y)/(x*Y-X*y);
	if(x){if((a-X*j)%x)return 0;}
	else {if((b-Y*j)%y)return 0;}
	return 1;
//	REP(i,-100,100){
//		REP(j,-100,100)if(x*i+X*j==a&&y*i+Y*j==b)return 1;
//	}
//	return 0;
}
void Main(){
	REP(i,0,3)REP(j,0,2)cin>>a[i][j];
	REP(i,0,3)REP(j,0,2)cin>>b[i][j];
	if(!check(a[0][0]+a[2][0]-2*a[1][0],a[0][1]+a[2][1]-2*a[1][1],a[0][0]+a[1][0]-2*a[2][0],a[0][1]+a[1][1]-2*a[2][1],b[0][0]-a[0][0],b[0][1]-a[0][1]))over("No")
	REP(j,0,2)a[3][j]=a[0][j],b[3][j]=b[0][j];
	REP(i,0,3){
		REP(j,0,2){
			a[i][j]-=a[i+1][j];
			b[i][j]-=b[i+1][j];
		}
	}
//	REP(i,0,3)REP(j,0,2)cout<<a[i][j]<<' ';
//	cout<<endl;
//	REP(i,0,3)REP(j,0,2)cout<<b[i][j]<<' ';
//	cout<<endl;
	vector<int>t={0,1,2};
	do{
		bool ok=1;
		REP(i,0,3){
			REP(j,0,2)if(a[i][j]!=b[t[i]][j])ok=0;
		}
		if(ok)over("Yes")
	}while(next_permutation(all(t)));
	over("No")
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
	return cin.tie(0),cout.tie(0),ios::sync_with_stdio(0),TC(),0;
}
/*
1. CLEAR the arrays (ESPECIALLY multitests)
2. DELETE useless output
 */
