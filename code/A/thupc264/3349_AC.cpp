#include <bits/stdc++.h>
using namespace std;
namespace syk{
    int T;
    string a,b;
    int main(){
        ios::sync_with_stdio(0);
        cin >> T;
        while(T--){
            cin >> a >> b;
            int cnta[26],cntb[26];
            memset(cnta,0,sizeof(cnta));
            memset(cntb,0,sizeof(cntb));
            for(char c:a)++cnta[c-'a'];
            for(char c:b)++cntb[c-'a'];
            int flag = 1;
            for(int i=0;i<26;++i)if(cnta[i]%2 != cntb[i]%2)flag = 0;
            printf("%d",flag);
        }
        return 0;
    }
}int main(){return syk::main();}
/*
10
 a
 aaa
 ab
 ba
 abc
 ac
 aa
 bb
 a
 b
 abc
 bca
 abac
 cbbb
 aabb
 ccdd
 ac
 df
 aaaa
 a*/