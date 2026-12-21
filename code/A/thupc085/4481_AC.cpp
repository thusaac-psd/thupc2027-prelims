#include<bits/stdc++.h>
using namespace std;
const int N=2e6+5;
string a,b;
int t,i,la,lb,x[27],y[27],p,ans;
int main(){
	//freopen(".in","r",stdin);
	//freopen(".out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>t;
	while(t--){
		cin>>a>>b;
		la=a.size();
		lb=b.size();
		for(i=0;i<26;i++)x[i]=y[i]=0;
		for(i=0;i<la;i++){
			x[a[i]-'a']++;
		}
		for(i=0;i<lb;i++){
			y[b[i]-'a']++;
		}
		ans=1;
		for(i=0;i<26;i++){
			p=(x[i]%2)+(y[i]%2);
			if(p%2){ans=0;break;}
		}
		cout<<ans;
	}
}
