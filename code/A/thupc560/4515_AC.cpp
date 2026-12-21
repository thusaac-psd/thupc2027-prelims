#include <bits/stdc++.h>
using namespace std;
#define int long long
#define gc getchar
#define pc putchar

inline void read(int& a){
    int s=0,w=1;char ch=gc();
    while(ch<'0'||ch>'9'){
        if (ch=='-')w=-1;ch=gc();
    }while(ch>='0'&&ch<='9'){
        s=s*10+ch-'0';ch=gc();
    }a=s*w;
}
inline void write(int x){
    if(x>9) write(x/10);
    pc(x%10|48);
}
int t;
int num[1005];
string a,b;
void solve(){
    cin>>a>>b;
    for(int i='a';i<='z';i++){
        num[i]=0;
    }
    if(a.size()%2!=b.size()%2){
        cout<<0;
        return;
    }
    for(int i=0;i<a.size();i++){
        num[a[i]]++;
    }
    for(int i=0;i<b.size();i++){
        num[b[i]]--;
    }
    for(int i='a';i<='z';i++){
        if(abs(num[i])%2!=0){
            cout<<0;
            return;
        }
    }
    cout<<1;
}
signed main()
{
    cin>>t;
    while(t--){
        solve();
    }
    return 0;
}
/*
写的算法自己检验过了吗
没有证明就不要死磕
为什么不手玩几组大样例找找hack
深搜去重了吗
判树判连通性了吗
corner case 判了吗
找公式考虑组合数了吗
复杂度分析过了吗
不要只依赖大样例
一定要写快读啊
最好还是写一个对拍
开long long的时候算过空间了吗
大模拟没有十足的把握最好不要all in
勤取模啊
记得清空数组
状压很多时候要从0开始
暴力数组尽量能开多大开多大
不要直接用vector等于另一个vector
因为直接复制vector是O(n)的，很有可能超时
一定要注意深搜中的全局变量，每次深搜都会被修改的
*/
/*
文明与道德被埋在黎明前，踽行于无止境的风雪中，伊塔库亚早忘了自己为谁守夜。
*/