#include<bits/stdc++.h>
using namespace std;
int n,m,a[1000010];
int main(){
	cin>>n; m=(n+1)/2;
	cout<<m<<endl;
	for(int i=1;i<=m;i++){
		cout<<i<<' '<<i+m-1<<endl;
	}
	for(int i=1;i<=m;i++){
		char c; cin>>c;
		a[i]=c-'0';
	}
	if(a[1]){
		int ans=m;
		for(int i=2;i<=m;i++){
			if(!a[i]){
				ans=i-1;
				break;
			}
		}
		cout<<ans<<endl;
	}else{
		int ans=n;
		for(int i=2;i<=m;i++){
			if(a[i]){
				ans=i+m-1;
				break;
			}
		}
		cout<<ans<<endl;
	}
	return 0;
}