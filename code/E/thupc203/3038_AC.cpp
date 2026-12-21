#include<bits/stdc++.h>
using namespace std;
int n,l[200010],m,r[201000];
char c[201000];
int s[200100];
int main(){
    scanf("%d",&n);m=(n+1)/2;
    printf("%d\n",m);fflush(stdout);
    if(!(n&1))for(int i=1;i<=m;i++)l[i]=i,r[i]=i+n/2-1;
    else{
        for(int i=1;i<=m-1;i++)l[i]=i,r[i]=i+n/2-1;
        l[m]=r[m]=n-1;
    }
    for(int i=1;i<=m;i++)printf("%d %d\n",l[i],r[i]),fflush(stdout);
    scanf("%s",c+1);
    for(int i=1;i<=m;i++)if(c[i]=='1')
        s[l[i]]++,s[r[i]+1]--;
    else s[1]++,s[l[i]]--,s[r[i]+1]++;
    for(int i=1;i<=n;i++){
        s[i]+=s[i-1];
        if(s[i]==m){
            printf("%d\n",i);fflush(stdout);
            return 0;
        }
    }
    return 0;
}