#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1100007;
const ll mod=998244353;
int n,x,y;
char c;
int main(){
	cin>>n;
	if(n==2){
		cout<<1<<endl<<1<<' '<<1<<endl;
		cin>>c;
		if(c=='0') cout<<2<<endl;
		else cout<<1<<endl;
		return 0;
	}
	cout<<(n+1)/2<<endl;
	for(int i=1;i<=(n+1)/2;i++){
		if(i==1) cout<<1<<' '<<2<<endl;
		else if(i==(n+1)/2) cout<<(i-1)*2<<' '<<(i-1)*2+1<<endl;
		else cout<<(i-1)*2<<' '<<(i-1)*2+2<<endl;
	}
	for(int i=1;i<=(n+1)/2;i++){
		cin>>c;
		if(c=='1'){
			if(!x) x=i;
			else y=i;
		}
	}
	if(!x) cout<<n<<endl;
	else if(!y){
		if(x==1) cout<<1<<endl;
		else cout<<(x-1)*2+1<<endl;
	}
	else{
		cout<<(y-1)*2<<endl;
	}
	return 0;
}