#include <bits/stdc++.h>
using namespace std;

int main(){
    cin.tie(nullptr)->sync_with_stdio(false);
    int n;
    cin >> n;
    int m = (n + 1) / 2;
    cout << m << endl;
    for(int i = 1;i <= n / 2;i ++){
        cout << i << " " << i + n / 2 - 1 << endl;
    }
    if(n % 2 == 1){
        cout << n << " " << n << endl;
    }
    string s;
    cin >> s;
    if(n % 2 == 1 && s[m - 1] == '1'){
        cout << n << endl;
    }
    else{
        if(s[0] == '1'){
            int cnt = 0;
            for(int i = 0;i < s.length();i ++){
                if(s[i] == '1'){
                    cnt ++;
                }
                
            }
            cout << cnt << endl;
        }
        else{
            int cnt = 0;
            for(int i = 0;i < s.length();i ++){
                if(s[i] == '0'){
                    cnt ++;
                }
            }
            cout << cnt + n / 2 - (n % 2 == 1 ? 1 : 0) << endl;
        }
    }
}