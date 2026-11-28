class Solution {
public:
    int maxProfit(vector<int>& prices, int fee) {
        int buy = 0;
        int hold = -prices[0];

        for(int i = 1; i < prices.size(); i++){
            int prevBuy = buy;
            int prevHold = hold;

            buy = max( prevBuy, prevHold+prices[i]-fee);

            hold = max(prevHold, prevBuy - prices[i]);
        }
        return buy;
    }
};