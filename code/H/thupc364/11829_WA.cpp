#include <iostream>
#include <vector>
#include <cmath>

struct Node
{
    int data = 0;
    int positive = 0;
    int negetive = 0;
    int zero = 0;
    std::vector<int> beside;
};

Node load_node(std::vector<Node> & tree, int parent, int me){
    auto & address = tree[me];
    if(address.data < 0){
        address.negetive += 1;
    }
    else if(address.data > 0){
        address.positive += 1;
    }
    else{
        address.zero += 1;
    }
    if(static_cast<int>(address.beside.size()) == 1){
        return address;
    }
    for(auto & child : address.beside){
        if(child == parent || child == me) continue;
        Node temp = load_node(tree, me, child);
        address.positive += temp.positive;
        address.negetive += temp.negetive;
        address.zero += temp.zero;
    }
    return address;
}

Node renew_node(std::vector<Node> & tree, int parent, int me, int addtion){
    auto & address = tree[me];
    address.zero = 0;
    address.negetive = 0;
    address.positive = 0;
    address.data += addtion;
    if(address.data < 0){
        address.negetive += 1;
    }
    else if(address.data > 0){
        address.positive += 1;
    }
    else{
        address.zero += 1;
    }
    if(static_cast<int>(address.beside.size()) == 1){
        return address;
    }
    for(auto & child : address.beside){
        if(child == parent || child == me) continue;
        Node temp = renew_node(tree, me, child, addtion);
        address.positive += temp.positive;
        address.negetive += temp.negetive;
        address.zero += temp.zero;
    }
    return address;
}

int solution(std::vector<Node> & tree, int parent, int me){
    int result = 0;
    auto & address = tree[me];
    if(static_cast<int>(address.beside.size()) == 1 && address.beside[0] == parent){
        result += std::abs(address.data);
        address.data = 0;
    }
    if(address.positive > address.negetive + address.zero){
        while(address.positive > address.negetive + address.zero){
            renew_node(tree, parent, me, -1);
            result++;
        }
    }
    else if(address.negetive > address.positive + address.zero){
        while(address.negetive > address.positive + address.zero){
            renew_node(tree, parent, me, 1);
            result++;
        }
    }
    while(address.data != 0){
        if(address.data > 0){
            for(auto & child : address.beside){
                if(child == parent || child == me) continue;
                if(tree[child].positive > tree[child].negetive + tree[child].zero){
                    renew_node(tree, me, child, -1);
                }
            }
            address.data--;
        }
        else if(address.data < 0){
            for(auto & child : address.beside){
                if(child == parent || child == me) continue;
                if(tree[child].negetive > tree[child].positive + tree[child].zero){
                    renew_node(tree, me, child, 1);
                }
            }
            address.data++;
        }
        result++;
    }
    for(auto & child : address.beside){
        if(child == parent || child == me) continue;
        result += solution(tree, me, child);
    }
    return result;
}

int main(){
    int T;
    std::cin >> T;
    std::vector<int> result;
    for(int i = 0; i < T; ++i){
        int n;//节点数
        std::cin >> n;
        Node o;
        std::vector<Node> tree(n, o);
        for(auto & x : tree){
            std::cin >> x.data;
        }
        for(int j = 0; j < n - 1; ++j){
            int node_a, node_b;
            std::cin >> node_a >> node_b;
            tree[node_a - 1].beside.push_back(node_b - 1);
            tree[node_b - 1].beside.push_back(node_a - 1);
        }
        //以0号节点为根节点
        load_node(tree, -1, 0);
        if(n == 1){
            result.push_back(std::abs(tree[0].data));
        }
        else{
            result.push_back(solution(tree, -1, 0));
        }
    }
    for(auto i : result){
        std::cout << i << std::endl;
    }
    return 0;
}
