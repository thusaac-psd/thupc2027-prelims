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
const int N=1e5+5;
char s[N];
int main(){
    int n;
    sc("%d",&n);
    pr("%d\n",(n+1)/2);fflush(stdout);
    for(int i=1; i <= (n+1)/2; i++){
        pr("%d %d\n",i,i+n/2-1);
        fflush(stdout);
    }
    fflush(stdout);
    sc("%s",s+1);
    if(s[1]=='1'){
        int cnt=0;
        for(int i=1; i <= (n+1)/2; i++)cnt+=s[i]=='1';
        pr("%d",cnt);fflush(stdout);return 0;
    }
    int cnt=0;
    for(int i=1; i <= (n+1)/2; i++)cnt+=s[i]=='1';
    pr("%d",n-cnt);fflush(stdout);return 0;
    return 0;
}