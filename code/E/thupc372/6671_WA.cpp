#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define pb push_back
const int N = 2e6+10;
int main(){
    cin.tie(0),cout.tie(0);
    ios::sync_with_stdio(0);
    int n;cin>>n;
    cout<<(n+1)/2<<endl;
    cout<<1<<" "<<n/2<<endl;
    for(int i=n/2;i>=(n%2==1?1:2);i--)
    	cout<<i<<" "<<n-i+1<<endl;
	string s;cin>>s;int cnt=0;
	for(int i=1;i<(n+1)/2;i++)
		if(s[i]=='1')cnt++;
	if(s[0]=='1')cout<<cnt+1-n%2<<endl;
	else cout<<n-cnt+n%2<<endl;
    return 0;
}