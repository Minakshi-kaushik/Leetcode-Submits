class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();

        vector<int> freeCount(n,0);

        for(int i = 0; i < n; i++){
            for(int j = 0; j < n; j++){
                if(j != i && items[j][0] % items[i][0] == 0){
                    freeCount[i]++;
                }
            }
        }
        int minPrice = INT_MAX;

        for(int i = 0; i < n; i++ ){
            minPrice = min(minPrice, items[i][1]);
        }

        vector<int> dp(budget+1, -1);
        dp[0] = 0;

        for(int i = 0; i < n; i++){
            int price = items[i][1];
            int gain = 1+ freeCount[i];

            for(int c = budget; c >= price; c--){
                if(dp[c-price] != -1){
                    dp[c] = max(
                        dp[c],
                        dp[c-price] + gain
                    );
                }
            }
        }

        int answer = 0;

        for(int c = 0; c <= budget; c++){
            if(dp[c] == -1){
                continue;
            }

            int remaining = budget - c;
            int extraCopies = remaining/minPrice;
            answer = max(
                answer,
                dp[c] + extraCopies
            );
        }
        return answer;
    }
};