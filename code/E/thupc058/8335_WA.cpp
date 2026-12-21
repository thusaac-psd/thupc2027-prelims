#include <iostream>
#include <string>
using namespace std;

int main()
{
    int n,m;
    cin >> n;
    m = (n+1)/2;
    cout << m << endl;
    cout << 1 << ' ' << m << endl;
    cout << m << ' ' << 2*m-1 <<endl;
    for (int i=1; i<=m-2; i++) cout << m-i << ' ' << m+i << endl;
    cout.flush();
    string result;
    cin >> result;
    if (result[0]=='1' && result[1]=='1') cout << m;
    else if (result[0]=='0' && result[1]=='0') cout << n;
    else if (result[0]=='1'){
        for (int i=2; i<=m-1; i++){
            if (result[i]=='1'){
                cout << m+1-i;
                break;
            }
        }
    }
    else{
        for (int i=2; i<=m-1; i++){
            if (result[i]=='1'){
                cout << m-1+i;
                break;
            }
        }
    }
    cout.flush();
    return 0;
}