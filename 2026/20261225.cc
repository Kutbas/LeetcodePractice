#include <mutex>
#include <vector>
#include <algorithm>
#include <climits>
#include <list>
#include <unordered_map>
#include <unordered_set>
#include <queue>
#include <stack>
#include <iostream>
#include <sstream>
#include <regex>
#include <map>
#include <set>
using namespace std;

struct ListNode
{
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

struct TreeNode
{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

class Solution
{
public:
    // 1
    vector<vector<string>> ret;
    vector<string> path;
    int N;
    bool Col[10], Dig1[20], Dig2[20];
    vector<vector<string>> solveNQueens(int n)
    {
        N = n;

        path.resize(n);
        for (int i = 0; i < n; i++)
            path[i].append(n, '.');

        dfs(0);

        return ret;
    }

    void dfs(int row)
    {
        if (row == N)
        {
            ret.push_back(path);
            return;
        }

        for (int col = 0; col < N; col++)
        {
            if (!Col[col] && !Dig1[row + col] && !Dig2[row - col + N])
            {
                path[row][col] = 'Q';
                Col[col] = Dig1[row + col] = Dig2[row - col + N] = true;
                dfs(row + 1);
                Col[col] = Dig1[row + col] = Dig2[row - col + N] = false;
                path[row][col] = '.';
            }
        }

        // return false;
    }

    // 2
    int maxEnvelopes(vector<vector<int>> &e)
    {
        int n = e.size();
        sort(e.begin(), e.end(), [&](const vector<int> &v1, const vector<int> &v2)
             { return v1[0] != v2[0] ? v1[0] < v2[0] : v1[1] > v2[1]; });

        vector<int> ret;
        ret.push_back(e[0][1]);

        for (int i = 1; i < n; i++)
        {
            if (e[i][1] > ret.back())
                ret.push_back(e[i][1]);
            else
            {
                int left = 0, right = ret.size() - 1;
                while (left < right)
                {
                    int mid = left + (right - left) / 2;
                    if (e[i][1] > ret[mid])
                        left = mid + 1;
                    else
                        right = mid;
                }
                ret[left] = e[i][1];
            }
        }

        return ret.size();
    }

    // 3
    vector<int> rearrangeBarcodes(vector<int> &barcodes)
    {
        int n = barcodes.size(), maxCount = 0, maxVal = 0;
        unordered_map<int, int> hash;
        for (auto b : barcodes)
        {
            if (++hash[b] > maxCount)
            {
                maxCount = hash[b];
                maxVal = b;
            }
        }

        vector<int> ret(n);
        int index = 0;

        for (int i = 0; i < maxCount; i++)
        {
            if (index >= n)
                index = 1;

            ret[index] = maxVal;
            index += 2;
        }

        hash.erase(maxVal);
        for (auto [a, b] : hash)
            for (int i = 0; i < b; i++)
            {
                if (index >= n)
                    index = 1;

                ret[index] = a;
                index += 2;
            }

        return ret;
    }

    // 4 Singleton

    // 5
    vector<int> ret;

    void preOrder(TreeNode *root)
    {
        if (root == nullptr)
            return;

        ret.push_back(root->val);
        preOrder(root->left);
        preOrder(root->right);
    }

    vector<int> preorderTraversal(TreeNode *root)
    {
        preOrder(root);

        return ret;
    }

    // 6
    vector<string> uncommonFromSentences(string s1, string s2)
    {
        unordered_map<string, int> hash;

        auto countWord = [&](const string s)
        {
            string word;
            istringstream iss(s);

            while (iss >> word)
                hash[word]++;
        };

        countWord(s1);
        countWord(s2);

        vector<string> ret;
        for (auto [a, b] : hash)
            if (b == 1)
                ret.push_back(a);

        return ret;
    }

    // 7
    int findMinArrowShots(vector<vector<int>> &points)
    {
        if (points.empty())
            return 0;

        sort(points.begin(), points.end());

        int ret = 1, right = points[0][1];

        for (int i = 1; i < points.size(); i++)
        {
            int a = points[i][0], b = points[i][1];

            if (a <= right)
                right = min(right, b);
            else
            {
                right = b;
                ret++;
            }
        }

        return ret;
    }
};