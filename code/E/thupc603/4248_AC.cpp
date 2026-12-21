#include<bits/stdc++.h>
#define rep(i,a,b) for(long long (i)=(a);(i)<=(b);(i)++)
#define req(i,a,b) for(long long (i)=(a);(i)>=(b);(i)--)
#define ll long long
#define ull unsigned ll
using namespace std;
ll n;
string str;
int main(){
	cin>>n;
	if(n%2==0){
		ll siz=n/2;
		cout<<siz<<"\n";
		fflush(stdout);
		rep(i,1,siz){
			cout<<i<<" "<<i+n/2-1<<"\n";
			fflush(stdout);
		}
		cin>>str; str=" "+str;
		if(str[1]=='1'){
			ll maxn=1;
			rep(i,1,siz)if(str[i]=='1')maxn=i;
			cout<<maxn<<"\n";
			fflush(stdout);
		}
		else{			
			ll maxn=1;
			rep(i,1,siz)if(str[i]=='0')maxn=i;
			cout<<maxn+siz<<"\n";
			fflush(stdout);
		}
	}
	else{
		ll tmp=(n+1)/2;
		cout<<tmp<<"\n";
		fflush(stdout);
		rep(i,1,tmp){
			cout<<i<<" "<<i+n/2<<"\n";
			fflush(stdout);
		}
		cin>>str; str=" "+str;
		if(str[1]=='1'){
			ll maxn=1;
			rep(i,1,tmp)if(str[i]=='1')maxn=i;
			cout<<maxn<<"\n";
			fflush(stdout);
		}
		else{
			ll maxn=1;
			rep(i,1,tmp)if(str[i]=='0')maxn=i;
			cout<<maxn+(n+1)/2<<"\n";
			fflush(stdout);			
		}
	}
	return 0;
}