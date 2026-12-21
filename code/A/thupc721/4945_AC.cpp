#include<cstdio>
#include<algorithm>
#include<cassert>
#include<vector>
#include<cstring>
#include<cmath>
template<typename T > bool relax (T &a,const T &b){return b>a?a=b,true:false;}
template<typename T > bool tense (T &a,const T &b){return b<a?a=b,true:false;}
const int N=1000005,M=128;
int T,n,m;
char a[N],b[N];
int c1[M],c2[M];
int main(){
    //freopen("e.in","r",stdin);
    scanf("%d",&T);
    while(T--){
        scanf("%s%s",&a[1],&b[1]);
        n=strlen(&a[1]),m=strlen(&b[1]);
        std::vector<int> bin;
        bin.clear();
        for(int i=1;i<=n;i++) c1[(int)a[i]]++,bin.push_back((int)a[i]);
        for(int i=1;i<=m;i++) c2[(int)b[i]]++,bin.push_back((int)b[i]);
        bool ok=true;
        for(int i='a';i<='z';i++){
            if(std::abs(c1[i]-c2[i])%2) {ok=false;break;}
        }
        putchar(ok?'1':'0');
        for(int x:bin) c1[x]=c2[x]=0;
    }
    
    return 0;   
}