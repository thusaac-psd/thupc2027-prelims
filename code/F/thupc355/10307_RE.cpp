#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
struct Node{
    vector<int> position2;
    vector<int> position3;
};
vector<Node> memory;
bool merge1(vector<long long> item,int NumOfSteps){
    int n=item.size();
    vector<int> index(n);
    for(int i=0;i<n;i++) index.at(i)=i;
    sort(index.begin(),index.end(),
        [&](int i, int j){
            if(item.at(i)==-1) return false;
            if(item.at(j)==-1) return true;
            return item.at(i)<item.at(j);
        }
    );
    int count=0;
    long long val=item.at(index.at(0));
    while(val==item.at(index.at(count))) count++;
    if(count==1 && item.at(index.at(1))!=-1) return false;
    else if(count==1) {
        int steps=memory.size();
        cout << "yes" << endl;
        cout << NumOfSteps << endl;
        for(int i=0;i<steps;i++){
            int num2=memory.at(i).position2.size();
            for(int j=0;j<num2;j+=2){
                cout << 2 << " ";
                cout << memory.at(i).position2.at(j)+1 << " ";
                cout << memory.at(i).position2.at(j+1)+1 << endl;
            }
            int num3=memory.at(i).position3.size();
            for(int j=0;j<num3;j+=3){
                cout << 3 << " ";
                cout << memory.at(i).position3.at(j)+1 << " ";
                cout << memory.at(i).position3.at(j+1)+1 << " ";
                cout << memory.at(i).position3.at(j+2)+1 << endl;
            }
        }
        return true;
    }
    for(int i=0;i*2<=count;i++){
        if((count-i*2)%3!=0) continue;
        NumOfSteps+=i+(count-i*2)/3;
        Node node;
        for(int j=0;j<i;j++){
            item.at(index.at(j*2))*=2;
            item.at(index.at(j*2+1))=-1;
            node.position2.push_back(index.at(j*2));
            node.position2.push_back(index.at(j*2+1));
        }
        int tmp1=i*2;
        int tmp2=(count-i*2)/3;
        for(int j=0;j<tmp2;j++){
            item.at(index.at(tmp1+j*3))*=3;
            item.at(index.at(tmp1+j*3+1))=-1;
            item.at(index.at(tmp1+j*3+2))=-1;
            node.position3.push_back(index.at(j*3));
            node.position3.push_back(index.at(j*3+1));
            node.position3.push_back(index.at(j*3+2));
        }
        memory.push_back(node);
        if(merge1(item,NumOfSteps)) return true;
        memory.pop_back();
    }


}

int main(){
    int X;
    cin >> X;
    for(int x=0;x<X;x++){
        int n;
        cin >> n;
        vector<long long> item(n);
        for(int i=0;i<n;i++){
            cin >> item.at(i);
        }
        if(!merge1(item,0)) cout << "no" << endl;
    }
}