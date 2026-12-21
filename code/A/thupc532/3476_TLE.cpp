#include<bits/stdc++.h>
using namespace std;
const int N=1e6+7;
int n;
char a[N],b[N];
map<char,int>mp1,mp2;
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	int t;
	cin>>t;
	while(t--){
		mp1.clear(),mp2.clear();
		cin>>a+1;
		for(int i=1;i<=strlen(a+1);i++)mp1[a[i]]++;
		cin>>b+1;
		for(int i=1;i<=strlen(b+1);i++)mp2[b[i]]++;
		bool flg=1;
		for(int i='a';i<='z';i++){
			flg&=(mp1[i]%2==mp2[i]%2);
		}
		if(flg)cout<<1;
		else cout<<0;	
	}
	return 0;
}
