#include<iostream>
using namespace std;

int t, ans;
int cnta[27], cntb[27];
string sa, sb;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> t;
    for(int i = 1; i <= t; i++){
        cin >> sa >> sb;
        for(int i = 0; i < 26; i++){
            cnta[i] = cntb[i] = 0;
        }
        for(auto x : sa){
            cnta[x - 'a']++;
        }
        for(auto x : sb){
            cntb[x - 'a']++;
        }
        ans = 1;
        for(int i = 0; i < 26; i++){
            if(cnta[i] % 2 != cntb[i] % 2){
                ans = 0;
                break;
            }
        }
        cout << ans;
    }
    return 0;
}