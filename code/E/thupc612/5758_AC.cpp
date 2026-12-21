#include<bits/stdc++.h>
const int maxn=1e5+10;
int n;
char s[maxn];
int main(){
    scanf("%d",&n);
    int m=(n+1)/2;
    printf("%d\n",m);
    for(int i=1;i<=m;i++){
        printf("%d %d\n",i,i+m-1);
    }
    fflush(stdout);
    scanf("%s",s);
    int cnt=0;
    for(int i=0;i<m;i++){
        if(s[i]-'0') cnt++;
    }
    if(s[0]=='1'){
        printf("%d",cnt);
    }else{
        printf("%d",m+m-cnt);
    }
    return 0;
}