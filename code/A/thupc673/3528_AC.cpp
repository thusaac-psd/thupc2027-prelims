#include<bits/stdc++.h>
using namespace std;
int n,sum[30],f=1;
string s1,s2;
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>n;
	for(int i=1;i<=n;i++){
		cin>>s1>>s2;
		for(int j=1;j<=26;j++) sum[j]=0;
		for(auto i:s1) sum[i-'a'+1]++;
		for(auto i:s2) sum[i-'a'+1]++;
		f=1;
		for(int j=1;j<=26;j++){
			if(sum[j]%2==1){
				f=0; break;
			}
		}
		if(f) cout<<1;
		else cout<<0;
	}
    return 0;
}