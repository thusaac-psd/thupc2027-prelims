#include <bits/stdc++.h>
using namespace std;

static const int MAX_TOTAL_LENGTH = 15000000;

static int findDSU(int* parent, int x) {
    int root = x;
    while (parent[root] != root) {
        root = parent[root];
    }

    while (parent[x] != x) {
        int next = parent[x];
        parent[x] = root;
        x = next;
    }
    return root;
}

static bool checkForward(int length, int groupCount,
                         const int* groupTerminal,
                         const int* fail,
                         const int* depth,
                         const int* trieLeft,
                         const int* trieRight,
                         bool* seen,
                         int* successor,
                         int* songStack) {
    for (int i = 0; i < groupCount; ++i) {
        seen[i] = false;
    }
    for (int i = 0; i <= groupCount; ++i) {
        successor[i] = i;
    }

    seen[0] = true;
    successor[0] = findDSU(successor, 1);

    int top = 0;
    songStack[top++] = 0;

    while (top > 0) {
        int group = songStack[--top];
        int node = groupTerminal[group];

        while (node != 0 && depth[node] >= length) {
            int left = trieLeft[node];
            int right = trieRight[node];

            if (left < groupCount) {
                int next = findDSU(successor, left);
                while (next <= right) {
                    seen[next] = true;
                    songStack[top++] = next;
                    successor[next] = findDSU(successor, next + 1);
                    next = findDSU(successor, next);
                }
            }

            node = fail[node];
        }
    }

    for (int i = 0; i < groupCount; ++i) {
        if (!seen[i]) return false;
    }
    return true;
}

