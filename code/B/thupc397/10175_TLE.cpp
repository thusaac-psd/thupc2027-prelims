#include <iostream>
#include <algorithm>
#include <string>
#include <vector>
using namespace std;
int f(const string& a,const string& b){
    int max_len=min(a.length(),b.length());
    if(a==b){
        max_len-=51;
    }
    for(int q=max_len;q>=1;q--){
        if(a.substr(a.length()-q)==
        b.substr(0,q)){
            return q;
        }
    }
    return 0;
}
vector<int> all_f_result(const vector<string>& brr,int n){
    vector<int> r;
    for(int j=0;j<n;j++){
        for(int p=j;p<n;p++){
            string a,b;
            b=brr[p];
            a=brr[j];
            if(j==p){
                r.push_back(f(a,b));
            }else{
                r.push_back(f(a,b));
                r.push_back(f(b,a));
            }
        }
    }
    return r;
}
int main()
{
    int n;
    cin>>n;
    vector<string> s1(n);
    for(int i=0;i<n;i++){
        cin>>s1[i];
    }
    vector<int> s=all_f_result(s1,n);
    sort(s.begin(),s.end());
    int target_index=n*n-n;
    cout<<s[target_index];
    return 0;
}








