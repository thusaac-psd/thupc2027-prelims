#include <iostream>
using namespace std;
int cnta[30];
int cntb[30];
int main() {
    int _;
    cin>>_;
    while(_--){
        string a;
        string b;
        cin>>a>>b;
        if(a.size()%2!=b.size()%2){
            cout<<0;
            continue;
        }
        for(int i=0;i<27;i++){
            cnta[i]=0;
            cntb[i]=0;
        }
        for(int i=0;i<a.size();i++){
            cnta[(a[i]-'A')]++;
        }
        for(int i=0;i<b.size();i++){
            cntb[(b[i]-'A')]++;
        }
        int can=1;
        for(int i=0;i<=25;i++){
            if(cnta[i]%2!=cntb[i]%2){
                can=0;
            }
        }
        cout<<can;
    }
    return 0;
}
