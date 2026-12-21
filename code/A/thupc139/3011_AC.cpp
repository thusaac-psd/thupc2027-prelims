#include<bits/stdc++.h>
using namespace std;
const int N=1000005;
int n,cnt[30];
char A[N],B[N]; 
int main(){
	int T;
	scanf("%d",&T);
	while(T--){
		for(int i=0;i<26;i++) cnt[i]=0;
		scanf("%s",A+1); 
		n=strlen(A+1);
		for(int i=1;i<=n;i++) cnt[A[i]-'a']++;
		scanf("%s",B+1); 
		n=strlen(B+1);
		for(int i=1;i<=n;i++) cnt[B[i]-'a']++;
		bool flg=0;
		for(int i=0;i<26;i++){
			if(cnt[i]&1){
				flg=1;
				break;
			}
		}
		if(flg) printf("0");
		else printf("1");
	}
} 