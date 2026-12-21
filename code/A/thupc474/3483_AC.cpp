#include <bits/stdc++.h>
using namespace std;
int T;
const int N=1e6+5;
char a[N],b[N];
int ta[26],tb[26],n,m;
void sol(){
	cin>>a>>b;
	for(int i=0;i<26;i++)ta[i]=tb[i]=0;
	n=strlen(a),m=strlen(b);
	for(int i=0;i<n;i++)ta[a[i]-'a']++;
	for(int i=0;i<m;i++)tb[b[i]-'a']++;
	for(int i=0;i<26;i++){
		if(abs(ta[i]-tb[i])%2!=0){
			putchar('0');return;
		}
	}
	putchar('1');
}
int main(){
	cin>>T;
	while(T--)sol();
	return 0;
}
