#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=1e6+10;
int n,m;
int T,sa[30],sb[30]; 
char a[N],b[N];
int main(){

	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	
	cin>>T;
	while(T--){
		for(int i=0;i<=26;i++){
			sa[i]=sb[i]=0;
		}
		cin>>a+1;
		cin>>b+1;
		n=strlen(a+1);
		m=strlen(b+1);
		for(int i=1;i<=n;i++){
			sa[a[i]-'a']++;
		}
		for(int i=1;i<=m;i++){
			sb[b[i]-'a']++;
		}
		int flag=1;
		for(int i=0;i<26;i++){
			sa[i]%=2;sb[i]%=2;
			if(sa[i]!=sb[i]){
				flag=0;
				break;
			}
		}
		cout<<flag;
	}

	return 0;
}
/*
abcabcabc
abc 
*/
