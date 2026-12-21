//Linkwish's code
#include<bits/stdc++.h>
#define endl '\n'
#define si inline
#define fi first
#define se second
using namespace std;
typedef long long ll;typedef __int128 li;typedef long double ld;
typedef pair<int,int> pii;typedef pair<ll,ll> pll;typedef unsigned long long ull;
typedef const int ci;typedef const ll cl;ci iinf=INT_MAX;cl linf=1e18;
template<typename T>si bool gmax(T &x,const T y){if(x<y)return x=y,true;return false;}
template<typename T>si bool gmin(T &x,const T y){if(y<x)return x=y,true;return false;}

bool st;

namespace LinkWish{

    //#define MULTITASKS

    int NowCase,TotalCase;
    si void SetTestCase(int Case){NowCase=Case;}
	
    void Main(){
		cout<<"Mirror\n";
    }

    void mian(){
        #ifdef MULTITASKS
        cin>>TotalCase;
        for(int i=1;i<=TotalCase;i++)SetTestCase(i),Main();
        #else
        TotalCase=1,SetTestCase(1),Main();
        #endif
    }
}

bool ed;

signed main(){
    //cerr<<(&st-&ed)/1024.0/1024<<endl;
    //#ifndef ONLINE_JUDGE
    //freopen("in.in","r",stdin);
	//// freopen("out.out","w",stdout);
    //#endif
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    LinkWish::mian();
    return 0;
}