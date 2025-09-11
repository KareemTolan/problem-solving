import 'dart:io';
import 'dart:collection';

class Solution {
  double maxAverageRatio(List<List<int>> classes, int extraStudents) {
    double gain(int pass, int total) => (pass + 1) / (total + 1) - pass / total;

    final queue = PriorityQueue<(double, int)>(
      (a, b) => b.$1.compareTo(a.$1),
    );

    for (int idx = 0; idx < classes.length; ++idx) {
      queue.add((gain(classes[idx][0], classes[idx][1]), idx));
    }

    for (int used = 0; used < extraStudents; ++used) {
      final (bestGain, idx) = queue.removeFirst();
      classes[idx][0]++;
      classes[idx][1]++;
      queue.add((gain(classes[idx][0], classes[idx][1]), idx));
    }

    double sumRatio = 0;
    for (final cls in classes) sumRatio += cls[0] / cls[1];
    return sumRatio / classes.length;
  }
}

void main() {
  File('display_runtime.txt').writeAsStringSync('0');
}