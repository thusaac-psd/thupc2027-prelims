#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int n,m,x[N],tot;
pair<int,int> a[N];
string s;
int main(){
	cin>>n;
	for(int i=1;i<=(n+1)/2;i++) a[++tot]={i+1,i+n/2};
	cout<<tot<<"\n";
	for(int i=1;i<=tot;i++) cout<<a[i].first<<" "<<a[i].second<<"\n";
	cout.flush();
	cin>>s;
	for(int i=1;i<=tot;i++){
		if(s[i-1]=='1') ++x[a[i].first],--x[a[i].second+1];
		else ++x[1],--x[a[i].first],++x[a[i].second+1];
	}
	for(int i=1;i<=n;i++){
		x[i]+=x[i-1];
		if(x[i]==tot){cout<<i<<endl;return 0;}
	}
	return 0;
}
