#include<bits/stdc++.h>
using namespace std;
int n;
int main(){
	cin>>n;
	cout<<n-1<<endl;
	for(int i=1;i<n;i++) cout<<i<<" "<<i<<endl;
	for(int i=1;i<n;i++){
		char x;cin>>x;
		if(x=='1'){cout<<i<<endl;return 0;}
	}
	cout<<n<<endl;
	return 0;
}