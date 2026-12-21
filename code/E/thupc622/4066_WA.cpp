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
    pr("%d\n",n-1);fflush(stdout);
    for(int i=1; i < n; i++){
        pr("%d %d\n",i,i);
        fflush(stdout);
    }
    fflush(stdout);
    sc("%s",s+1);
    for(int i=1; i < n; i++){
        if(s[i]=='1'){
            pr("%d",i);
            fflush(stdout);return 0;
        }
    }
    fflush(stdout);
    pr("%d",n);
    return 0;
}