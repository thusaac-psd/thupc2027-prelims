#include<bits/stdc++.h>
typedef long long ll;
const ll N=1e6+5,mod=1e9+7,inf=(1ll<<60);
using namespace std;
ll n0,n,m;
char a[N];   
inline ll l_(ll x){
	x--;
	for(int i=1;i<50;i++){
		if(x<(1ll<<i)) return i;
	}
} 
int main(){
	cin>>n0,n=(1ll<<(l_(n0)));
	m=(n>>1);
	cout<<m<<endl<<flush; 
	for(int i=2;i<=(n>>1);i++){
		cout<<i<<' '<<min(n-i+1,n0)<<endl<<flush;
	}
	cout<<1<<' '<<min(n0,(n>>1))<<endl<<flush;
	cin>>(a+1);
	if(a[m]){
		for(int i=1;i<m;i++) {
			if(a[i]=='0'){
				cout<<i<<flush;
				return 0;
			}
		}
		cout<<m<<flush;
	}else{
		for(int i=1;i<=m;i++){
			if(a[i]=='0'){
				cout<<n-i+1<<flush;
				return 0;
			}
		}
		cout<<m+1<<flush;
	}
}
