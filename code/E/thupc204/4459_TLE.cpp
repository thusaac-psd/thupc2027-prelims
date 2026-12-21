#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int P = 998244353;
const int N = 1e5+5;
template<typename T>inline void read(T &a)
{
    a = 0;
    int f = 1;
    char c = getchar();
    while(!isdigit(c))
    {
        if(c == '-')	f = -1;
        c = getchar();
    }
    while(isdigit(c))
        a = a * 10 + c - 48,c = getchar();
    a *= f;
}

template<typename T,typename ...L> inline void read(T &a,L &...l)
{
    read(a),read(l...);
}

int n, m, l, r;

int A[N];

int main() {
    read(n);
    cout<<(n + 1) / 2<<endl;
    cout<<1<<' '<<n / 2<<endl;
    int L = 2, R = n - 1;
    while(L <= R) {
        cout<<L<<' '<<R<<endl;
        L++, R--;
    }
    for(int i = 1; i <= (n + 1) / 2; i++){
        read(A[i]);
    }
    int pos = 2;
    while(A[pos]) pos++;
    if(A[1]) {
        cout<<pos - 1<<endl;
    }
    else {
        cout<<n - pos + 2<<endl;
    }
}

/*
    start coding at:
    finish debugging at:
    stubid mistakes:
*/

/*
  吾日三省吾身：
  你排序了吗？
  你取模了吗？
  你用%lld输出long long 了吗？
  1LL<<x写对了吗？
  判断=0用了abs()吗？
  算组合数判了a<b吗？
  线段树build()了吗？
  .size()加了(signed)吗？
  树链剖分的DFS序是在第二次更新的吗？
  修改在询问前面吗？
  线段树合并到叶子结点return了吗？
  __builtin_ctz后面需要加ll吗？
  可撤销并查集真的要路径压缩吗？
*/
