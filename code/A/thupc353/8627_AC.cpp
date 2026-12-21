#include<bits/stdc++.h>
using namespace std;
int T,n,m,t1[30],t2[30],bj;string a,b;
signed main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    	cin>>T;while(T--){
        		cin>>a>>b,bj=1;
                		n=a.size(),m=b.size();
                        		for(int i=0;i<n;++i){
                                			++t1[a[i]-'a'];
                                            		}for(int i=0;i<m;++i){
                                                    			++t2[b[i]-'a'];
                                                                		}for(int i=0;i<26;++i){
                                                                        			n=t1[i]&1,m=t2[i]&1;
                                                                                    			if(n!=m){bj=0;break;}
                                                                                                		}cout<<bj;
                                                                                                        		for(int i=0;i<26;++i) t1[i]=t2[i]=0;
                                                                                                                	}return 0;
                                                                                                                    }
                                                                                                                    