static bool checkReverse(int length, int groupCount,
                         const int* groupTerminal,
                         const int* parent,
                         const int* depth,
                         const int* failureLeft,
                         const int* failureRight,
                         const int* failRankToGroup,
                         const int* groupToFailRank,
                         bool* seen,
                         int* successor,
                         int* rankStack) {
    for (int i = 0; i < groupCount; ++i) {
        seen[i] = false;
    }
    for (int i = 0; i <= groupCount; ++i) {
        successor[i] = i;
    }

    int startRank = groupToFailRank[0];
    seen[0] = true;
    successor[startRank] = findDSU(successor, startRank + 1);

    int top = 0;
    rankStack[top++] = startRank;

    while (top > 0) {
        int rank = rankStack[--top];
        int group = failRankToGroup[rank];
        int node = groupTerminal[group];

        while (node != -1 && depth[node] >= length) {
            int left = failureLeft[node];
            int right = failureRight[node];

            if (left < groupCount) {
                int next = findDSU(successor, left);
                while (next <= right) {
                    int nextGroup = failRankToGroup[next];
                    seen[nextGroup] = true;
                    rankStack[top++] = next;
                    successor[next] = findDSU(successor, next + 1);
                    next = findDSU(successor, next);
                }
            }

            node = parent[node];
        }
    }

    for (int i = 0; i < groupCount; ++i) {
        if (!seen[i]) return false;
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    int* firstChild = new int[MAX_TOTAL_LENGTH + 1];
    int* nextSibling = new int[MAX_TOTAL_LENGTH + 1];
    unsigned char* edgeChar = new unsigned char[MAX_TOTAL_LENGTH + 1];
    int* fail = new int[MAX_TOTAL_LENGTH + 1];
    int* depth = new int[MAX_TOTAL_LENGTH + 1];

    firstChild[0] = -1;
    nextSibling[0] = -1;
    fail[0] = 0;
    depth[0] = 0;

    int nodeCount = 1;
    int* originalTerminal = new int[n];
    int minimumLength = INT_MAX;
    int maximumLength = 0;

    string input;
    for (int i = 0; i < n; ++i) {
        cin >> input;
        int length = (int)input.size();
        minimumLength = min(minimumLength, length);
        maximumLength = max(maximumLength, length);

        int node = 0;
        for (int j = 0; j < length; ++j) {
            unsigned char c = (unsigned char)(input[j] - 'a');
            int child = firstChild[node];

            while (child != -1 && edgeChar[child] != c) {
                child = nextSibling[child];
            }

            if (child == -1) {
                child = nodeCount++;
                firstChild[child] = -1;
                nextSibling[child] = firstChild[node];
                edgeChar[child] = c;
                fail[child] = 0;
                depth[child] = depth[node] + 1;
                firstChild[node] = child;
            }

            node = child;
        }

        originalTerminal[i] = node;
    }

    int* bfsQueue = new int[nodeCount];
    int queueHead = 0;
    int queueTail = 0;

    for (int child = firstChild[0]; child != -1; child = nextSibling[child]) {
        fail[child] = 0;
        bfsQueue[queueTail++] = child;
    }

    while (queueHead < queueTail) {
        int u = bfsQueue[queueHead++];

        for (int v = firstChild[u]; v != -1; v = nextSibling[v]) {
            unsigned char c = edgeChar[v];
            int candidate = fail[u];
            int matchedChild = -1;

            while (candidate != 0) {
                int x = firstChild[candidate];
                while (x != -1 && edgeChar[x] != c) {
                    x = nextSibling[x];
                }

                if (x != -1) {
                    matchedChild = x;
                    break;
                }

                candidate = fail[candidate];
            }

            if (matchedChild == -1) {
                int x = firstChild[0];
                while (x != -1 && edgeChar[x] != c) {
                    x = nextSibling[x];
                }
                if (x != -1) matchedChild = x;
            }

            fail[v] = (matchedChild == -1) ? 0 : matchedChild;
            bfsQueue[queueTail++] = v;
        }
    }

    delete[] bfsQueue;
    delete[] edgeChar;

    int* parent = new int[nodeCount];
    bool* isTerminal = new bool[nodeCount];
    for (int i = 0; i < nodeCount; ++i) {
        isTerminal[i] = false;
    }
    for (int i = 0; i < n; ++i) {
        isTerminal[originalTerminal[i]] = true;
    }

    int* groupTerminal = new int[n];
    int* dfsStack = new int[nodeCount];
    int groupCount = 0;
    int top = 0;

    parent[0] = -1;
    dfsStack[top++] = 0;

    while (top > 0) {
        int u = dfsStack[--top];

        if (isTerminal[u]) {
            groupTerminal[groupCount++] = u;
        }

        for (int child = firstChild[u]; child != -1; child = nextSibling[child]) {
            parent[child] = u;
            dfsStack[top++] = child;
        }
    }

    delete[] isTerminal;
    delete[] dfsStack;

    int* trieLeft = new int[nodeCount];
    int* trieRight = new int[nodeCount];

    for (int i = 0; i < nodeCount; ++i) {
        trieLeft[i] = groupCount;
        trieRight[i] = -1;
    }

    for (int group = 0; group < groupCount; ++group) {
        int node = groupTerminal[group];
        trieLeft[node] = group;
        trieRight[node] = group;
    }

    for (int node = nodeCount - 1; node >= 1; --node) {
        int p = parent[node];
        trieLeft[p] = min(trieLeft[p], trieLeft[node]);
        trieRight[p] = max(trieRight[p], trieRight[node]);
    }

    delete[] firstChild;
    delete[] nextSibling;

    int* failureHead = new int[nodeCount];
    int* failureNext = new int[nodeCount];

    for (int i = 0; i < nodeCount; ++i) {
        failureHead[i] = -1;
    }

    for (int node = 1; node < nodeCount; ++node) {
        int p = fail[node];
        failureNext[node] = failureHead[p];
        failureHead[p] = node;
    }

    isTerminal = new bool[nodeCount];
    for (int i = 0; i < nodeCount; ++i) {
        isTerminal[i] = false;
    }
    for (int group = 0; group < groupCount; ++group) {
        isTerminal[groupTerminal[group]] = true;
    }

    int* failRankNode = new int[groupCount];
    int failRankCount = 0;
    int current = 0;
    fail[0] = -1;

    if (isTerminal[0]) {
        failRankNode[failRankCount++] = 0;
    }

    while (current != -1) {
        int child = failureHead[current];

        if (child != -1) {
            failureHead[current] = failureNext[child];
            current = child;

            if (isTerminal[current]) {
                failRankNode[failRankCount++] = current;
            }
        } else {
            if (current != 0) {
                current = fail[current];
            } else {
                current = -1;
            }
        }
    }

    fail[0] = 0;

    delete[] failureHead;
    delete[] failureNext;
    delete[] isTerminal;

    int* sortOrder = new int[groupCount];
    int* sortedNode = new int[groupCount];
    int* sortedGroup = new int[groupCount];

    for (int i = 0; i < groupCount; ++i) {
        sortOrder[i] = i;
    }

    sort(sortOrder, sortOrder + groupCount, [groupTerminal](int a, int b) {
        return groupTerminal[a] < groupTerminal[b];
    });

    for (int i = 0; i < groupCount; ++i) {
        int group = sortOrder[i];
        sortedNode[i] = groupTerminal[group];
        sortedGroup[i] = group;
    }

    int* failRankToGroup = new int[groupCount];
    int* groupToFailRank = new int[groupCount];

    for (int rank = 0; rank < groupCount; ++rank) {
        int node = failRankNode[rank];
        int sortedIndex = lower_bound(sortedNode, sortedNode + groupCount, node) - sortedNode;
        int group = sortedGroup[sortedIndex];

        failRankToGroup[rank] = group;
        groupToFailRank[group] = rank;
    }

    delete[] sortOrder;
    delete[] sortedNode;
    delete[] sortedGroup;

    int* depthCount = new int[maximumLength + 1];
    for (int i = 0; i <= maximumLength; ++i) {
        depthCount[i] = 0;
    }
    for (int node = 0; node < nodeCount; ++node) {
        ++depthCount[depth[node]];
    }

    int prefixSum = 0;
    for (int d = 0; d <= maximumLength; ++d) {
        int count = depthCount[d];
        depthCount[d] = prefixSum;
        prefixSum += count;
    }

    int* depthOrder = new int[nodeCount];
    for (int node = 0; node < nodeCount; ++node) {
        int d = depth[node];
        depthOrder[depthCount[d]++] = node;
    }
    delete[] depthCount;

    int* failureLeft = new int[nodeCount];
    int* failureRight = new int[nodeCount];

    for (int node = 0; node < nodeCount; ++node) {
        failureLeft[node] = groupCount;
        failureRight[node] = -1;
    }

    for (int rank = 0; rank < failRankCount; ++rank) {
        int node = failRankNode[rank];
        failureLeft[node] = rank;
        failureRight[node] = rank;
    }

    for (int i = nodeCount - 1; i >= 1; --i) {
        int node = depthOrder[i];
        int p = fail[node];

        failureLeft[p] = min(failureLeft[p], failureLeft[node]);
        failureRight[p] = max(failureRight[p], failureRight[node]);
    }

    delete[] depthOrder;
    delete[] failRankNode;

    bool* seen = new bool[groupCount];
    int* successor = new int[groupCount + 1];
    int* workStack = new int[groupCount];

    int low = 0;
    int high = minimumLength;

    while (low < high) {
        int middle = low + (high - low + 1) / 2;

        bool forward = checkForward(
            middle, groupCount, groupTerminal, fail, depth,
            trieLeft, trieRight, seen, successor, workStack);

        bool reverse = checkReverse(
            middle, groupCount, groupTerminal, parent, depth,
            failureLeft, failureRight, failRankToGroup, groupToFailRank,
            seen, successor, workStack);

        if (forward && reverse) {
            low = middle;
        } else {
            high = middle - 1;
        }
    }

    cout << low << '\n';
    return 0;
}
