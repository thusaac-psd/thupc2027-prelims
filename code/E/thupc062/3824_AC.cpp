#include<iostream>
#include<string>
using namespace std;
string s;
int main()
{
	int n;
	cin>>n;
	cout<<(n+1)/2<<endl;
	for(int i=1;i<=(n+1)/2;i++)
		cout<<i<<" "<<i+(n+1)/2-1<<endl;
	cin>>s;
	s=" "+s;
	int good=1;
	for(char ch:s)
		if(ch=='1')
			good=0;
	if(good)
	{
		cout<<n<<endl;
	}
	else if(s[1]=='1')
	{
		int i=1;
		while(s[i]=='1')	i++;
		cout<<i-1<<endl;
	}
	else
	{
		int i=1;
		while(s[i]=='0')	i++;
		cout<<i+(n+1)/2-1<<endl;
	}
}