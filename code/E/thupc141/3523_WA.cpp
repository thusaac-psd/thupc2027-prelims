#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cstring>
#include <iomanip>
#include <set>
#include <map>
#include <cmath>
#include <vector>
#define ll long long
#define debug cout<<"?";
#define pb push_back
#define lb lower_bound
#define mp make_pair
#define ub upper_bound //严格
using namespace std;
inline ll gi(){
    ll x=0,f=1;
    char ch=getchar();
    while(ch<'0' || ch>'9'){
        if (ch=='-')
            f=-1;
        ch=getchar();
    }
    while(ch>='0' && ch<='9'){
        x=(x<<1)+(x<<3)+(ch^48);
        ch=getchar();
    }
    return x*f;
}
ll n,m,Q,k,W;
ll mo=1000000007;
const int N=1000010;
char a[N];
void sol(){
	ll i,j;
	n=gi();
	cout<<n-1<<'\n';
	fflush(stdout);
	for(i=1;i<n;i++){
		cout<<i<<" "<<i<<'\n';
		fflush(stdout);
	}
	cin>>a;
	for(i=1;i<n;i++){
		if(a[i-1]=='1'){
			cout<<i<<'\n';
			return;
		}
	}
	cout<<n<<'\n';
}
int main()
{
	ll t=1,i,j;
//	t=gi();
	while(t--){
		sol();
		fflush(stdout);
//		cout<<'\n';
	}
    return 0;
}
/*

*/


