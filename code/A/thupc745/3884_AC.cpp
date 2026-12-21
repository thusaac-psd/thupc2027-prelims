#include<bits/stdc++.h>
using namespace std;
int am[30];
int bm[30];
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	long long n;
	cin>>n;
	for(int i = 1;i<=n;i++){
		string a,b;
		cin>>a>>b;
	    memset(am,0,sizeof(am));
	    memset(bm,0,sizeof(bm));
	    for(int j = 0;j<a.size();j++){
			am[(a[j]-'a'+1)]++;
		}
		for(int j = 0;j<b.size();j++){
			bm[(b[j]-'a'+1)]++;
		}
		int t = 1;
		for(int j = 1;j<=26;j++){
			if((am[j])%2!=(bm[j])%2){
				t = 0;
			}
		}
		cout<<t;
	}
	return 0;
}