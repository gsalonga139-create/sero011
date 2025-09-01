#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <map>

using namespace std;

struct TrieNode
{
public:
    TrieNode *children[2];
    bool IsEndOf;
    int freq;
    int count;

    TrieNode()
    {
        freq = 0;
        count = 0;
        IsEndOf = false;
        children[0] = children[1] = nullptr;
    }
};

class Trie
{
private:
    TrieNode *root;
    int digitCount;
    int totalStrings;
    int nodeCount;

public:
    Trie()
    {
        root = new TrieNode();
        digitCount = 0;
        totalStrings = 0;
        nodeCount = 1;
    }
    void Insert(string bin)
    {
        TrieNode *node = root;
        digitCount += bin.size();
        totalStrings++;

        for (char x : bin)
        {
            int idx = x - '0';

            if (node->children[idx] == nullptr)
            {
                TrieNode *newNode = new TrieNode;
                node->children[idx] = newNode;
                nodeCount++;
            }

            node = node->children[idx];
            node->count++;
        }
        node->IsEndOf = true;
        node->freq++;
    }

    void comprefhelper(TrieNode *node, string currPrefix, int &maxPG, string &LongestComPref)
    {
        if (!node)
            return;

        int PG = currPrefix.size() * node->count;

        if (PG > maxPG || (PG == maxPG && currPrefix.size() > LongestComPref.size()))
        {
            maxPG = PG;
            LongestComPref = currPrefix;
        }

        if (node->children[0])
        {
            comprefhelper(node->children[0], currPrefix + "0", maxPG, LongestComPref);
        }

        if (node->children[1])
        {
            comprefhelper(node->children[1], currPrefix + "1", maxPG, LongestComPref);
        }
    }

    string FindCompRef(TrieNode *node)
    {
        int maxPG = 0;
        string LongestComPref = "";
        comprefhelper(node, "", maxPG, LongestComPref);
        return LongestComPref;
    }

    int TotalDigits()
    {

        return digitCount;
    }

    int CountNodes()
    {
        return nodeCount;
    }

    int totalSubStrings(TrieNode *node, const string &compref)
    {
        TrieNode *curr = node;
        for (char c : compref)
        {
            int idx = c - '0';
            if (curr->children[idx] == nullptr)
            {
                return 0;
            }
            curr = curr->children[idx];
        }
        return curr->count;
    }

    TrieNode *getRoot()
    {
        return root;
    }

    void dotGenHelper(TrieNode *node, ofstream &out, string currpath)
    {

        string NodeId, label, childpath, childId, color;
        if (currpath.empty())
        {
            NodeId = "R";
        }
        else
        {
            NodeId = "CL_";
            for (char c : currpath)
            {
                NodeId.push_back(c);
            }
        }

        if (!currpath.empty())
        {
            label = currpath.back();
        }
        else
        {
            label = "Root";
        }

        out << NodeId << " [label=" << label << "];" << endl;

        for (int i = 0; i < 2; i++)
        {
            if (node->children[i])
            {
                childpath = currpath + to_string(i);
                childId = "CL_" + childpath;
                color;
                if (i == 0)
                {
                    color = "brown";
                }
                else
                {
                    color = "wheat";
                }
                out << NodeId << " -> " << childId << " [color=" << color << "];" << endl;

                dotGenHelper(node->children[i], out, childpath);
            }
        }
    }

    void GenDotFile(const string &filename)
    {
        ofstream out(filename);

        out << "digraph Trie {" << endl;
        out << "    node [fontname = \"Arial\"];" << endl;
        dotGenHelper(root, out, "");
        out << "}" << endl;
        out.close();
    }
};

struct TestCases
{
    int TestCase;
    int NumTotalStrings;
    int NumNodes;
    int Numdigits;
    int MaxPrefLength;
    int PrefixGoodness;
    string compref;
};

int main()
{
    int t, NumTotalStrings, NumNodes, Numdigits, MaxPrefLength, PrefixGoodness;
    string CommonPrefix, filename;
    int testCase = 0;
    cin >> t;
    vector<TestCases> results;

    while (testCase < t)
    {
        Trie trie;

        int numBin;
        cin >> numBin;
        testCase++;

        int nb = 0;
        NumTotalStrings = NumNodes = Numdigits = MaxPrefLength = PrefixGoodness = 0;
        filename = "";
        while (nb < numBin)
        {

            string binary;
            getline(cin, binary);

            binary.erase(remove(binary.begin(), binary.end(), '\r'), binary.end());
            if (binary.empty())
            {
                continue;
            }
            trie.Insert(binary);
            nb++;
        }

        CommonPrefix = trie.FindCompRef(trie.getRoot());
        NumTotalStrings = trie.totalSubStrings(trie.getRoot(), CommonPrefix);
        NumNodes = trie.CountNodes();
        Numdigits = trie.TotalDigits();
        MaxPrefLength = CommonPrefix.size();
        PrefixGoodness = MaxPrefLength * NumTotalStrings;

        TestCases res;
        res.compref = CommonPrefix;
        res.TestCase = testCase;
        res.Numdigits = Numdigits;
        res.NumNodes = NumNodes;
        res.MaxPrefLength = MaxPrefLength;
        res.NumTotalStrings = NumTotalStrings;
        res.PrefixGoodness = PrefixGoodness;
        results.push_back(res);

        filename = "testCase" + to_string(res.TestCase) + ".dot";
        trie.GenDotFile(filename);
    }

    for (const auto &res : results)
    {
        cout << "Test Case #" << res.TestCase << ": " << endl;
        cout << "Number of digits in all binary strings: " << res.Numdigits << endl;
        cout << "Number of nodes in Trie: " << res.NumNodes << endl;
        cout << "Max Prefix Length: " << res.MaxPrefLength << endl;
        cout << "Total Substrings: " << res.NumTotalStrings << endl;
        cout << "Prefix Goodness: " << res.PrefixGoodness << endl;
    }

    return 0;
}
