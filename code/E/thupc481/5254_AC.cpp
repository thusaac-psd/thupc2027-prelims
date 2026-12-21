#include<iostream>
using namespace std;
const int N=1e5+5;
int n;
char s[N];
int bj[N];
int main()
{
	cin>>n;
	if(n==1)
	{
		cout<<"0\n1";
		cout.flush();
		return 0;
	}
	for(int i=1;i<=n;i++){bj[i]=-1;}
	cout<<(n+1)/2<<"\n";
	for(int i=1;i<=(n+1)/2;i++)
	{
		cout<<i<<" "<<((n+1)/2+i-1)<<"\n";
	}
	cout.flush();
	cin>>s+1;
	for(int i=2;i<=(n+1)/2;i++)
	{
		if(s[i]=='1'&&s[i-1]=='0'){cout<<(n+1)/2+i-1;cout.flush();return 0;}
		else if(s[i]=='0'&&s[i-1]=='1'){cout<<i-1;cout.flush();return 0;}
	}
	if(s[1]=='1'){cout<<(n+1)/2;}
	else{cout<<n;}
	cout.flush();
	return 0;
}
//不能有互为补集的询问，否则会是浪费
// 