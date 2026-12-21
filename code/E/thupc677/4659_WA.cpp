#include <bits/stdc++.h>
using namespace std;
long long n;
long long cishu;
bool zb;
string s;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0); 
    cin >> n;
    cout << (n+1)/2 << endl;
    cout << 1 << " " << n/2 << endl;
    if (n%2==1){
        for (int i=0;(n/2+1)-i>1;i++){
            cout << (n/2+1)-i << " " << (n/2+1)+i << endl;
        }
        cin >> s;
        if (s[0]=='1'){
            zb=1;
        }
        else{
            zb=0;
        }
        for (int i=1;i<s.size();i++){
            if (s[i]=='1'){
                if (zb){
                    cout << n/2+1-i+1 << endl;
                }
                else{
                    cout << n/2+1+i-1 << endl;
                }
                return 0;
                
            }
        }
        if (zb){
            cout << 1 << endl;
        }
        else{
            cout << n << endl;
        }
    }
    else{
        for (int i=n/2;i>1;i--){
            cout << i << " " << n/2+(n/2-i)+1 << endl;
        }
        cin >> s;
        if (s[0]=='1'){
            zb=1;
        }
        else{
            zb=0;
        }
        for (int i=1;i<s.size();i++){
            if (s[i]=='1'){
                if (zb){
                    cout << n/2-i+1 << endl;
                }
                else{
                    cout << n/2+i+2 << endl;
                }
                return 0;
            }
        }
        if (zb){
            cout << 1 << endl;
        }
        else{
            cout << n << endl;
        }
    }
    
    

    return 0;
}