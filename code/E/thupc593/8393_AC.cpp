#include<iostream>
#include<cstdio>
#include<cmath>
using namespace std;
int n,m;
bool flag=0,f=1;
int main(){
	cin>>n;m=(n-1)/2+1;
	cout<<m<<endl;
	for(int i=1;i<=m;i++)
		cout<<i<<" "<<i+m-1<<"\n";
	cout.flush();
	char c;cin>>c;flag=c-'0';
	for(int i=2;i<=m;i++){
		cin>>c;
		if(flag&&c=='0'){cout<<i-1<<endl;f=0;break;}
		if(!flag&&c=='1'){cout<<i+m-1<<endl;f=0;break;}
	}if(f){
		if(flag)cout<<m<<endl;
		else cout<<n<<endl;
	}
	return 0;
}