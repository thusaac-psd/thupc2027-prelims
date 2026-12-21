#include<bits/stdc++.h>
using namespace std;
char s[100020];
int main(){
    int n;
    scanf("%d",&n);
    if(n==1){
        printf("1\n1 1\n");
        fflush(stdout);
        scanf("%s",s);
        printf("1\n");
        fflush(stdout);
        return 0;
    }
    printf("%d\n1 %d\n",(n+1)/2,n/2);
    int l=2,r=n-1;
    while(l<=r)printf("%d %d\n",l++,r--);
    fflush(stdout);
    int cnt=0;
    scanf("%s",s);
    for(int i=1;i<(n+1)/2;i++)cnt+=s[i]-'0';
    printf("%d",(s[0]-'0')?cnt+1:n-cnt);
}