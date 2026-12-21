#include<bits/stdc++.h>
using namespace std;
const int N=1e6+5;
char s[N],t[N];
int ch[30];
void make(char s[]){
	int n=strlen(s+1);
	for(int i=1;i<=n;i++)ch[s[i]-'a']++;
}
void solve(){
	scanf("%s%s",s+1,t+1);
	for(int i=0;i<26;i++)ch[i]=0;
	make(s);make(t);
	for(int i=0;i<26;i++)
		if(ch[i]&1){putchar('0');return;}
	putchar('1');
}
int main(){
	int T;scanf("%d",&T);
	while(T--)solve();
}