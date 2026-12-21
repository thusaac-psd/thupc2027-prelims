#include<iostream>
#include<cstdio>
#include<algorithm>
#include<vector>
#include<string>
#define mn 100005
using namespace std;
string a,b;
int t,n,m,sa[mn],sb[mn],vis;
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>t;
	for(int rp=1;rp<=t;rp++){
		cin>>a>>b;
		vis=1;
		n=a.size();
		m=b.size();
		for(int i=0;i<n;i++) sa[a[i]]++;
		for(int i=0;i<m;i++) sb[b[i]]++;
		for(int i='a';i<='z';i++) if((sa[i]&1)!=(sb[i]&1)) vis=0;
		cout<<vis;
		for(int i='a';i<='z';i++) sa[i]=sb[i]=0; 
	}
	return 0;
}