#include <iostream>
using namespace std;
string a,b;
int t;
int cnt[200];
int main() {
    cin>>t;
    while(t--){
        cin>>a>>b;
        int n=a.size();
        int m=b.size();
        if(n%2!=m%2){
            cout<<"0";
            continue;
        }for(char&c:a){
            cnt[c]++;
        }for(char&c:b){
            cnt[c]--;
        }int flag=1;
        for(int i='a';i<='z';i++){
            if(cnt[i]%2!=0){
                cout<<"0";
                flag=0;
                break;
            }cnt[i]=0;
        }if(flag)cout<<"1";
    }
    return 0;
}
