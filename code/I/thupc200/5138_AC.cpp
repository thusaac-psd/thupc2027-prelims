#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<ll,ll> pii;
#define fi first
#define se second
#define mkp make_pair
#define pub push_back
#define Cl(x)memset(x,0,sizeof(x))
#define all(x)x.begin(),x.end()
const int DC=1;
const ll mod=1e9+7;
const int N=500005;
ll gcd(ll a,ll b){return b?gcd(b,a%b):a;}
ll qpow(ll a,ll b){ll s=1;for(;b;b>>=1,a=a*a%mod)if(b&1)s=s*a%mod;return s;}
mt19937 rng(114514);
int rd(int l,int r){return rng()%(r-l+1)+l;}

pii s1,s2,s3,t1,t2,t3;
pii operator-(const pii&a,const pii&b){return{a.fi-b.fi,a.se-b.se};}
pii operator+(const pii&a,const pii&b){return{a.fi+b.fi,a.se+b.se};}

void INIT(){ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);}
void SOLVE(int ct){
	cin>>s1.fi>>s1.se;
	cin>>s2.fi>>s2.se;
	cin>>s3.fi>>s3.se;
	cin>>t1.fi>>t1.se;
	cin>>t2.fi>>t2.se;
	cin>>t3.fi>>t3.se;
	// cerr<<t1.fi<<","<<t1.se<<" ";
	// cerr<<t2.fi<<","<<t2.se<<" ";
	// cerr<<t3.fi<<","<<t3.se<<"\n";
	if(t3-s1==t2-s3&&t2-s3==t1-s2)t2=t1+t3-t2,t1=t2+t3-t1;
	if(t2-s1==t1-s3&&t1-s3==t3-s2)t3=t1+t2-t3,t1=t2+t3-t1;
	if(!(t1-s1==t2-s2&&t3-s3==t2-s2))t1=t2+t3-t1;
	if(t3-s1==t2-s3&&t2-s3==t1-s2)t2=t1+t3-t2,t1=t2+t3-t1;
	if(t2-s1==t1-s3&&t1-s3==t3-s2)t3=t1+t2-t3,t1=t2+t3-t1;
	if(t1-s1==t2-s2&&t3-s3==t2-s2){
		pii qwq=t1-s1,A=s2-s1,B=s3-s1;
		__int128 b1=((__int128)A.se*qwq.fi-(__int128)A.fi*qwq.se),b2=((__int128)A.se*B.fi-(__int128)A.fi*B.se);
		if(b1%b2)cout<<"NO\n";
		else{
			__int128 b=b1/b2;
			__int128 a1=qwq.fi-b*B.fi,a2=A.fi;
			if(!a2)a1=qwq.se-b*B.se,a2=A.se;
			if(a1%a2)cout<<"NO\n";
			else{
				__int128 a=a1/a2;
				if((a+2*b)%3==0)
					cout<<"YES\n";
				else cout<<"NO\n";
			}
		}
	}else{
		cout<<"NO\n";
	}
}
int main(){
	// freopen("tmp.in","r",stdin);
	// freopen(".out","w",stdout);
	INIT();
	int T;DC?cin>>T,1:T=1;
	for(int _c=1;_c<=T;_c++)SOLVE(_c);
	// cerr<<clock()*1.0/CLOCKS_PER_SEC<<"s\n";
	return 0;
}

