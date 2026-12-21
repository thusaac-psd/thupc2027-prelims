#include<bits/stdc++.h>
using namespace std;
int T,sum1[30],sum2[30];
string a,b;
int main(){
	cin.tie(0);
	cout.tie(0);
	ios::sync_with_stdio(false);
	cin>>T;
	while(T--){
		cin>>a>>b;
		for(int i=0;i<a.size();i++){
			sum1[a[i]-'a']++;
		}
		for(int i=0;i<b.size();i++){
			sum2[b[i]-'a']++;
		}
		int flag=1;
		for(int i=0;i<26;i++){
			if(sum1[i]%2!=sum2[i]%2){
				flag=0;
			}
			sum1[i]=sum2[i]=0;
		}
		cout<<flag;
	}
	return 0;
}