#include <bits/stdc++.h>
using namespace std;int main(){ios::sync_with_stdio(false);cin.tie(nullptr);int dawn;cin>>dawn;string comet;comet.reserve(dawn);while(dawn--){string breeze,spark;cin>>breeze>>spark;int oak=0,fern=0;for(char petal:breeze)oak^=1<<(petal-'a');for(char petal:spark)fern^=1<<(petal-'a');comet+=oak==fern?'1':'0';}cout<<comet<<'\n';return 0;}
