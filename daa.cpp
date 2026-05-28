#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>

using namespace std;

// Structure to store topic details
struct Topic {

    int id;
    string name;
    int timeRequired;
    int priority;

    vector<int> prerequisites;
};

// Global containers
vector<Topic> syllabus;

unordered_map<int, vector<int>> graph;
unordered_map<int, int> indegree;

unordered_map<int, Topic> topicData;

unordered_set<int> completedTopics;


// ---------------- LOAD SAMPLE TOPICS ----------------
void loadSampleTopics() {

    syllabus = {

        {1, "Arrays", 2, 5, {}},

        {2, "Sorting", 3, 6, {1}},

        {3, "Binary Search", 2, 7, {1}},

        {4, "Graphs", 4, 9, {2,3}},

        {5, "Dynamic Programming", 5, 10, {4}}
    };
}


// ---------------- BUILD GRAPH ----------------
void buildGraph() {

    graph.clear();
    indegree.clear();
    topicData.clear();

    // Initialize maps
    for(auto &topic : syllabus) {

        indegree[topic.id] = 0;

        topicData[topic.id] = topic;
    }

    // Create graph edges
    for(auto &topic : syllabus) {

        for(int prerequisite : topic.prerequisites) {

            graph[prerequisite].push_back(topic.id);

            indegree[topic.id]++;
        }
    }
}


// ---------------- ADD NEW TOPIC ----------------
void addTopic() {

    Topic topic;

    cout << "Enter Topic ID: ";
    cin >> topic.id;

    // Check duplicate ID
    if(topicData.count(topic.id)) {

        cout << "Topic ID already exists!\n";
        return;
    }

    cout << "Enter Topic Name: ";
    cin >> topic.name;

    cout << "Enter Time Required (hours): ";
    cin >> topic.timeRequired;

    cout << "Enter Priority Weight: ";
    cin >> topic.priority;

    int numberOfPrerequisites;

    cout << "Enter Number of Prerequisites: ";
    cin >> numberOfPrerequisites;

    cout << "Enter Prerequisite IDs:\n";

    for(int i = 0; i < numberOfPrerequisites; i++) {

        int prerequisiteID;

        cin >> prerequisiteID;

        topic.prerequisites.push_back(prerequisiteID);
    }

    syllabus.push_back(topic);

    buildGraph();

    cout << "Topic Added Successfully!\n";
}


// ---------------- DISPLAY ALL TOPICS ----------------
void showAllTopics() {

    cout << "\n===== ALL TOPICS =====\n";

    for(auto &topic : syllabus) {

        cout << "ID: " << topic.id
             << " | Name: " << topic.name
             << " | Time: " << topic.timeRequired << " hrs"
             << " | Priority: " << topic.priority
             << "\n";
    }
}


// ---------------- TOPOLOGICAL SORT ----------------
vector<int> generateStudyOrder() {

    unordered_map<int, int> tempIndegree = indegree;

    queue<int> q;

    vector<int> order;

    // Push nodes with indegree 0
    for(auto &entry : tempIndegree) {

        if(entry.second == 0)
            q.push(entry.first);
    }

    // BFS Traversal
    while(!q.empty()) {

        int current = q.front();

        q.pop();

        order.push_back(current);

        for(int neighbor : graph[current]) {

            tempIndegree[neighbor]--;

            if(tempIndegree[neighbor] == 0)
                q.push(neighbor);
        }
    }

    // Cycle detection
    if(order.size() != syllabus.size()) {

        cout << "\nCycle Detected in Prerequisites!\n";

        return {};
    }

    return order;
}


// ---------------- SHOW STUDY ORDER ----------------
void showStudyOrder() {

    vector<int> order = generateStudyOrder();

    if(order.empty())
        return;

    cout << "\n===== STUDY ORDER =====\n";

    for(int id : order) {

        cout << topicData[id].name << " -> ";
    }

    cout << "END\n";
}


// ---------------- SELECT OPTIMAL TOPICS ----------------
void selectTopics() {

    int availableHours;

    cout << "Enter Available Study Hours: ";

    cin >> availableHours;

    vector<int> order = generateStudyOrder();

    if(order.empty())
        return;

    vector<Topic> availableTopics;

    // Ignore completed topics
    for(int id : order) {

        if(!completedTopics.count(id)) {

            availableTopics.push_back(topicData[id]);
        }
    }

    int n = availableTopics.size();

    // Dynamic Programming Array
    vector<int> dp(availableHours + 1, 0);

    vector<vector<bool>> selected(
        n,
        vector<bool>(availableHours + 1, false)
    );

    // 0/1 Knapsack DP
    for(int i = 0; i < n; i++) {

        for(int time = availableHours;
            time >= availableTopics[i].timeRequired;
            time--) {

            int newValue =
                dp[time - availableTopics[i].timeRequired]
                + availableTopics[i].priority;

            if(newValue > dp[time]) {

                dp[time] = newValue;

                selected[i][time] = true;
            }
        }
    }

    // Backtracking selected topics
    vector<string> chosenTopics;

    int time = availableHours;

    for(int i = n - 1; i >= 0; i--) {

        if(selected[i][time]) {

            chosenTopics.push_back(
                availableTopics[i].name
            );

            time -= availableTopics[i].timeRequired;
        }
    }

    reverse(chosenTopics.begin(),
            chosenTopics.end());

    cout << "\n===== OPTIMAL TOPICS =====\n";

    for(string topicName : chosenTopics) {

        cout << topicName << "\n";
    }

    cout << "Maximum Priority Score: "
         << dp[availableHours]
         << "\n";
}


// ---------------- MARK TOPIC COMPLETED ----------------
void markCompleted() {

    int topicID;

    cout << "Enter Completed Topic ID: ";

    cin >> topicID;

    if(!topicData.count(topicID)) {

        cout << "Invalid Topic ID\n";

        return;
    }

    completedTopics.insert(topicID);

    cout << "Topic Marked Completed!\n";
}


// ---------------- SHOW COMPLETED TOPICS ----------------
void showProgress() {

    cout << "\n===== COMPLETED TOPICS =====\n";

    if(completedTopics.empty()) {

        cout << "No Topics Completed Yet.\n";

        return;
    }

    for(int id : completedTopics) {

        cout << topicData[id].name << "\n";
    }
}


// ---------------- MAIN FUNCTION ----------------
int main() {

    loadSampleTopics();

    buildGraph();

    int choice;

    while(true) {

        cout << "\n===== SMART STUDY PLANNER =====\n";

        cout << "1. Add Topic\n";

        cout << "2. Show All Topics\n";

        cout << "3. Generate Study Order\n";

        cout << "4. Select Topics\n";

        cout << "5. Mark Topic Completed\n";

        cout << "6. Show Progress\n";

        cout << "7. Exit\n";

        cout << "Enter Your Choice: ";

        cin >> choice;

        switch(choice) {

            case 1:
                addTopic();
                break;

            case 2:
                showAllTopics();
                break;

            case 3:
                showStudyOrder();
                break;

            case 4:
                selectTopics();
                break;

            case 5:
                markCompleted();
                break;

            case 6:
                showProgress();
                break;

            case 7:
                return 0;

            default:
                cout << "Invalid Choice!\n";
        }
    }
}