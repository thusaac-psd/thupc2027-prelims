#include<bits/stdc++.h>
using namespace std;
char a[100010];
int main(){
	int n;
	cin>>n;
	if(n%2==0){
		cout<<n/2<<endl;
		for(int i=1;i<=n/2;i++){
			cout<<i<<' '<<i+n/2-1<<endl;
		}
		for(int i=1;i<=n/2;i++)cin>>a[i];
		if(a[1]=='1'){
			for(int i=1;i<=n/2;i++){
				if(a[i]=='0'){
					cout<<i-1<<endl;
					return 0;
				}
			}
			cout<<n/2<<endl;
		}else{
			for(int i=1;i<=n/2;i++){
				if(a[i]=='1'){
					cout<<i+n/2-1<<endl;
					return 0;
				}
			}
			cout<<n<<endl;
		}
	}else{
		cout<<n/2+1<<endl;
		for(int i=1;i<=n/2+1;i++){
			cout<<i<<' '<<i+n/2<<endl;
		}
		for(int i=1;i<=n/2+1;i++)cin>>a[i];
		if(a[1]=='1'){
			for(int i=1;i<=n/2+1;i++){
				if(a[i]=='0'){
					cout<<i-1<<endl;
					return 0;
				}
			}
			cout<<n/2+1<<endl;
		}else{
			for(int i=1;i<=n/2+1;i++){
				if(a[i]=='1'){
					cout<<i+n/2<<endl;
					return 0;
				}
			}
			cout<<n<<endl;
		}
	}
	return 0;
}