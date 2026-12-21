#include<bits/stdc++.h>
using namespace std;

#define int long long

struct node {
    int x,id;
    bool operator<(node y) const {
        return x>y.x;
    }
};

int n;

signed main()
{
    int t;
    cin >> t;
    while(t--)
    {
        cin >> n;
        priority_queue<node> q;
        for(int i=1;i<=n;i++)
        {
            int x;
            cin >> x;
            q.push({x,i});
        }
        vector<string> op;
        while(q.size()>1)
        {
            node t1=q.top();
            q.pop();
            node t2=q.top();
            q.pop();
            node t3;
            if(!q.empty())
            {
                t3=q.top();
                q.pop();
            }
            else t3={-1,-1};
            if(t1.x==t2.x&&t2.x==t3.x)
            {
                if(!q.empty()&&t3.x==q.top().x)
                {
                    if(t3.id!=-1)q.push(t3);
                    op.push_back("2 "+to_string(t1.id)+" "+to_string(t2.id));
                    q.push({t1.x*2,min(t1.id,t2.id)});
                }
                else {
                    op.push_back("3 "+to_string(t1.id)+" "+to_string(t2.id)+" "+to_string(t3.id));
                    q.push({t1.x*3,min(t1.id,min(t2.id,t3.id))});
                }
            }
            else if(t1.x==t2.x)
            {
                if(t3.id!=-1)q.push(t3);
                op.push_back("2 "+to_string(t1.id)+" "+to_string(t2.id));
                q.push({t1.x*2,min(t1.id,t2.id)});
            }
            else break;
        }
        if(q.size()!=1)cout << "No" << '\n';
        else {
            cout << "Yes" << '\n';
            cout << op.size() << '\n';
            for(auto i:op)cout << i << '\n';
        }
    }
    return 0;
}
/*
2
3
1 2 3
8
1 1 1 2 2 2 3 6

2
3
1 2 3
8
3 6 6
1 4 7 8
*/