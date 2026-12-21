#include<bits/stdc++.h>
using namespace std;
int n,m,ls[1000005],rs[1000005];
char str[1000005];
int main(){
    scanf("%d",&n);
    if(n%2==0){
        printf("%d\n",n/2);
        for(int i=1;i<=n/2;i++) printf("%d %d\n",ls[i]=i,rs[i]=i+n/2-1);
        fflush(stdout);
        scanf("%s",str+1);
        if(str[1]=='1'&&str[n/2]=='1'){
            printf("%d\n",n/2),fflush(stdout);
            exit(0);
        }
        if(str[1]=='0'){
            for(int i=1;i<=n/2;i++){
                if(str[i]=='1'){
                    printf("%d\n",rs[i]),fflush(stdout),exit(0);
                }
            }
        }
        else{
            for(int i=1;i<=n/2;i++){
                if(str[i]=='0'){
                    printf("%d\n",ls[i]-1),fflush(stdout),exit(0);
                }
            }
        }
        printf("%d\n",n);
    }
    else{
        printf("%d\n",(n+1)/2);
        for(int i=1;i<=(n+1)/2;i++) printf("%d %d\n",ls[i]=i,rs[i]=i+(n+1)/2-1);
        fflush(stdout);
        scanf("%s",str+1);
        if(str[1]=='1'&&str[(n+1)/2]=='1'){
            printf("%d\n",(n+1)/2),fflush(stdout);
            exit(0);
        }
        else if(str[1]=='0'){
            for(int i=1;i<=(n+1)/2;i++){
                if(str[i]=='1'){
                    printf("%d\n",rs[i]),fflush(stdout),exit(0);
                }
            }
        }
        else{
            for(int i=1;i<=(n+1)/2;i++){
                if(str[i]=='0'){
                    printf("%d\n",ls[i]-1),fflush(stdout),exit(0);
                }
            }
            printf("1\n"),fflush(stdout);
        }
    }
    return 0;
}