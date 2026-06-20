class Solution {
public:
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        unordered_set<string> words(wordList.begin(), wordList.end());

        if (!words.count(endWord))
            return 0;

        unordered_map<string, vector<string>> patterns;

        for (const string& word : wordList) {
            for (int i = 0; i < word.size(); i++) {
                string pattern = word;
                pattern[i] = '*';
                patterns[pattern].push_back(word);
            }
        }

        queue<pair<string, int>> q;
        q.push({beginWord, 1});

        unordered_set<string> visited;
        visited.insert(beginWord);

        while (!q.empty()) {
            auto [word, level] = q.front();
            q.pop();

            if (word == endWord)
                return level;

            for (int i = 0; i < word.size(); i++) {
                string pattern = word;
                pattern[i] = '*';

                for (const string& nextWord : patterns[pattern]) {
                    if (!visited.count(nextWord)) {
                        visited.insert(nextWord);
                        q.push({nextWord, level + 1});
                    }
                }

                // Prevent revisiting the same pattern
                patterns[pattern].clear();
            }
        }

        return 0;
    }
};