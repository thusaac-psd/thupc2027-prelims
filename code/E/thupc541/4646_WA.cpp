#include<bits/stdc++.h>
using namespace std;

int n;
int a[100005];

void solve(){
	int m=(n+1)>>1;
	cout<<m<<'\n';
	cout.flush();
	for(int i=1;i<=m;i++){
		cout<<i<<" "<<m+i<<'\n';
		cout.flush();
	}
	for(int i=1;i<=m;i++){
		cin>>a[i];
	}
	cout.flush();
	if(a[1]==0 && a[m]==0){
		cout<<n<<'\n';
		cout.flush();
		return;
	}
	int i;
	if(a[1]==1){
		for(i=1;i<=m;i++){
			if(!a[i]){
				cout<<i-1<<'\n';
				cout.flush();
				return;
			}
		}
		cout<<i-1<<'\n';
		cout.flush();
		return;
	}
	else{
		for(i=1;i<=m;i++){
			if(!a[m-i+1]){
				cout<<2*m-i+1<<"\n";;
				cout.flush();
				return;
			}
		}
	}
	return;
}

int main(){
	cin>>n;
	solve();
	return 0;
}