#include<bits/stdc++.h>
using namespace std;
const int MAXN=1e5+10;
int n;
char in[MAXN];
int main(){
	cin>>n;
	int d=(n+1)/2,tn=n-(n%2==0);
	cout<<d<<endl;
	for(int i=1;i<=d;i++){
		cout<<i<<' '<<min(i+d-1,tn)<<endl;
	}
	cin>>in+1;
	if(in[1]=='1'){
		for(int i=2;i<=d;i++){
			if(in[i]=='0'){
				cout<<i-1<<endl;
				return 0;
			}
		}
		cout<<d<<endl;
	}else{
		for(int i=2;i<=d;i++){
			if(in[i]=='1'){
				cout<<min(i+d-1,tn)<<endl;
				return 0;
			}
		}
		cout<<n<<endl;
	}
	return 0;
}