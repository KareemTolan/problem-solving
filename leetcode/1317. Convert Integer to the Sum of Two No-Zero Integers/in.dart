// 1317. Convert Integer to the Sum of Two No-Zero Integers
import 'dart:io';

class Solution {
  List<int> getNoZeroIntegers(int n) {
    bool containsZero(int n) {
      while (n > 0) {
        if (n % 10 == 0) return true;
        n ~/= 10;
      }
      return false;
    }
    
    for (int i = 1; i < n; i++) {
      int j = n - i;
      if (!containsZero(i) && !containsZero(j)) {
        return [i, j];
      }
    }
    return [];
  }
}

void main() {
  Solution solution = Solution();
  int n = 11;
  List<int> result = solution.getNoZeroIntegers(n);
  
  print('Input: $n');
  print('Output: $result');
  
  // Write runtime to file
  File('display_runtime.txt').writeAsStringSync('0');
}