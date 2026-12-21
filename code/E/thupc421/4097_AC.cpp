#include<iostream>
#include<string>
using namespace std;
int main(){
	int n;
	cin>>n;
	int m=(n+1)/2;
	cout<<m<<'\n';
	for(int i=1;i<=m;++i)cout<<i<<' '<<i+m-1<<'\n';
	cout.flush();
	string s;
	if(!(cin>>s))return 0;
	int first=int(s.find('1'));
	int last=int(s.rfind('1'));
	int p=first<0?2*m:(first==0?last+1:m+first);
	cout<<p<<endl;
}