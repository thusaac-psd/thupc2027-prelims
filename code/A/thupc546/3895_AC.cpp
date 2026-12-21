#include<bits/stdc++.h>
using namespace std;
int T,n,m;
string a,b;
int ch[30],ch2[30];
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	cin>>T; 
	while(T--){
		memset(ch,0,sizeof(ch));
		memset(ch2,0,sizeof(ch2));
		cin>>a>>b;
		n=a.size();
		m=b.size();
		a=" "+a;
		b=" "+b;
		if(n%2!=m%2){
			putchar('0');
			continue; 
		}
		for(int i=1;i<=n;++i){
			++ch[a[i]-'a'+1]; 
		}
		for(int i=1;i<=m;++i){
			++ch2[b[i]-'a'+1];
		}
		bool cmp=true;
		for(int i=1;i<=26;++i){
			ch[i]%=2;
			ch2[i]%=2;
			if(ch[i]!=ch2[i]){
				putchar('0');
				cmp=false;
				break;
			}
		}
		if(cmp){
			putchar('1');
		}
	}
	return 0;
}