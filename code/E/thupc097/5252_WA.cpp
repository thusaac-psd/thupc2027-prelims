#include<bits/stdc++.h>
#define pb push_back
#define int long long
#define pii pair<int,int>
using namespace std;
const int N=5e5+5;
int n,val[N];
void solve(){
	cin>>n;
	if(n==1){
		cout<<"0";
		cout<<endl;
	}
	cout<<(n+1)/2<<endl;
	for(int i=1;i<=(n-n%2)/2;i++){
		cout<<i<<" "<<i+(n-n%2)/2<<endl;
	}if(n%2)cout<<n<<" "<<n<<endl;
	string res;cin>>res;
	if(n%2&&res[(n-1)/2]=='1'){
		cout<<n<<endl;
		return;
	}else{
		int c=0,l_=0,r_=n+1;
		for(int i=0;i<res.size();i++){
			int rr=res[i]-'0';
			int l=i+1,r=i+1+(n-n%2)/2;
			if(rr==1){
				l_=max(l_,l);
				r_=min(r_,r);
			}
			if(rr==0){
				val[l]+=1;
				val[r+1]+=-1;
			}
		}int sum=0;
		for(int i=0;i<=l_-1;i++)sum+=val[i];
		for(int i=l_;i<=r_;i++){
			sum+=val[i];
			if(sum==0){
				cout<<i<<endl;
				return;
			}
		}
	}
}
signed main(){
	int t=1;while(t--)solve();
}