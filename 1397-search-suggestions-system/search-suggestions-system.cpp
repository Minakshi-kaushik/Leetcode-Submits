class Solution {
public:

    struct Node{
        Node * links[26];
        vector<string> suggestions;

        Node(){
            for(int i = 0; i < 26; i++){
                links[i] = nullptr;
            }
        }
    };

    Node* root;
    Solution(){
        root = new Node;

    }
    void insert(string word){
        Node* node = root;
        for(char ch: word){
            int idx = ch-'a';
            if(node->links[idx] == nullptr){
                node->links[idx] = new Node();
            }

            node = node->links[idx];

            if(node->suggestions.size() < 3){
                node->suggestions.push_back(word);
            }
        }
    }
    vector<vector<string>> suggestedProducts(vector<string>& products, string searchWord) {
        sort(products.begin(), products.end());
        root = new Node();

        for(string word : products){
            insert(word);
        }

        vector<vector<string>> ans;

        Node* node = root;

        for(char ch : searchWord){
            int idx = ch - 'a';

            if(node != nullptr){
                node= node->links[idx];
            }

            if(node == nullptr){
                ans.push_back({});
            }else{
                ans.push_back(node->suggestions);
            }
        }
        return ans;
    }
};