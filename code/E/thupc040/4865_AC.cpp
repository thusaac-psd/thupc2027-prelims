#include <bits/stdc++.h>
using namespace std;
int main(){
    int n;
    scanf("%d",&n);
    printf("%d\n",(n+1)/2);
    for (int i=1;i<=(n+1)/2;i++){
        printf("%d %d\n",i,i+(n-1)/2);
    }
    fflush(stdout);
    string s;
    cin >> s;
    s=' '+s;
    int cnt=0;
    for (int i=1;i<=(n+1)/2;i++) cnt+=(s[i]=='1');
    if (s[1]=='1') printf("%d\n",cnt);
    else printf("%d\n",(n+1)/2*2-cnt);
    fflush(stdout);
    return 0;
}