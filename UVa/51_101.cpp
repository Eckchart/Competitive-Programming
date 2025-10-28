#include <iostream>
#include <vector>
#include <stack>
#include <string>
#include <sstream>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


void reverse_stack(stack<int> &given_stack)
{
    stack<int> temp;
    while (!given_stack.empty())
    {
        temp.emplace(given_stack.top());
        given_stack.pop();
    }

    swap(temp, given_stack);
}


int main()
{
    cin.sync_with_stdio(0);

    int n;
    cin >> n;
    cin.ignore();
    vector<int> stack_of(n);
    vector<stack<int>> stacks(n);
    for (int cur_block = 0; cur_block < n; ++cur_block)
    {
        stack_of[cur_block] = cur_block;
        stacks[cur_block].emplace(cur_block);
    }

    string cur_line;
    while (getline(cin, cur_line))
    {
        if (cur_line == "quit")
        {
            break;
        }

        istringstream cur_comm(cur_line);
        string cur_str;
        cur_comm >> cur_str;

        if (cur_str == "move")
        {
            cur_comm >> cur_str;
            int a = stoi(cur_str);
            cur_comm >> cur_str;

            if (cur_str == "onto")
            {
                cur_comm >> cur_str;
                int b = stoi(cur_str);
                if (a == b || stack_of[a] == stack_of[b])
                {
                    continue;
                }

                // Move blocks on top of 'a' to initial position.
                while (!stacks[stack_of[a]].empty() && stacks[stack_of[a]].top() != a)
                {
                    int cur_block = stacks[stack_of[a]].top();
                    stacks[cur_block].emplace(cur_block);
                    stack_of[cur_block] = cur_block;
                    stacks[stack_of[a]].pop();
                }
                // Move blocks on top of 'b' to initial position.
                while (!stacks[stack_of[b]].empty() && stacks[stack_of[b]].top() != b)
                {
                    int cur_block = stacks[stack_of[b]].top();
                    stacks[cur_block].emplace(cur_block);
                    stack_of[cur_block] = cur_block;
                    stacks[stack_of[b]].pop();
                }

                stacks[stack_of[b]].emplace(a);
                stacks[stack_of[a]].pop();
                stack_of[a] = stack_of[b];
            }
            else  // cur_str = "over"
            {
                cur_comm >> cur_str;
                int b = stoi(cur_str);
                if (a == b || stack_of[a] == stack_of[b])
                {
                    continue;
                }

                // Move blocks on top of 'a' to initial position.
                while (!stacks[stack_of[a]].empty() && stacks[stack_of[a]].top() != a)
                {
                    int cur_block = stacks[stack_of[a]].top();
                    stacks[cur_block].emplace(cur_block);
                    stack_of[cur_block] = cur_block;
                    stacks[stack_of[a]].pop();
                }

                stacks[stack_of[b]].emplace(a);
                stacks[stack_of[a]].pop();
                stack_of[a] = stack_of[b];
            }
        }
        else  // cur_str = "pile"
        {
            cur_comm >> cur_str;
            int a = stoi(cur_str);
            cur_comm >> cur_str;

            if (cur_str == "onto")
            {
                cur_comm >> cur_str;
                int b = stoi(cur_str);
                if (a == b || stack_of[a] == stack_of[b])
                {
                    continue;
                }

                // Move blocks on top of 'b' to initial position.
                while (!stacks[stack_of[b]].empty() && stacks[stack_of[b]].top() != b)
                {
                    int cur_block = stacks[stack_of[b]].top();
                    stacks[cur_block].emplace(cur_block);
                    stack_of[cur_block] = cur_block;
                    stacks[stack_of[b]].pop();
                }
                
                stack<int> temp;
                while (!stacks[stack_of[a]].empty() && stacks[stack_of[a]].top() != a)
                {
                    int cur_block = stacks[stack_of[a]].top();
                    temp.emplace(cur_block);
                    stack_of[cur_block] = stack_of[b];
                    stacks[stack_of[a]].pop();
                }
                temp.emplace(a);
                stacks[stack_of[a]].pop();
                stack_of[a] = stack_of[b];

                // Move blocks which were on top of (and including) 'a' on top of 'b'
                // (while *retaining* the order they had when they were on top of 'a').
                while (!temp.empty())
                {
                    stacks[stack_of[b]].emplace(temp.top());
                    temp.pop();
                }
            }
            else  // cur_str = "over"
            {
                cur_comm >> cur_str;
                int b = stoi(cur_str);
                if (a == b || stack_of[a] == stack_of[b])
                {
                    continue;
                }

                stack<int> temp;
                while (!stacks[stack_of[a]].empty() && stacks[stack_of[a]].top() != a)
                {
                    int cur_block = stacks[stack_of[a]].top();
                    temp.emplace(cur_block);
                    stack_of[cur_block] = stack_of[b];
                    stacks[stack_of[a]].pop();
                }
                temp.emplace(a);
                stacks[stack_of[a]].pop();
                stack_of[a] = stack_of[b];

                // Move blocks which were on top of (and including) 'a' on top of 'b'
                // (while *retaining* the order they had when they were on top of 'a').
                while (!temp.empty())
                {
                    stacks[stack_of[b]].emplace(temp.top());
                    temp.pop();
                }
            }
        }
    }

    for (int i = 0; i < n; ++i)
    {
        cout << i << ":";
        if (!stacks[i].empty())
        {
            cout << " ";
        }
        else
        {
            cout << "\n";
            continue;
        }

        string cur_block_stack;
        reverse_stack(stacks[i]);
        while (!stacks[i].empty())
        {
            cur_block_stack += to_string(stacks[i].top()) + " ";
            stacks[i].pop();
        }

        cur_block_stack.back() = '\n';
        cout << cur_block_stack;
    }
}
