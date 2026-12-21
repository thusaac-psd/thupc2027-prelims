#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
char s[N];
int main(){
    int n;
    scanf("%d",&n);
    if(n==2){
        printf("1\n1 1\n");
        fflush(stdout);
        scanf("\n%s",s+1);
        if(s[1]=='1')printf("1\n");
        else printf("2\n");
        fflush(stdout);
        return 0;
    }
    if(n==3){
        printf("2\n1 1\n2 2\n");
        fflush(stdout);
        scanf("\n%s",s+1);
        if(s[1]=='1')printf("1\n");
        else if(s[2]=='1')printf("2\n");
        else printf("3\n");
        fflush(stdout);
        return 0;
    }
    printf("%d\n",n-2);
    for(int i=1;i<=n-2;i++){
        printf("%d %d\n",i,i+1);
    }
    fflush(stdout);
    scanf("\n%s",s+1);
    if(s[1]=='1'&&s[2]=='0'){
        printf("1\n");
        fflush(stdout);
        return 0;
    }
    for(int i=2;i<=n-2;i++){
        if(s[i-1]=='1'&&s[i]=='1'){
            printf("%d\n",i);
            fflush(stdout);
            return 0;
        }
    }
    if(s[n-2]=='1')printf("%d\n",n-1);
    else printf("%d\n",n);
    fflush(stdout);
    return 0;
}