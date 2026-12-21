#include <bits/stdc++.h>
using namespace std;
const int maxn=1e5+10;
int n,l[maxn],r[maxn],d[maxn];
string s;
signed main(){
	cin>>n;
	cout<<(n+1)/2<<endl;
	for(int i=1;i<=(n+1)/2;i++){
		l[i]=i,r[i]=i+n/2-1;
		cout<<l[i]<<' '<<r[i]<<endl;
	}
	cin>>s;
	for(int i=1;i<=(n+1)/2;i++){
		if(s[i-1]=='1'){
			d[l[i]]++;
			d[r[i]+1]--;
		}
		else{
			d[1]++;
			d[l[i]]--;
			d[r[i]+1]++;
			d[n+1]--;
		}
	}
	for(int i=1;i<=n;i++){
		d[i]+=d[i-1];
		if(d[i]==(n+1)/2){
			cout<<i<<endl;
		}
	}
	return 0;
}