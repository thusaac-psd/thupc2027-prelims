#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e5+3;
int n,m;
char s[N];
int main(){
	//cin.tie(0)->sync_with_stdio(0);
	cin>>n;m=(n+1)/2;
	cout<<m;
	for(int i=1;i<=m;i++){
		cout<<'\n'<<i<<' '<<i+m-1;
	}
	cout<<endl;
	cin>>(s+1);
	int ans=0;
	for(int i=1;i<m;i++){
		if(s[i]=='0'&&s[i+1]=='1'){ans=i+m;break;}
		if(s[i]=='1'&&s[i+1]=='0'){ans=i;break;}
	}
	if(!ans){
		if(n%2==0)ans=(s[1]=='0'?n:m);
		else ans=m;
	}
	cout<<ans<<endl;
    return 0;
}
