#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

int main(){
    int n;cin >> n;
    int m = (n+1)/2;
    cout << m << '\n';
    for(int i=1;i<=m;i++){
        cout << i << ' ' << i+m-1 << '\n';
    }
    cout.flush();
    string A;cin >> A;
    int p;
    if(A[0] == '1'){
        p = count(A.begin(),A.end(),'1');
    }else{
        p = count(A.begin(),A.end(),'0') + m;
    }
    cout << p << endl;
    return 0;
}