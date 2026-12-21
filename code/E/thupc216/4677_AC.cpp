#include<bits/stdc++.h>
using namespace std;
const int N=100010;
char s[N];
int main(){
	int n;
	cin>>n;
	if(n==2){
		int a;
		cout<<"1\n1 1"<<endl;
		cin>>a;
		if(a==1){
			cout<<"1"<<endl;
		}
		else{
			cout<<"2"<<endl;
		}
		return 0;
	}
	cout<<(n+1)/2<<"\n";
	cout<<"1 2\n";
	for(int i=2;i<=n-(n+1)%2;i+=2){
		cout<<i<<" "<<min(n-(n+1)%2,i+2)<<"\n";
	}
	fflush(stdout);
	cin>>(s+1);
	for(int i=1;i<=(n+1)/2;i++){
		if(s[i]=='1'){
			if(s[i+1]=='1'){
				cout<<i*2<<endl;
				return 0;
			}
			else{
				cout<<i*2-1<<endl;
				return 0;
			}
		}
	}
	cout<<n<<endl;
}