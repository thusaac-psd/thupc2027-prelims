#include<bits/stdc++.h>
typedef long long ll;
const ll N=3e6+5,mod=1e9+7,inf=(1ll<<60);
using namespace std;
char a[N],b[N];
ll n,m,t,flag=0;
map <char,bool > sb1,sb2;
int main(){
	cin>>t;
	while(t--){
		cin>>(a+1)>>(b+1);
		n=strlen(a+1),m=strlen(b+1);
		sb1.clear(),sb2.clear();
		for(int i=1;i<=n;i++) sb1[a[i]]^=1;
		for(int i=1;i<=m;i++) sb2[b[i]]^=1;
		flag=1;
		for(int i=0;i<26;i++){
			if(sb1[(char)('a'+i)]^sb2[(char)('a'+i)]){
				cout<<'0',flag=0;
				break;
			}
		}
		if(flag) cout<<'1';
	}
    return 0;
}
