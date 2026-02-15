#include <iostream>
#include <cstring>
using namespace std;

class Node {
public:
    char emp[50];
    Node* next;

    Node(const char* e) {
        strcpy(emp, e);
        next = NULL;
    }
};

class Adjust {
public:
    char manager[50];
    Node* head;

    Adjust() {
        manager[0] = '\0';
        head = NULL;
    }
};

Adjust graph[100];
int gcount = 0;

int findmanager(const char* m) {
    for (int i = 0; i < gcount; i++) {
        if (strcmp(graph[i].manager, m) == 0)
            return i;
    }
    return -1;
}

void addRelation(const char* manager, const char* emp) {
    if (strcmp(manager, emp) == 0)
        return;

    int idx = findmanager(manager);

    if (idx == -1) {
        strcpy(graph[gcount].manager, manager);
        graph[gcount].head = NULL;
        idx = gcount;
        gcount++;
    }

    Node* newnode = new Node(emp);
    newnode->next = graph[idx].head;
    graph[idx].head = newnode;

    if (findmanager(emp) == -1) {
        strcpy(graph[gcount].manager, emp);
        graph[gcount].head = NULL;
        gcount++;
    }
}

int visitedCount;
char visited[100][50];

bool alreadyVisited(const char* x) {
    for (int i = 0; i < visitedCount; i++)
        if (strcmp(visited[i], x) == 0)
            return true;
    return false;
}

int countUnderDFS(const char* m) {
    if (alreadyVisited(m))
        return 0;

    strcpy(visited[visitedCount++], m);

    int idx = findmanager(m);
    if (idx == -1)
        return 0;

    int c = 0;
    Node* curr = graph[idx].head;

    while (curr) {
        if (!alreadyVisited(curr->emp)) {
            c += 1;
            c += countUnderDFS(curr->emp);
        }
        curr = curr->next;
    }
    return c;
}

int countUnder(const char* m) {
    visitedCount = 0;
    return countUnderDFS(m);
}

class Result {
public:
    char name[50];
    int count;
};

Result ans[100];
int acount = 0;

void sortResults() {
    for (int i = 0; i < acount - 1; i++) {
        for (int j = i + 1; j < acount; j++) {
            if (ans[i].count < ans[j].count) {
                Result t = ans[i];
                ans[i] = ans[j];
                ans[j] = t;
            }
        }
    }
}

void cleanup() {
    for (int i = 0; i < gcount; i++) {
        Node* curr = graph[i].head;
        while (curr) {
            Node* temp = curr;
            curr = curr->next;
            delete temp;
        }
        graph[i].head = NULL;
    }
}

int main() {
    char arr[8][2][50] = {
        {"C","A"},
        {"D","E"},
        {"E","F"},
        {"F","F"}, 
        {"F","F"},
        {"G","C"},
        {"H","E"},
        {"B","A"}
    };

    for (int i = 0; i < 8; i++)
        addRelation(arr[i][1], arr[i][0]);

    for (int i = 0; i < gcount; i++) {
        strcpy(ans[acount].name, graph[i].manager);
        ans[acount].count = countUnder(graph[i].manager);
        acount++;
    }

    sortResults();

    for (int i = 0; i < acount; i++)
        cout << ans[i].name << " : " << ans[i].count << endl;

    cleanup();
    return 0;
}
