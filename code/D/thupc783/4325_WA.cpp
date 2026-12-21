#include <bits/stdc++.h>
#define SACRIFICING using
#define THE namespace
#define ROOK std
SACRIFICING THE ROOK;
typedef long long ll;
int n;
int a[4000009];
void Main(){
	cin>>n;
	int cnt=0;
	for(int i=1;i<=n;i++){
		cin>>a[i];
		cnt+=(a[i]==i);
	}
	cout<<max(cnt,n-2*(a[1]!=1)-2*(a[n]!=n))<<'\n';
}
int main(){
	int t;
	cin>>t;
	while(t--)Main();
	
	return 0;
}
