/***************
 - @GavinCQTD
***************/

#include <cassert>
#include <iostream>
#include <string>
#include <vector>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n,m;
    cin >> n;
    m = (n+1)/2;

    cout << m << "\n";

    for(int i=1;i<=m;i++){
        int l=(i==1?2:2*i-1),r=min(n,2*i+1);
        cout << l << " " << r << "\n";
    }
    cout.flush();

    vector<int> q1;

    string a;
    cin >> a;
    for(int i=0;i<m;i++){
        if(a[i]=='1'){
            q1.push_back(i+1);
        }
    }

    if(q1.size()==0){
        cout << 1 << "\n";
    }
    else if(q1.size()==1){
        cout << q1[0]*2 << "\n";
    }
    else{
        cout << q1[0]*2+1 << "\n";
    }

    return 0;
}

/*
考虑答案在 i
如果要变成 i+1, 至少有一个询问的答案需要发生变化
不然这个询问就是劣的
哦那就是一个询问的答案最多变化只有两次
所以下界是 n/2?
*/
