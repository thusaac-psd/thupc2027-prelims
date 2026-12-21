#include<bits/stdc++.h>
using namespace std;
long long t,n,h;
long long a[200005];
int c[65][45], need[65][45], F[65][45], X[65][45], Y[65][45];
unordered_map<long long, priority_queue<int> > wz;
long long pow2[65], pow3[45];

int main(){
    pow2[0]=1; for(int i=1;i<=60;i++) pow2[i]=pow2[i-1]*2;
    pow3[0]=1; for(int i=1;i<=40;i++) pow3[i]=pow3[i-1]*3;
    cin>>t;
    while(t--&&cin>>n){
        h=0;
        for(int i=1;i<=n;i++){
            cin>>a[i];
            h+=a[i];
        }
        bool ok=true;
        int maxP=0,maxQ=0;
        wz.clear();
        memset(c,0,sizeof(c));
        memset(need,0,sizeof(need));
        memset(F,0,sizeof(F));
        memset(X,0,sizeof(X));
        memset(Y,0,sizeof(Y));
        
        for(int i=1;i<=n;i++){
            if(h%a[i]!=0){
                ok=false;
                break;
            }
            long long w=h/a[i];
            int p=0,q=0;
            long long tmp=w;
            while(tmp%2==0){
                p++;
                tmp/=2;
            }
            while(tmp%3==0){
                q++;
                tmp/=3;
            }
            if(tmp!=1){
                ok=false;
                break;
            }
            c[p][q]++;
            maxP=max(maxP,p);
            maxQ=max(maxQ,q);
            wz[w].push(-i);
        }
        if(!ok){
            cout<<"No"<<endl;
            continue;
        }
        
        // 自底向上计算 need 数组：need[p][q] 表示为了满足其后代，至少需要多少个当前权重
        for(int s=maxP+maxQ;s>=0;s--){
            for(int p=0;p<=s;p++){
                int q=s-p;
                if(p>60||q>40) continue;
                int needL = (p+1<=60) ? need[p+1][q] : 0;
                int needR = (q+1<=40) ? need[p][q+1] : 0;
                need[p][q] = c[p][q] + (needL+1)/2 + (needR+2)/3;
            }
        }
        
        // 如果根节点最少需要超过 1 个，说明无解
        if(need[0][0] > 1){
            cout<<"No"<<endl;
            continue;
        }
        
        // 自顶向下分配
        F[0][0] = 1;
        for(int s=0;s<=maxP+maxQ;s++){
            for(int p=0;p<=s;p++){
                int q=s-p;
                if(p>60||q>40) continue;
                if(F[p][q] < c[p][q]){
                    ok=false;
                    break;
                }
                int R = F[p][q] - c[p][q];
                int needL = (p+1<=60) ? need[p+1][q] : 0;
                int needR = (q+1<=40) ? need[p][q+1] : 0;
                
                // 优先满足左子树（2的合并），多余的分给右子树（3的合并）
                int x = (needL + 1) / 2;
                int y = R - x;
                
                if(y < (needR + 2) / 3){
                    y = (needR + 2) / 3;
                    x = R - y;
                }
                
                if(x < 0 || y < 0 || 2*x < needL || 3*y < needR){
                    ok=false;
                    break;
                }
                
                X[p][q] = x;
                Y[p][q] = y;
                
                if(p+1<=60) F[p+1][q] = 2*x;
                if(q+1<=40) F[p][q+1] = 3*y;
            }
            if(!ok) break;
        }
        
        if(!ok){
            cout<<"No"<<endl;
            continue;
        }
        
        // 模拟正向合并，记录操作方案
        vector<tuple<int, int, int, int>> ans; // {d, id1, id2, id3}
        
        // 按权重从大到小（自底向上）合并
        for(int s=maxP+maxQ;s>=1;s--){
            for(int p=0;p<=s;p++){
                int q=s-p;
                if(p>60||q>40) continue;
                long long w = pow2[p] * pow3[q];
                int num2 = X[p][q];
                int num3 = Y[p][q];
                
                for(int k=0;k<num2;k++){
                    if(wz[w].size() < 2){
                        ok=false;
                        break;
                    }
                    int id1 = -wz[w].top(); wz[w].pop();
                    int id2 = -wz[w].top(); wz[w].pop();
                    ans.push_back({2, id1, id2, 0});
                    wz[2*w].push(-id1); // 保留编号最小的 id1
                }
                if(!ok) break;
                
                for(int k=0;k<num3;k++){
                    if(wz[w].size() < 3){
                        ok=false;
                        break;
                    }
                    int id1 = -wz[w].top(); wz[w].pop();
                    int id2 = -wz[w].top(); wz[w].pop();
                    int id3 = -wz[w].top(); wz[w].pop();
                    ans.push_back({3, id1, id2, id3});
                    wz[3*w].push(-id1); // 保留编号最小的 id1
                }
                if(!ok) break;
            }
            if(!ok) break;
        }
        
        if(!ok){
            cout<<"No"<<endl;
        }else{
            cout<<"Yes"<<endl;
            cout<<ans.size()<<endl;
            for(auto &op : ans){
                int d = get<0>(op);
                cout<<d<<" "<<get<1>(op)<<" "<<get<2>(op);
                if(d==3) cout<<" "<<get<3>(op);
                cout<<"\n";
            }
        }
    }
    return 0;
}