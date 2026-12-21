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
	m=(n+1)/2;
	cout<<m<<'\n';
	fflush(stdout);
	for(i=1;i<=m;i++){
		cout<<i<<" "<<(n-1)/2+i<<'\n';
		fflush(stdout);
	}
	cin>>a+1;
	i=1;
	while(a[i]=='0' && i<=m) i++;
	if(i==m+1){
		cout<<n<<'\n';
		return;
	}
	j=i;
	while(a[j]=='1' && j<=m)j++;
	if(j==m+1){
		cout<<i+(n-1)/2<<'\n';
	}
	else{
		cout<<j-1<<'\n';
	}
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


