#include<bits/stdc++.h>
using namespace std;
const int N=2e6+15;
char S[N],T[N];
int a[26],b[26];
void Sol(){
	for(int i=0; i<26; ++i) a[i]=0;
	scanf("%s",S);
	int len=strlen(S);
	for(int i=0; i<len; ++i) a[S[i]-'a']^=1;
	scanf("%s",S);
	len=strlen(S);
	for(int i=0; i<len; ++i) a[S[i]-'a']^=1;
	for(int i=0; i<26; ++i){
		if(a[i]!=0){
			printf("0");
			return ;
		}
	}
	printf("1");
}
int main(){
//	freopen("1.out","w",stdout);
	int T=0;
	scanf("%d",&T);
	while(T--) Sol();
	printf("\n");
}