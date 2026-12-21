#include <cstring>
#include <string>
#include <stdio.h>
#include <cmath>
#include <algorithm>
#include <iostream>
#include <stack>
#include <queue>
#include <limits.h>
#include <list>
#include <set>
#include <map>
#include <unordered_map>
#include <bitset>
#include <random>
#include <vector>
#include <cassert>
#define sc scanf 
#define pr printf 
#define v1 first 
#define v2 second 
#define ll long long 
#define IINF 0x3f3f3f3f
#define INF 0x3f3f3f3f3f3f3f3f
#define lowbit(x) ((x)&(-(x)))
using namespace std;
const int N=1e6+5;int cnt[26];
int main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int n;cin>>n;
    while(n--){
        string s,t;
        cin>>s>>t;
        for(auto y:s)cnt[y-'a']++;
        for(auto y:t)cnt[y-'a']--;
        bool ok=1;
        for(int i=0; i < 26; i++){
            ok&=cnt[i]%2==0;
            cnt[i]=0;
        }
        cout << ok;
    }
    return 0;
}