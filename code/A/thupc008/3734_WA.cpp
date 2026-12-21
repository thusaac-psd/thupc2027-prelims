#include <iostream>
using namespace std;
string a,b;
int t;
int cnt[200];
int main() {
    cin>>t;
    while(t--){
        cin>>a>>b;
        for(char&c:a){
            cnt[c]++;
        }for(char&c:b){
            cnt[c]--;
        }int flag=1;
        for(int i='a';i<='z';i++){
            if(cnt[i]&1==1){
                cout<<"0";
                flag=0;
                break;
            }
        }if(flag)cout<<"1";
    }
    return 0;
}
