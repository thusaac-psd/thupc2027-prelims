#include<bits/stdc++.h>
#define ll long long
#define fr(i,a,b) for(int i=(a);i<=(b);i++)
#define rf(i,a,b) for(int i=(a);i>=(b);i--)
#define pii pair<int,int> 
#define pb push_back
#define mk make_pair 
#define fi first
#define se second 
using namespace std;
int n,m;
string s;
int main(){
	cin>>n;
	m = (n+1)/2;
	cout<<m<<endl;
    fr(i,1,m)cout<<i<<" "<<i-1+m<<endl;
	cin>>s;s = '-'+s;
    int l = -1,r = -1;
    fr(i,1,m)if(s[i]=='1'){
        if(l==-1)l = i;
        r = i;
    }
    if(l==-1)cout<<n<<endl;
    else if(l==1)cout<<r<<endl;
	else cout<<l+m-1<<endl;
	return 0;
}
