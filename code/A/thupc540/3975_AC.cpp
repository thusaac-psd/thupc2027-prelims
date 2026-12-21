#include<bits/stdc++.h>
using namespace std;
char s[1000005],t[1000005];
int A[26],B[26];
void solve(){
    scanf("%s%s",s+1,t+1);
    memset(A,0,sizeof(A));
    memset(B,0,sizeof(B));
    for(int i=1;s[i];i++){
        A[s[i]-'a' ]++;
    }
    for(int i=1;t[i];i++)
        B[t[i]-'a']++;
    for(int i=0;i<26;i++)
    if((A[i]^B[i])&1){
        putchar('0');
        return;
    }
    putchar('1');
}
int main(){
    int T;
    cin>>T;
    while(T--)solve();
	return 0;
}
