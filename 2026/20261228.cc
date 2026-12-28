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
    vector<int> singleNumber(vector<int> &nums)
    {
        int xorsum = 0;
        for (auto n : nums)
            xorsum ^= n;

        int lsb = xorsum == INT_MIN ? xorsum : xorsum & (-xorsum);

        int x = 0, y = 0;
        for (auto n : nums)
        {
            if (n & lsb)
                x ^= n;
            else
                y ^= n;
        }

        return {x, y};
    }

    // 2
    int m, n;
    bool Row[9][10], Col[9][10], Grid[3][3][10];
    bool isValidSudoku(vector<vector<char>> &board)
    {
        m = board.size(), n = board[0].size();

        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
            {
                if (board[i][j] != '.')
                {
                    int num = board[i][j] - '0';
                    if (Row[i][num] || Col[j][num] || Grid[i / 3][j / 3][num])
                        return false;
                    Row[i][num] = Col[j][num] = Grid[i / 3][j / 3][num] = true;
                }
            }

        return true;
    }

    // 3
    int m, n;
    int dx[4] = {0, 0, 1, -1};
    int dy[4] = {1, -1, 0, 0};
    bool vis[201][201];
    int memo[201][201];
    int longestIncreasingPath(vector<vector<int>> &matrix)
    {
        m = matrix.size(), n = matrix[0].size();

        int ret = 0;
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
            {
                vis[i][j] = true;
                ret = max(ret, 1 + dfs(matrix, i, j));
                vis[i][j] = false;
            }

        return ret;
    }

    int dfs(vector<vector<int>> &matrix, int i, int j)
    {
        if (memo[i][j])
            return memo[i][j];

        int ret = 0;
        for (int k = 0; k < 4; k++)
        {
            int x = i + dx[k], y = j + dy[k];
            if (x >= 0 && x < m && y >= 0 && y < n && !vis[x][y] && matrix[x][y] > matrix[i][j])
            {
                vis[x][y] = true;
                ret = max(ret, 1 + dfs(matrix, x, y));
                vis[x][y] = false;
            }
        }

        memo[i][j] = ret;
        return ret;
    }

    // 4
    int longestPalindrome(string s)
    {
        int n = s.size();
        int hash[128] = {0};

        for (char ch : s)
            hash[ch]++;

        int ret = 0;
        for (auto i : hash)
            // if(i%2==0)
            ret += i / 2 * 2;

        return ret < n ? ret + 1 : ret;
    }

    // 5
    int maxProfit(vector<int> &prices)
    {
        int n = prices.size();
        // vector<int> f(n);

        int ret = 0, prev = INT_MAX;
        for (int i = 1; i < n; i++)
        {
            prev = min(prev, prices[i - 1]);
            ret = max(ret, prices[i] - prev);
        }

        return ret;
    }

    // 6
    int findMinArrowShots(vector<vector<int>> &points)
    {
        int n = points.size();
        if (n == 0)
            return 0;

        sort(points.begin(), points.end());

        int ret = 1, right = points[0][1];
        for (int i = 1; i < n; i++)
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

    // 7
    string reorganizeString(string s)
    {
        int n = s.size(), maxCount = 0;
        char maxchar = '/0';
        unordered_map<char, int> hash;

        for (char ch : s)
            if (++hash[ch] > maxCount)
            {
                maxCount = hash[ch];
                maxchar = ch;
            }

        string ret;
        ret.append(n, '.');

        int index = 0;
        for (int i = 0; i < maxCount; i++)
        {
            if (index >= n)
                return "";

            ret[index] = maxchar;
            index += 2;
        }

        hash.erase(maxchar);
        for (auto [a, b] : hash)
            for (int i = 0; i < b; i++)
            {
                if (index >= n)
                    index = 1;

                ret[index] = a;
                index += 2;
            }

        for (char ch : ret)
            if (ch == '.')
                return "";

        return ret;
    }

    // 8
    int jewelleryValue(vector<vector<int>> &frame)
    {
        int m = frame.size(), n = frame[0].size();
        vector<vector<int>> dp(m + 1, vector<int>(n + 1));

        for (int i = 1; i <= m; i++)
            for (int j = 1; j <= n; j++)
            {
                int prev = max(dp[i - 1][j], dp[i][j - 1]);
                dp[i][j] = prev + frame[i - 1][j - 1];
            }

        return dp[m][n];
    }

    // 9
    int change(int amount, vector<int> &coins)
    {
        int n = coins.size();
        vector<vector<double>> dp(n + 1, vector<double>(amount + 1));

        for (int i = 0; i <= n; i++)
            dp[i][0] = 1;

        for (int i = 1; i <= n; i++)
            for (int j = 0; j <= amount; j++)
            {
                dp[i][j] = dp[i - 1][j];
                if (j >= coins[i - 1])
                    dp[i][j] += dp[i][j - coins[i - 1]];
            }

        return dp[n][amount];
    }
};