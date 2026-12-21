#include<bits/stdc++.h>
const int N=1e6;
int Tcase,n,m;
char A[N+5],B[N+5];
int clA[N+5],clB[N+5];
void work(){
        scanf("%s",A+1),n=strlen(A+1);
        scanf("%s",B+1),m=strlen(B+1);
        if(n%2!=m%2){
            printf("0");
        }
        else{
            for(int i=1;i<=26;++i)clA[i]=clB[i]=0;
            for(int i=1;i<=n;++i)clA[A[i]-'a'+1]++;
            for(int i=1;i<=m;++i)clB[B[i]-'a'+1]++;
            for(int i=1;i<=26;++i)if(clA[i]%2!=clB[i]%2){
                printf("0");
                return;
            }
            printf("1");
        }
}
int main(){
    scanf("%d",&Tcase);
    while(Tcase--){
        work();
    }
}