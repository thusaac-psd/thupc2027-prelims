#include<cstdio>
#include<vector>
#include<cassert>
#include<cstring>
#include<iostream>
#include<algorithm>
#define fi first
#define se second
using namespace std;
typedef long long LL;
typedef __int128_t INT;
typedef pair<int,int> PII;
const int N=1e6+9;
char s[N]; int c[26];
bool solve(){
    memset(c,0,sizeof(c));
    for(int T:{0,1}){
        scanf("%s",s);
        for(int i=0;s[i];i++) c[s[i]-'a']^=1;
    }
    for(int i=0;i<26;i++) if(c[i]) return 0;
    return 1;
}
int main(){
    int T; scanf("%d",&T);
    while(T--) printf("%d",solve());
    return 0;
}