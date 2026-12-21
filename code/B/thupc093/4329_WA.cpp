#include <bits/stdc++.h>
using namespace std;

static const int MAX_TOTAL_LENGTH = 15000000;
static const uint32_t MOD1 = 1000000007u;
static const uint32_t MOD2 = 1000000009u;
static const uint32_t BASE1 = 911382323u;
static const uint32_t BASE2 = 972663749u;

struct HashPair {
    uint32_t x;
    uint32_t y;

    bool operator<(const HashPair& other) const {
        if (x != other.x) return x < other.x;
        return y < other.y;
    }

    bool operator==(const HashPair& other) const {
        return x == other.x && y == other.y;
    }
};

static inline HashPair appendHash(const HashPair& previous, uint32_t value) {
    HashPair result;
    result.x = (uint32_t)(((uint64_t)previous.x * BASE1 + value) % MOD1);
    result.y = (uint32_t)(((uint64_t)previous.y * BASE2 + value) % MOD2);
    return result;
}

static inline HashPair multiplyHash(const HashPair& a, const HashPair& b) {
    HashPair result;
    result.x = (uint32_t)((uint64_t)a.x * b.x % MOD1);
    result.y = (uint32_t)((uint64_t)a.y * b.y % MOD2);
    return result;
}

static inline HashPair subtractHash(const HashPair& a, const HashPair& b) {
    HashPair result;
    result.x = (a.x >= b.x) ? (a.x - b.x) : (a.x + MOD1 - b.x);
    result.y = (a.y >= b.y) ? (a.y - b.y) : (a.y + MOD2 - b.y);
    return result;
}

static HashPair getPower(int exponent) {
    uint64_t power1 = 1;
    uint64_t power2 = 1;
    uint64_t base1 = BASE1;
    uint64_t base2 = BASE2;

    while (exponent > 0) {
        if (exponent & 1) {
            power1 = power1 * base1 % MOD1;
            power2 = power2 * base2 % MOD2;
        }
        base1 = base1 * base1 % MOD1;
        base2 = base2 * base2 % MOD2;
        exponent >>= 1;
    }

    HashPair result;
    result.x = (uint32_t)power1;
    result.y = (uint32_t)power2;
    return result;
}

static inline void addEdge(int u, int v, int edgeIndex,
                           int* head, int* to, int* nextEdge,
                           int* reverseHead, int* reverseTo, int* reverseNext) {
    to[edgeIndex] = v;
    nextEdge[edgeIndex] = head[u];
    head[u] = edgeIndex;

    reverseTo[edgeIndex] = u;
    reverseNext[edgeIndex] = reverseHead[v];
    reverseHead[v] = edgeIndex;
}

static int countReachableSongs(int start,
                               const int* head, const int* to, const int* nextEdge,
                               int totalNodes, int songCount,
                               bool* visited, int* stack) {
    for (int i = 0; i < totalNodes; ++i) {
        visited[i] = false;
    }

    int top = 0;
    int reached = 0;
    stack[top++] = start;
    visited[start] = true;

    while (top > 0) {
        int u = stack[--top];
        if (u < songCount) {
            ++reached;
        }

        for (int edge = head[u]; edge != -1; edge = nextEdge[edge]) {
            int v = to[edge];
            if (!visited[v]) {
                visited[v] = true;
                stack[top++] = v;
            }
        }
    }

    return reached;
}

static bool check(int length, int n, const int* positions, const HashPair* hashes,
                  HashPair* prefixHashes, HashPair* suffixHashes, HashPair* values,
                  int* head, int* reverseHead,
                  int* to, int* nextEdge,
                  int* reverseTo, int* reverseNext,
                  bool* visited, int* stack) {
    HashPair power = getPower(length);
    int valueCount = 0;

    for (int i = 0; i < n; ++i) {
        int offset = positions[i];
        int stringLength = positions[i + 1] - positions[i];

        prefixHashes[i] = hashes[offset + length - 1];

        int suffixStart = offset + stringLength - length;
        HashPair previous;
        if (suffixStart == offset) {
            previous.x = 0;
            previous.y = 0;
        } else {
            previous = hashes[suffixStart - 1];
        }

        HashPair removed = multiplyHash(previous, power);
        suffixHashes[i] = subtractHash(hashes[offset + stringLength - 1], removed);

        values[valueCount++] = prefixHashes[i];
        values[valueCount++] = suffixHashes[i];
    }

    sort(values, values + valueCount);

    int keyCount = 0;
    for (int i = 0; i < valueCount; ++i) {
        if (keyCount == 0 || !(values[i] == values[keyCount - 1])) {
            values[keyCount] = values[i];
            ++keyCount;
        }
    }

    int totalNodes = n + keyCount;
    for (int i = 0; i < totalNodes; ++i) {
        head[i] = -1;
        reverseHead[i] = -1;
    }

    int edgeCount = 0;
    for (int i = 0; i < n; ++i) {
        int suffixKey = lower_bound(values, values + keyCount, suffixHashes[i]) - values;
        addEdge(i, n + suffixKey, edgeCount++,
                head, to, nextEdge,
                reverseHead, reverseTo, reverseNext);

        int prefixKey = lower_bound(values, values + keyCount, prefixHashes[i]) - values;
        addEdge(n + prefixKey, i, edgeCount++,
                head, to, nextEdge,
                reverseHead, reverseTo, reverseNext);
    }

    int forwardReachable = countReachableSongs(
        0, head, to, nextEdge, totalNodes, n, visited, stack);
    if (forwardReachable != n) {
        return false;
    }

    int reverseReachable = countReachableSongs(
        0, reverseHead, reverseTo, reverseNext, totalNodes, n, visited, stack);
    return reverseReachable == n;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    HashPair* hashes = new HashPair[MAX_TOTAL_LENGTH];
    int* positions = new int[n + 1];
    int totalLength = 0;
    int minimumLength = INT_MAX;

    string input;
    for (int i = 0; i < n; ++i) {
        cin >> input;
        int length = (int)input.size();
        positions[i] = totalLength;

        HashPair previous;
        previous.x = 0;
        previous.y = 0;

        for (int j = 0; j < length; ++j) {
            uint32_t value = (uint32_t)(input[j] - 'a' + 1);
            previous = appendHash(previous, value);
            hashes[totalLength + j] = previous;
        }

        totalLength += length;
        minimumLength = min(minimumLength, length);
    }
    positions[n] = totalLength;
    string().swap(input);

    HashPair* prefixHashes = new HashPair[n];
    HashPair* suffixHashes = new HashPair[n];
    HashPair* values = new HashPair[2 * n];

    int nodeCapacity = 3 * n;
    int edgeCapacity = 2 * n;

    int* head = new int[nodeCapacity];
    int* reverseHead = new int[nodeCapacity];
    int* to = new int[edgeCapacity];
    int* nextEdge = new int[edgeCapacity];
    int* reverseTo = new int[edgeCapacity];
    int* reverseNext = new int[edgeCapacity];
    bool* visited = new bool[nodeCapacity];
    int* stack = new int[nodeCapacity];

    int low = 0;
    int high = minimumLength;

    while (low < high) {
        int middle = low + (high - low + 1) / 2;
        bool possible = check(
            middle, n, positions, hashes,
            prefixHashes, suffixHashes, values,
            head, reverseHead, to, nextEdge,
            reverseTo, reverseNext, visited, stack);

        if (possible) {
            low = middle;
        } else {
            high = middle - 1;
        }
    }

    cout << low << '\n';
    return 0;
}
