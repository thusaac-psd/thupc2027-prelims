#include<bits/stdc++.h>
using namespace std;
int t,x[26],y[26];
string a,b;
signed main(){
	cin>>t;
	while(t--){
		cin>>a>>b;
		int n=a.length();
		for(int i=0;i<n;i++){
			x[a[i]-'a']++;
		}
		n=b.length();
		for(int i=0;i<n;i++){
			y[b[i]-'a']++;
		}
		int f=1;
		for(int i=0;i<26;i++){
			if(x[i]%2!=y[i]%2){
				f=0;
			}
			x[i]=y[i]=0;
		}
		cout<<f;
	}
	return 0;
}
//(☆▽☆)