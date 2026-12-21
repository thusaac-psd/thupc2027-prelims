#include<bits/stdc++.h>
#define rep(x,y,z) for(register int x=(y);x<=(z);++x)
#define per(x,y,z) for(register int x=(y);x>=(z);--x)
#define N 200005
using namespace std;
int n,m;
string s; 
signed main(){
	cin>>n;
	cout<<(m=((n+1)>>1))<<endl;
	rep(i,1,m)cout<<i<<' '<<i+m-1<<endl;
	cout.flush();
	cin>>s;
	if(s[0]=='0'){
		int ans=n;
		per(i,m-1,0)if(s[i]=='1')--ans;else break;
		cout<<ans+(n&1);
	}else{
		int ans=0;
		rep(i,0,m-1)if(s[i]=='1')++ans;else break;
		cout<<ans;
	}return cout.flush(),0;
}
/*
1111
 1111
  1111
   1111
12345678
*/