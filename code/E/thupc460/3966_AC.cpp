#include<bits/stdc++.h>
using namespace std;
#define int long long
int n,v[100005];
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>n;
	cout<<(n+1)/2<<endl;
	for(int i=1;i<=(n+1)/2;i++){
		cout<<i<<" "<<i+(n-1)/2<<"\n";
	}
	cout<<flush;
	int A=n,B=1,C=1,D=n;
	for(int i=1;i<=(n+1)/2;i++){
		char x;
		cin>>x;
		int l=i,r=i+(n-1)/2;
		if(x=='0'){
			A=min(A,l);
			B=max(B,r);
		}else{
			C=max(C,l);
			D=min(D,r);
		}
	}
	for(int i=A;i<=B;i++)v[i]=1;
	for(int i=C;i<=D;i++){
		if(!v[i])cout<<i<<endl;
	}
	return 0;
}
/*
ab->aaba->aabaaa->abaa->ba
*/