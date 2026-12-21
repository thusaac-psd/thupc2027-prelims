#include <bits/stdc++.h>
using namespace std;
namespace syk{
    int n;
    string s;
    int main(){
        cin >> n;
        if(n == 1){
            cout << "1\n1 1\n";
            cout.flush();
            cin >> s;
            cout << '1';
            cout.flush();
        }
        else{
int m = (n+1)/2;
        cout << m << endl;
        cout.flush();
        for(int i=1;i<=m;++i){
            cout << i << ' ' << i+(n/2)-1 << endl;
            cout.flush();
        }
        cin >> s;
        int flag = 0;
        for(char c:s)if(c=='1')flag = 1;
        if(!flag){
            cout << n;
        }
        else if(s[0] == '0'){
            int fir = 0;
            while(s[fir] == '0')++fir;
            cout << fir+n/2;
        }
        else{
            int lst = m-1;
            while(s[lst] == '0')--lst;
            cout << lst+1;
        }
        cout.flush();
        }
        
        return 0;
    }
}int main(){return syk::main();}