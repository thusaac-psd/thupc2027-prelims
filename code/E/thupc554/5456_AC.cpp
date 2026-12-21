#include<bits/stdc++.h>
#define int long long
using namespace std;
int n,nn,len;
signed main()
{
	cin>>n;
    len=(n+1)/2;
    cout<<len<<endl; 
    for(int i=1;i*2-1<=n;++i)cout<<i<<' '<<i+len-1<<"\n";
    cout.flush();
    string s;cin>>s;
    int pos=n;
    if(s.find('1')!=string::npos){
        int l=s.find('1'),r=s.rfind('1');
        pos=l+r+1;
    }
    cout<<pos<<endl;cout.flush(); 
	return 0;
}

