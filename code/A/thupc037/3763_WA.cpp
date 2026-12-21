#include<bits/stdc++.h>
using namespace std;
const int N=1e6+5;
char a[N],b[N];
int T,c[26],d[26];
signed main(){
    scanf("%d",&T);
    while(T--){
        scanf("%s%s",a+1,b+1);
        int n=strlen(a+1),m=strlen(b+1),f=1;
        for(int i=1;i<=n;i++) c[a[i]-'a']++;
        for(int i=1;i<=m;i++) d[b[i]-'a']++;
        for(int i=0;i<26;i++)
            if((c[i]&1)&&!(d[i]&1))
                f=0;
        printf("%d",f);
        for(int i=0;i<26;i++) c[i]=d[i]=0;
    }
    return 0;
}