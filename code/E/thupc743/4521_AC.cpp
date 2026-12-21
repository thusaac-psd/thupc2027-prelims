#include<bits/stdc++.h>
#define ll long long
#define pb emplace_back
#define mkp make_pair
#define fir first
#define sec second
//#define 
using namespace std;
int n,m,l[100005],r[100005],d[100005],s[100005];
string res;
void add(int x,int y){
	d[x]++,d[y+1]--;
}
int main(){
	cin>>n;
	if(n%2==0){
		m=n/2;
		l[1]=1,r[1]=m;
		for(int i=1;i<=m-1;i++)l[i+1]=i+1,r[i+1]=n-i;
	}
	else{
		m=n/2+1;
		l[1]=1,r[1]=m;
		for(int i=2;i<=m;i++)l[i]=i,r[i]=n-i+2;
	}
	cout<<m<<endl;
	for(int i=1;i<=m;i++)cout<<l[i]<<" "<<r[i]<<endl;
	cin>>res;res=" "+res;
	for(int i=1;i<=m;i++){
		if(res[i]=='0')add(l[i],r[i]);
		else add(1,l[i]-1),add(r[i]+1,n);
	}
	for(int i=1;i<=n;i++)s[i]=s[i-1]+d[i];//,cout<<i<<":"<<d[i]<<" "<<s[i]<<"\n";
	for(int i=1;i<=n;i++)if(s[i]==0)cout<<i<<endl;
	return 0;
}