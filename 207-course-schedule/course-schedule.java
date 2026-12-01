import java.util.ArrayList;
import java.util.HashSet;
import java.util.List;
import java.util.Set;

class Solution {
    public boolean canFinish(int numCourses, int[][] prerequisites) {
  
        List<List<Integer>> graph = new ArrayList<>();
        for (int i = 0; i < numCourses; i++) {
            graph.add(new ArrayList<>());
        }
        for (int[] pair : prerequisites) {
            int course = pair[0];
            int prereq = pair[1];
            graph.get(course).add(prereq);
        }

        Set<Integer> visited = new HashSet<>();
        Set<Integer> path = new HashSet<>();

        for (int course = 0; course < numCourses; course++) {
            if (!dfs(course, graph, visited, path)) {
                return false;
            }
        }

        return true;
    }

    private boolean dfs(int course, List<List<Integer>> graph, Set<Integer> visited, Set<Integer> path) {

        if (path.contains(course)) {
            return false;
        }

        if (visited.contains(course)) {
            return true;
        }

        path.add(course);

        for (int prereq : graph.get(course)) {
            if (!dfs(prereq, graph, visited, path)) {
                return false;
            }
        }

        path.remove(course);
        visited.add(course);
        return true;
    }
}