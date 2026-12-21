#include<bits/stdc++.h>
using namespace std;
const int N=1e6+7;
int n;
char a[N],b[N];
int mp1[N],mp2[N];
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	int t;
	cin>>t;
	while(t--){
		for(int i=1;i<=26;i++)
			mp1[i+'a'-1]=mp2[i+'a'-1]=0;
		cin>>a+1;
		int n=strlen(a+1);
		for(int i=1;i<=n;i++)mp1[(int)a[i]]++;
		cin>>b+1;
		n=strlen(b+1);
		for(int i=1;i<=n;i++)mp2[(int)b[i]]++;
		bool flg=1;
		for(int i=1;i<=26;i++){
			flg&=(mp1[i+'a'-1]%2==mp2[i+'a'-1]%2);
		}
		if(flg)cout<<1;
		else cout<<0;	
	}
	return 0;
}
