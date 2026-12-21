#include <bits/stdc++.h>
using namespace std;
int n;
char s[100010];
int a[100010];
int b[100010];
int main()
{
	cin>>n;
	if(n==1){
		cout<<"0"<<endl<<"1"<<endl;
		return 0;
	}
	if(n==2){
		cout<<"1"<<endl;
		cout<<"1 1"<<endl;
		cin>>s;
		if(s[0]=='1') cout<<"1"<<endl;
		else cout<<"2"<<endl;
		return 0;
	}
	cout<<((n+1)/2)<<endl;
	int from=0;
	if(n%2==1) cout<<"1 1"<<endl,from=1;
	else cout<<"1 2"<<endl,from=2;
	a[0]=1;
	b[0]=from;
	for(int i=1;i<((n+1)/2);i++){
		a[i]=from;
		cout<<from<<" ";
		if((from+2)==n) cout<<n-1,b[i]=n-1;
		else cout<<from+2,b[i]=from+2;
		from+=2;
		cout<<endl;
	}
	cin>>s;
	if(n%2==1&&s[0]=='1'){
		cout<<"1"<<endl;
		return 0;
	}
	if(n%2==0&&s[0]=='1'&&s[1]=='0'){
		cout<<"1"<<endl;
		return 0;
	}
	for(int i=0;i<(((n+1)/2)-1);i++){
		if(s[i]=='1'&&s[i+1]=='0'){
			if(i==0) continue;
			cout<<a[i]+1<<endl;
			return 0;
		}
		if(s[i]=='1'&&s[i+1]=='1'){
			cout<<b[i]<<endl;
			return 0;
		}
	}
	if(s[((n+1)/2)-1]=='1') cout<<b[((n+1)/2)-1];
	else cout<<n;
	return 0;
}