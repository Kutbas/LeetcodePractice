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
    // 2
    vector<int> diStringMatch(string s)
    {
        int n = s.size(), left = 0, right = n;
        vector<int> ret;

        for (int i = 0; i <= n; i++)
        {
            if (s[i] == 'I')
                ret.push_back(left++);
            else
                ret.push_back(right--);
        }

        return ret;
    }

    // 3
    string optimalDivision(vector<int> &nums)
    {
        int n = nums.size();
        if (n == 1)
            return to_string(nums[0]);

        if (n == 2)
            return to_string(nums[0]) + '/' + to_string(nums[1]);

        string ret = to_string(nums[0]) + "/(" + to_string(nums[1]);

        for (int i = 2; i < n; i++)
            ret += '/' + to_string(nums[i]);

        ret += ")";

        return ret;
    }

    // 4
    bool canJump(vector<int> &nums)
    {
        int n = nums.size(), i = 0, cur = 0, far = 0;

        for (; i < n; i++)
        {
            if (cur >= n - 1)
                return true;

            far = max(far, i + nums[i]);

            if (i == cur)
                cur = far;
        }

        return false;
    }

    // 5
    int numberOfArithmeticSlices(vector<int> &nums)
    {
        int n = nums.size(), ret = 0, prev = 0;

        for (int i = 2; i < n; i++)
        {
            if (nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2])
            {
                prev += 1;
                ret += prev;
            }
            else
                prev = 0;
        }

        return ret;
    }
};

// 1
int main()
{
    int n, m;
    cin >> n >> m;

    vector<int> arr(n + 1);
    for (int i = 1; i <= n; i++)
        cin >> arr[i];

    vector<long> dp(n + 1);
    for (int i = 1; i <= n; i++)
        dp[i] = dp[i - 1] + arr[i];

    int l, r;
    while (m--)
    {
        cin >> l >> r;
        cout << dp[r] - dp[l - 1] << endl;
    }

    return 0;
}