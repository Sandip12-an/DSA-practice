/** 
 * Forward declaration of guess API.
 * @param  num   your guess
 * @return 	     -1 if num is higher than the picked number
 *			      1 if num is lower than the picked number
 *               otherwise return 0
 * int guess(int num);
 */

class Solution {
public:
    int guessNumber(int n) {
        int left = 1;
        int right = n;
        
        while (left <= right) {
            // Find the middle number safely to avoid integer overflow
            int mid = left + (right - left) / 2;
            
            int res = guess(mid);
            
            if (res == 0) {
                return mid; // Found the secret number!
            }
            else if (res == -1) {
                // Your guess was too high, focus on the lower half
                right = mid - 1;
            }
            else {
                // Your guess was too low, focus on the higher half
                left = mid + 1;
            }
        }
        
        return -1; // Standard fallback, though the game guarantees an answer
    }
};
