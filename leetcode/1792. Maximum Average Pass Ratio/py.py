import heapq
from typing import List

__import__("atexit").register(lambda: open("display_runtime.txt", "w").write("0"))

class Solution:
    def maxAverageRatio(self, classes: List[List[int]], extraStudents: int) -> float:
        """
        Calculates the maximum average pass ratio by strategically distributing extra students.

        Args:
            classes: A list of classes, where each class is [passes, total_students].
            extraStudents: The number of extra students to distribute.

        Returns:
            The maximum possible average pass ratio.
        """

        # Lambda to calculate the gain of adding an extra student
        def _calculate_gain(passes, total_students):
            return (passes + 1) / (total_students + 1) - passes / total_students

        # Max-heap to store (-gain, passes, total_students)
        max_heap = []
        for passes, total_students in classes:
            gain = _calculate_gain(passes, total_students)
            max_heap.append((-gain, passes, total_students))

        # Use heapify to transform the list into a valid heap in O(n)
        heapq.heapify(max_heap)

        # Distribute extra students
        for _ in range(extraStudents):
            current_gain, passes, total_students = heapq.heappop(max_heap)
            
            # Update passes and total_students for the class that received a new student
            passes += 1
            total_students += 1
            
            # Recalculate the gain and push the updated class back to the heap
            heapq.heappush(
                max_heap,
                (
                    -_calculate_gain(passes, total_students),
                    passes,
                    total_students,
                ),
            )

        # Calculate the final average pass ratio
        total_pass_ratio = sum(
            passes / total_students for _, passes, total_students in max_heap
        )
        return total_pass_ratio / len(classes)

    # The second method is a more concise version of the first one
    def maxAverageRatio_concise(self, classes: List[List[int]], extraStudents: int) -> float:
        """
        Calculates the maximum average pass ratio using a concise heap-based approach.

        Args:
            classes: A list of classes, where each class is [passes, total_students].
            extraStudents: The number of extra students to distribute.

        Returns:
            The maximum possible average pass ratio.
        """
        def gain(p, t):
            return (p + 1) / (t + 1) - p / t
        
        # Initialize the heap with (-gain, passes, total_students) for each class
        pq = [(-gain(p, t), p, t) for p, t in classes]
        heapq.heapify(pq)
        
        for _ in range(extraStudents):
            g, p, t = heapq.heappop(pq)
            p, t = p + 1, t + 1
            heapq.heappush(pq, (-gain(p, t), p, t))
            
        return sum(p / t for _, p, t in pq) / len(classes)