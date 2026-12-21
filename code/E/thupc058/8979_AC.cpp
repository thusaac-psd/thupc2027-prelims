#include <iostream>
#include <string>
using namespace std;

int main()
{
    int n,m;
    cin >> n;
    if (n>2){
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
            int judge = 1;
            for (int i=2; i<=m-1; i++){
                if (result[i]=='1'){
                    cout << m+1-i;
                    judge = 0;
                    break;
                }
            }
            if (judge==1) cout << 1;
        }
        else{
            int judge = 1;
            for (int i=2; i<=m-1; i++){
                if (result[i]=='1'){
                    cout << m-1+i;
                    judge = 0;
                    break;
                }
            }
            if (judge==1) cout << 2*m-1;
        }
        cout.flush();
    }
    else{
        cout << 1 << endl;
        cout << 1 << ' ' << 1 << endl;
        cout.flush();
        int r;
        cin >> r;
        if (r==0) cout << 2;
        else cout << 1;
        cout.flush();
    }
    return 0;
}