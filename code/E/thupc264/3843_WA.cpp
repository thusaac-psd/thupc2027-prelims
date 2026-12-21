#include <bits/stdc++.h>
using namespace std;
namespace syk{
    int n;
    string s;
    int main(){
        cin >> n;
        int m = (n+1)/2;
        cout << m << endl;
        cout.flush();
        for(int i=1;i<=m;++i){
            cout << i << ' ' << i+(n/2) << endl;
            cout.flush();
        }
        cin >> s;
        if(s[0] == '0'){
            int fir = 0;
            while(s[fir] == '0')++fir;
            cout << fir+1+n/2;
        }
        else{
            int lst = m-1;
            while(s[lst] == '0')--lst;
            cout << lst+1;
        }
        return 0;
    }
}int main(){return syk::main();}