#include <bits/stdc++.h>
using namespace std;
string s1,s2;
long long a1[27];
long long a2[27];
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0); 
    long long t;
    cin >> t;
    while (t--){
        cin >> s1>>s2;
        for (int i=1;i<=26;i++){
            a1[i]=a2[i]=0;
        }
        for (int i=0;i<s1.size();i++){
            a1[(long long )(s1[i])-'a'+1]++;
        }
        for (int i=0;i<s2.size();i++){
            a2[(long long )(s2[i])-'a'+1]++;
        }
        bool ok=1;
        for (int i=1;i<=26;i++){
            if (abs(a1[i]-a2[i])%2==1){
                cout << 0;
                ok=0;
                break;

            }

        }
        if (ok){
            cout << 1;
        }
    }
    return 0;
}