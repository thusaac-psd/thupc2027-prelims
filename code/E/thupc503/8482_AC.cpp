#include<bits/stdc++.h>
#define int long long
using namespace std;
int n,k;
struct A{
	int l,r,ans;
}a[100005];
signed main(){
	cin>>n;
	if(n==2){
		cout<<"1\n";
		fflush(stdout);
		cout<<"1 1\n";
		fflush(stdout);
		int x;
		cin>>x;
		if(x==0) cout<<"2\n";
		if(x==1) cout<<"1\n";
		fflush(stdout);
		return 0;
	}
	a[++k]={1,2};
	int now=2;
	for(;now+4<=n;now+=2){
		a[++k]={now,now+2};
	}
	if(n-now==1||n-now==2){
		a[++k]={now,now+1};
	}
	if(n-now==3){
		a[++k]={now,now+1};
		a[++k]={now+1,now+2};
	}
	cout<<k<<"\n";
		fflush(stdout);
	for(int i=1;i<=k;i++){
		cout<<a[i].l<<" "<<a[i].r<<"\n";
		fflush(stdout);
	}
	for(int i=1;i<=k;i++){
		char c;
		cin>>c;
		a[i].ans=(c=='1')?1:0;
	}
	if(a[1].ans&&!a[2].ans){
		cout<<1<<"\n";
		fflush(stdout);
		return 0;
	}
	for(int i=2;i<=k;i++){
		if(a[i].ans&&a[i-1].ans){
			cout<<a[i].l<<"\n";
			fflush(stdout);
			return 0;
		}
		if(a[i].ans&&!a[i+1].ans){
			cout<<a[i].l+1<<"\n";
			fflush(stdout);
			return 0;
		}
		if(a[i].ans){
			cout<<a[i].r<<"\n";
			fflush(stdout);
			return 0;
		}
	}
	cout<<n<<"\n";
	fflush(stdout);
	return 0;
}