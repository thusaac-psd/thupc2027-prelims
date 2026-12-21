

#include <bits/stdc++.h>

using namespace std;


string input1;
string input2;
int tmp[200][2] = {0};
void Core(){
    memset(tmp,0,sizeof(tmp));
    for(int i = 0;i < input1.size();i++){
        tmp[input1[i]][0]++;
    }
    for(int i = 0;i < input2.size();i++){
        tmp[input2[i]][0]++;
    }
    int cnt1 = 0,cnt2 = 0;
    for(int i = 1;i < 200;i++){
        if(tmp[i][0] % 2){
            cnt1++;
        }
        if(tmp[i][1] % 2){
            cnt2++;
        }
    }
    if(cnt1 == cnt2){
        cout << 1;
    }else{
        cout << 0;
    }
}

int main(){
    int n = 0;
    cin >> n;
    while(n--){
        input1.clear();
        input2.clear();
        cin >> input1;
        cin >> input2;
        Core();
    }
    return 0;
}