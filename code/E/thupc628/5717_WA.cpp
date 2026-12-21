#include<bits/stdc++.h>
#define I_don_t_want_to_AFO int main()
#define I_want_to_study_OI_forever return 0;
using namespace std;
int n; 
int a[100005];
void solve(){
	cin>>n;
	if(n%2==0){
		cout<<"1 2\n"; 
		int k=2;
		for(int i=1;i<n/2-1;i++){
			cout<<k<<" "<<k+2<<"\n";
			k+=2;
		}
		cout<<k<<" "<<k+1;
		cout.flush();
		for(int i=1;i<=n/2;i++){
			char c;
			cin>>c;
			a[i]=c-'0';
		}
		for(int i=1;i<=n/2;i++){
			if(a[i]==1){
				if(a[i+1]==1){
					cout<<i*2;
					return;
				} 
				if(a[i-1]==0&&a[i+1]==0){
					cout<<i*2-1;
					return;
				}
			} 
		}
		cout<<n;
	}else{
		cout<<"2 3\n"; 
		int k=3;
		for(int i=1;i<n/2-1;i++){
			cout<<k<<" "<<k+2<<"\n";
			k+=2;
		}
		cout<<k<<" "<<k+1;
        cout.flush();
		for(int i=1;i<=n/2;i++){
			char c;
			cin>>c;
			a[i]=c-'0';
		}
		for(int i=1;i<=n/2;i++){
			if(a[i]==1){
				if(a[i+1]==1){
					cout<<i*2+1;
					return;
				} 
				if(a[i-1]==0&&a[i+1]==0){
					cout<<i*2;
					return;
				}
			} 
		}
		cout<<1;
	}
}
I_don_t_want_to_AFO{
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	int _=1;
//	cin>>_;
	while(_--){
		solve();
        cout.flush();
	}
	I_want_to_study_OI_forever
}

