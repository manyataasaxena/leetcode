#include <string>

using namespace std;

class WordDictionary {
private:
    struct TrieNode {
        TrieNode* children[26] = {};
        bool isEnd = false;
    };

    TrieNode* root;

    bool dfsSearch(const string& word, int index, TrieNode* node) {
        if (!node) return false;
        if (index == word.length()) return node->isEnd;

        char c = word[index];
        if (c == '.') {
            for (int i = 0; i < 26; ++i) {
                if (node->children[i] && dfsSearch(word, index + 1, node->children[i])) {
                    return true;
                }
            }
            return false;
        } else {
            return dfsSearch(word, index + 1, node->children[c - 'a']);
        }
    }

public:
    WordDictionary() {
        root = new TrieNode();
    }

    void addWord(string word) {
        TrieNode* curr = root;
        for (char c : word) {
            int idx = c - 'a';
            if (!curr->children[idx]) {
                curr->children[idx] = new TrieNode();
            }
            curr = curr->children[idx];
        }
        curr->isEnd = true;
    }

    bool search(string word) {
        return dfsSearch(word, 0, root);
    }
};