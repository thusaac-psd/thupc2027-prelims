

#include <bits/stdc++.h>

using namespace std;

int main(){
    int n = 0;
    cin >> n;
    int m = (n + 1) / 2;
    cout << m << endl;
    for(int i  = 1;i <= m;i++){
        int l = i;
        int r = i + m - 1;
        if(r > n){
            r = n;
        }
        cout << l << " " << r << endl;
    }
    cout.flush();
    string input;
    cin >> input;
    int p = -114514;
    if(input.find('1') == string::npos)
    {
        cout << n;
        cout.flush();
        return 0;
    }
    if(input[0] == '1'){
        int cnt = 0;
        for(char c:input){
            if(c == '1'){
                cnt++;
            }
            p = cnt;
        }
    }else{
        int index = input.find('1');
        p = (index + 1) - 1 + m;
    }
    cout << p;
    cout.flush();
    return 0;
}