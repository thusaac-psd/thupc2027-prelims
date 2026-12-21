#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

int numa[26], numb[26];

int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T;
    cin >> T;
    while(T--){
        for(int i = 0; i < 26; i++)numa[i] = numb[i] = 0;
        string a, b;
        cin >> a >> b;
  
        for(int i = 0; i < a.size(); i++){
            numa[a[i] - 'a']++;
            numa[a[i] - 'a'] %= 2;
        }
        for(int i = 0; i < b.size(); i++){
            numb[b[i] - 'a']++;
            numb[b[i] - 'a'] %= 2;
        }
        bool flag = 0;
        for(int i = 0; i < 26; i++){
            if(numa[i] != numb[i]){
                cout << 0;
                flag = 1;
                break;
            }
        }
        if(!flag)cout << 1;
    }
}