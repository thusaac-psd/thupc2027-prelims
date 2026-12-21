#include<bits/stdc++.h>
using namespace std;

int n,k,l,r;

void upd(int L,int R){
	l=max(l,L);
	r=min(r,R);
}

int main(){
	cin>>n;
	k=(n+1)/2;
	cout<<k<<endl;
	for (int i=1;i<=k;i++){
		cout<<i<<' '<<i+k-1<<endl;
	}
	l=1;r=n;
	for (int i=1;i<=k;i++){
		char c;
		cin>>c;
		if (c=='1'){
			upd(i,i+k-1);
		}else{
			if (i-1>=l)  upd(1,i-1);
			else  upd(i+k,n);
		}
	}
	cout<<l<<endl;
	return 0;
}