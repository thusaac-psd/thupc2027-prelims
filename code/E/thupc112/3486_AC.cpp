#include<bits/stdc++.h>
using namespace std;
const int N=200010;
int n;
char s[N];
int tot[N];
int main(){
    scanf("%d",&n);
    printf("%d\n",(n+1)/2);
    for(int i=1;i<=(n+1)/2;i++)
        printf("%d %d\n",i,i+(n-1)/2);
    fflush(stdout);
    scanf("%s",s+1);
    for(int i=1;i<=(n+1)/2;i++){
        int l=i,r=i+(n-1)/2;
        if(s[i]=='0'){
            tot[1]++; tot[l]--;
            tot[r+1]++;
        }else{
            tot[l]++; tot[r+1]--;
        }
    }
    for(int i=1;i<=n;i++){
        tot[i]+=tot[i-1];
        if(tot[i]==(n+1)/2){
            printf("%d",i);
            fflush(stdout);
            return 0;
        }
    }
    return 0;
}