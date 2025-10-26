#include <fstream>
#include <vector>
#include <algorithm>
#include <string>
#include <queue>
#include <unordered_map>
using namespace std;
vector<string> words;
unordered_map<string, vector<string>> adj;
unordered_map<string, bool> exists;
unordered_map<string, short> pos, in_degree;
vector<string> top_sorted_words;


struct comp
{
    inline bool operator()(const string &a, const string &b)
    {
        return pos[a] > pos[b];
    }
};
priority_queue<string, vector<string>, comp> in0_words;


void get_word(string &cur_word, short &cur_index, const short &cur_def_len, const string &cur_def)
{
    // Resetting (yes, here, and not elsewhere... hopefully
    // it's not too weird / hard-to-grasp or anything).
    cur_word = "";
    
    while (cur_index < cur_def_len && cur_def[cur_index] != ' ')
    {
        cur_word += cur_def[cur_index++];
    }

    ++cur_index;
}


void Kahn()
{
Enqueue:
    for (const string &word : words)
    {
        if (in_degree[word] == 0)
        {
            in0_words.emplace(word);
        }
    }
    
    while (!in0_words.empty())
    {
    Dequeue:
        const string cur_word = in0_words.top();
        top_sorted_words.emplace_back(cur_word);
        in0_words.pop();

        for (const string &adj_word : adj[cur_word])
        {
            if (--in_degree[adj_word] == 0)
            {
                in0_words.emplace(adj_word);
            }
        }
    }
}


int main()
{
    ifstream fin("dictionar.in");
    
    short N = 0, cur_index = 0;
    string first_line;
    getline(fin, first_line);
    short first_line_len = first_line.size();

    // Read first line.
    while (cur_index < first_line_len)
    {
        string cur_word;
        get_word(cur_word, cur_index, first_line_len, first_line);

        words.emplace_back(cur_word);
        exists[cur_word] = 1;
        pos[cur_word] = N++;
    }

    // Read dictionary definitions.
    for (short i = 0; i < N; ++i)
    {
        string cur_definition;
        getline(fin, cur_definition);
        short cur_index = 0, cur_def_len = cur_definition.size();
        string cur_word;

        while (cur_index < cur_def_len)
        {
            get_word(cur_word, cur_index, cur_def_len, cur_definition);

            if (cur_word != words[i] && exists[cur_word])
            {
                adj[cur_word].emplace_back(words[i]);
                ++in_degree[words[i]];

                // If we have, like, an edge from x to y, but also an edge from y to x, then, well,
                // the graph is not a D.A.G. (and I guess it would also have the cycle x y x), so
                // there is no topological sorting and a solution doesn't exist.
                if (find(begin(adj[words[i]]), end(adj[words[i]]), cur_word) != end(adj[words[i]]))
                {
                    ofstream fout("dictionar.out");
                    fout << "IMPOSIBIL";
                    return 0;
                }
            }
        }
    }

    Kahn();

    ofstream fout("dictionar.out");

    for (const string &top_sorted_word : top_sorted_words)
    {
        fout << top_sorted_word << " ";
    }
}


// Note: maybe you don't even need to do kahn's algorithm and you actually just
// traverse the DAG in the order the words were given by default, though I'm
// not too sure abut that....


// ID: #3535.
