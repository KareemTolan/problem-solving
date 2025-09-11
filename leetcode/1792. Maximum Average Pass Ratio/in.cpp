// 1792. Maximum Average Pass Ratio
/*
Runtime 174ms
Beats 95.65%
*/
import 'dart:typed_data';

class Solution {
  double maxAverageRatio(List<List<int>> classes, int extraStudents) {
    int n = classes.length;
    
    var passArray = Int32List(n);
    var totalArray = Int32List(n);
    var gainArray = Float64List(n);
    var heapArray = Int32List(n);
    
    // Initialize the arrays
    for (int i = 0; i < n; i++) {
      int p = classes[i][0];
      int t = classes[i][1];
      passArray[i] = p;
      totalArray[i] = t;
      gainArray[i] = (passArray[i] + 1) / (totalArray[i] + 1) - passArray[i] / totalArray[i]; // Correct gain formula
      heapArray[i] = i;
    }
    
    // Build the max-heap
    _buildMaxHeap(heapArray, gainArray, n);
    
    // Distribute the extra students
    int remaining = extraStudents;
    while (remaining > 0) {
      int maxIdx = heapArray[0]; // Class with the highest gain
      
      // Add a student to the class with the highest gain
      passArray[maxIdx]++;
      totalArray[maxIdx]++;
      double newT = totalArray[maxIdx].toDouble();
      gainArray[maxIdx] = (passArray[maxIdx] + 1) / (newT + 1) - passArray[maxIdx] / newT; // Update the gain
      
      // Rebuild the max-heap to maintain heap property
      _maxHeapify(heapArray, gainArray, 0, n);
      remaining--;
    }
    
    // Calculate the final average ratio
    double result = 0.0;
    for (int i = 0; i < n; i++) {
      result += passArray[i] / totalArray[i].toDouble();
    }
    
    return result / n;
  }
  
  void _buildMaxHeap(Int32List heap, Float64List gain, int size) {
    // Build the max-heap (heapify all non-leaf nodes)
    for (int i = (size >> 1) - 1; i >= 0; i--) {
      _maxHeapify(heap, gain, i, size);
    }
  }
  
  void _maxHeapify(Int32List heap, Float64List gain, int i, int size) {
    while (true) {
      int left = (i << 1) + 1; // Left child index
      int right = left + 1; // Right child index
      int largest = i; // Assume the largest is the current node
      
      // Check if the left child is larger
      if (left < size && gain[heap[left]] > gain[heap[largest]]) {
        largest = left;
      }
      
      // Check if the right child is larger
      if (right < size && gain[heap[right]] > gain[heap[largest]]) {
        largest = right;
      }
      
      // If the largest is the current node, stop
      if (largest == i) break;
      
      // Swap heap elements
      int temp = heap[i];
      heap[i] = heap[largest];
      heap[largest] = temp;
      
      // Move down the tree
      i = largest;
    }
  }
}
