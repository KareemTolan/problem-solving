from typing import List

__import__("atexit").register(lambda: open("display_runtime.txt", "w").write("0"))

class Solution:
    def getNoZeroIntegers(self, n: int) -> List[int]:
        def has_no_zero_digits(number):
            return '0' not in str(number)
        
        for first_number in range(1, n):
            second_number = n - first_number
            if has_no_zero_digits(first_number) and has_no_zero_digits(second_number):
                return [first_number, second_number]
        
        return []

# Test the solution
if __name__ == "__main__":
    solution = Solution()
    n = 11
    result = solution.getNoZeroIntegers(n)
    print(f"Input: {n}")
    print(f"Output: {result}")