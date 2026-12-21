#include<bits/stdc++.h>
using namespace std;
int jia[500],jib[500];
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int t;
	cin>>t;
	while(t--){
		string a,b;
		cin>>a>>b;
		for(int i='a';i<='z';i++)jia[i]=jib[i]=0;
		for(int i=0;i<a.size();i++)jia[a[i]]++;
		for(int i=0;i<b.size();i++)jib[b[i]]++;
		bool flag=1;
		for(int i='a';i<='z';i++)if(jia[i]%2!=jib[i]%2)flag=0;
		if(flag)cout<<"1";
		else cout<<"0";
	}
	return 0;
}