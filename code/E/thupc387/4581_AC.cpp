#include<bits/stdc++.h>
#define int long long
using namespace std;

namespace YJR{
int read(){
    int ret=0,f=1;char c=getchar();
    while(!isdigit(c)){if(c=='-')f=-f;c=getchar();}
    while(isdigit(c)){ret=ret*10+c-'0';c=getchar();}
    return ret*f;
}

int n,m;
string str;
signed main(){
    n=read();
    cout<<(m=(n+1)/2)<<endl;
    for(int i=1;i<=m;i++)
        cout<<i<<' '<<i+m-1<<endl;
    fflush(stdout);
    cin>>str;
    if(str[0]=='1'){
        for(int i=0;i<m;i++){
            if(str[i]=='0'){
                cout<<i;
                fflush(stdout);
                exit(0);
            }
        }
        cout<<m;
        fflush(stdout);
    }else{
        for(int i=0;i<m;i++){
            if(str[i]!='0'){
                cout<<m+i;
                fflush(stdout);
                exit(0);
            }
        }
        cout<<m+m;
        fflush(stdout);
    }
    return 0;
}

}
signed main(){return YJR::main();}
