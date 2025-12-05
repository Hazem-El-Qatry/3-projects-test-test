#include <iostream>
#include <vector>
#include <string>
#include <limits> 

using namespace std;

// Structure to represent a single task
struct Task {
    string description;
    bool isCompleted;

    Task(string desc) : description(desc), isCompleted(false) {}
};

// Function to display the menu
void printMenu() {
    cout << "\n--- To-Do List Menu ---\n";
    cout << "1. Add Task\n";
    cout << "2. View Tasks\n";
    cout << "3. Mark Task as Complete\n";
    cout << "4. Remove Task\n";
    cout << "5. Exit\n";
    cout << "Enter your choice: ";
}

// Function to view all tasks
void viewTasks(const vector<Task>& tasks) {
    cout << "\n--- Your Tasks ---\n";
    if (tasks.empty()) {
        cout << "No tasks in the list.\n";
        return;
    }

    for (size_t i = 0; i < tasks.size(); ++i) {
        cout << i + 1 << ". [" 
             << (tasks[i].isCompleted ? "X" : " ") // Show X if completed, space if not
             << "] " << tasks[i].description << endl;
    }
}

int main() {
    vector<Task> todoList;
    int choice;

    while (true) {
        printMenu();
        
        // Input validation to ensure an integer is entered
        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number.\n";
            cin.clear(); // Clear error flags
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard bad input
            continue;
        }

        // Clear the newline character left in the buffer by cin >> choice
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 1) {
            cout << "Enter task description: ";
            string desc;
            getline(cin, desc); // Use getline to allow spaces in task names
            if (!desc.empty()) {
                todoList.push_back(Task(desc));
                cout << "Task added successfully!\n";
            } else {
                cout << "Task description cannot be empty.\n";
            }
        } 
        else if (choice == 2) {
            viewTasks(todoList);
        } 
        else if (choice == 3) {
            viewTasks(todoList);
            if (!todoList.empty()) {
                cout << "Enter the number of the task to mark as complete: ";
                int taskNum;
                if (cin >> taskNum && taskNum > 0 && taskNum <= static_cast<int>(todoList.size())) {
                    todoList[taskNum - 1].isCompleted = true;
                    cout << "Task marked as complete!\n";
                } else {
                    cout << "Invalid task number.\n";
                }
                cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clean buffer
            }
        } 
        else if (choice == 4) {
            viewTasks(todoList);
            if (!todoList.empty()) {
                cout << "Enter the number of the task to remove: ";
                int taskNum;
                if (cin >> taskNum && taskNum > 0 && taskNum <= static_cast<int>(todoList.size())) {
                    // Erase the element at index taskNum - 1
                    todoList.erase(todoList.begin() + taskNum - 1);
                    cout << "Task removed successfully!\n";
                } else {
                    cout << "Invalid task number.\n";
                }
                cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clean buffer
            }
        } 
        else if (choice == 5) {
            cout << "Goodbye!\n";
            break;
        } 
        else {
            cout << "Invalid choice. Please try again.\n";
        }
    }

    return 0;
}