#include<bits/stdc++.h>
using namespace std;
int n,m,cnt,pos;
string s;
int main(){
	cin>>m;
	n=m;
	n++;
	n/=2;
	cout<<n<<'\n';
	for(int i=1;i<=n;i++){
		cout<<i<<' '<<i+n-1<<'\n';
	}
	cout.flush();
	cin>>s;
	for(int i=0;i<s.size();i++){
		if(s[i]=='1'){
			while(s[i+cnt]=='1')  cnt++;
			pos=i+cnt;
			break;
		}
	}
	if(cnt==n)  cout<<pos;
	else if(cnt==0)  cout<<m;
	else{
		if(pos<n)  cout<<pos;
		else  cout<<n*2-cnt;
	}
	cout<<'\n';
	cout.flush();
	return 0;
} 