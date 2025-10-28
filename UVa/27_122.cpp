#include <iostream>
#include <unordered_map>
#include <algorithm>
#include <vector>
#include <string>
using namespace std;
using pii = pair<int, int>;


inline bool comp(const pair<int, string> &path1, const pair<int, string> &path2)
{
    int len1 = path1.second.size(), len2 = path2.second.size();
    
    if (len1 != len2)
    {
        return len1 < len2;
    }

    for (int i = 0; i < len1; ++i)
    {
        if (path1.second[i] != path2.second[i])
        {
            // It's fine if we do this, since 'L' < 'R' in A.S.C.I.I. (76 < 82).
            return path1.second[i] < path2.second[i];
        }
    }
}


void get_cur_path(const string &str, vector<pair<int, string>> &paths,
                  unordered_map<string, bool> &was_given, bool &duplicate_given)
{
    string nr;
    int i;
    for (i = 1; str[i] != ','; ++i)
    {
        nr += str[i];
    }

    string path;
    for (++i; str[i] != ')'; ++i)
    {
        path += str[i];
    }

    if (was_given[path])
    {
        duplicate_given = true;
    }
    was_given[path] = true;
    paths.push_back({stoi(nr), path});
}


int main()
{
    cin.sync_with_stdio(0);

    string str;
    vector<pair<int, string>> paths;
    unordered_map<string, bool> was_given;
    bool duplicate_given = false;
    int nr_paths = 0;
    while (cin >> str)
    {
        // If we reached the end for current testcase.
        // (if str = '()')
        if (str.size() == 2)
        {
            sort(begin(paths), end(paths), comp);

            if (duplicate_given)
            {
                cout << "not complete";
            }
            else
            {
                bool not_compl_specified = false;

                // Check for the 'completely specified' property.
                for (const auto &elem : paths)
                {
                    int len_res_path = elem.second.size(), len_cur_path = 0;
                    string cur_path;

                    while (true)
                    {
                        if (!was_given[cur_path])
                        {
                            not_compl_specified = true;
                            break;
                        }
                        if (len_cur_path == len_res_path)
                        {
                            break;
                        }
                        cur_path += elem.second[len_cur_path++];
                    }
                    if (not_compl_specified)
                    {
                        break;
                    }
                }
                
                if (not_compl_specified)
                {
                    cout << "not complete";
                }
                else
                {
                    for (int i = 0; i < nr_paths - 1; ++i)
                    {
                        cout << paths[i].first << " ";
                    }

                    // Just UVA things...
                    cout << paths[nr_paths - 1].first;
                }
            }
            cout << "\n";

            paths.clear();
            was_given.clear();
            duplicate_given = false;
            nr_paths = 0;
        }
        else
        {
            get_cur_path(str, paths, was_given, duplicate_given);
            ++nr_paths;
        }
    }
}

// Note: it doesn't matter if the duplicate node is given a different value than before,
// or anything like that.
