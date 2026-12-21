#include<bits/stdc++.h>
const int maxn=1e6+10;
int t;
char a[maxn],b[maxn];
int cnt[100];
int main(){
    scanf("%d",&t);
    while(t--){
        scanf("%s%s",a+1,b+1);
        int n=strlen(a+1),m=strlen(b+1);
        for(int i=0;i<26;i++) cnt[i]=0;
        for(int i=1;i<=n;i++){
            cnt[a[i]-'a']++;
        }
        for(int j=1;j<=m;j++){
            cnt[b[j]-'a']++;
        }
        bool flg=0;
        for(int i=0;i<26;i++){
            if(cnt[i]%2!=0){
                flg=true;
                break;
            }
        }
        if(flg) printf("0");
        else printf("1");
    }
    return 0;
}