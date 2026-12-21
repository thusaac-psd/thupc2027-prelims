#include<bits/stdc++.h>
using namespace std;
typedef int i32;
typedef long long i64;
typedef __int128 i128;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef long double f128;
#define endl '\n'
i32 n,t,l,r;
string s;
i32 main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>n,t=n/2;
	cout<<n-t<<endl;
	for(i32 i=1;i+t-1<n;i++)cout<<i<<" "<<i+t-1<<endl;
	cout.flush();
	cin>>s,s=" "+s;
	for(i32 i=1;i<=n-t;i++){
		if(l==0&&s[i]=='1')l=i;
		if(s[i]=='1')r=i;
	}
	if(l==0)cout<<n;
	else if(l==1)cout<<r;
	else cout<<n-t+l-1;
	cout.flush();
	return 0;
}