#include <bits/stdc++.h>
using namespace std;

class Task
{
private:
    int taskId;
    string title;
    string description;
    string deadline;
    string priority;
    bool isCompleted;

public:
    Task(int taskId, string title, string description, string deadline, string priority);
    void edittask(string title, string description, string deadline, string priority);
    virtual void displaytask();
    void markComplete();
    int getId();
    string getTitle();
    virtual ~Task() {};
};

Task::Task(int taskId, string title, string description, string deadline, string priority)
{
    this->taskId = taskId;
    this->title = title;
    this->description = description;
    this->deadline = deadline;
    this->priority = priority;
    this->isCompleted = false;
}
void Task::edittask(string title, string description, string deadline, string priority)
{
    this->title = title;
    this->description = description;
    this->deadline = deadline;
    this->priority = priority;
}
void Task::displaytask()
{
    cout << "\n----------------------------\n";
    cout << "ID of Task is = " << taskId << "\n";
    cout << "Title of Task is = " << title << "\n";
    cout << "Description of Task is = " << description << "\n";
    cout << "Deadline of Task is = " << deadline << "\n";
    cout << "Priority of Task is = " << priority << "\n";
    cout << "Status of your Task is = " << (isCompleted ? "Completed, Good job!" : "Not Completed") << "\n";
    cout << "\n----------------------------\n";
}

void Task::markComplete()
{
    isCompleted = true;
}
int Task::getId()
{
    return taskId;
}
string Task::getTitle()
{
    return title;
}
class TaskManager
{
    vector<Task *> tasks;
    int taskCounter = 0;

public:
    void addTask(int taskId, string title, string description, string deadline, string priority);
    void displayAllTask();
    void deleteTask(int taskId);
    void markTaskComplete(int taskId);
    void updateTask(int taskId, string title, string description, string deadline, string priority);
    void searchTaskbyId(int taskId);
    void searchTaskbyTitle(string title);
    ~TaskManager()
    {
        for (auto task : tasks)
        {
            delete task;
        }
    };
};
void TaskManager::addTask(int taskId, string title, string description, string deadline, string priority)
{
    for (auto task : tasks)
    {
        if (task->getId() == taskId)
        {
            cout << "Task with this ID already exists!\n";
            return;
        }
    }

    taskCounter++;
    Task *t = new Task(taskId, title, description, deadline, priority);
    tasks.push_back(t);
    cout << "Task Added Successfully\n";
    // cout << "DEBUG: Task stored -> " << title << endl;
}
void TaskManager::displayAllTask()
{
    if (tasks.size() == 0)
    {
        cout << "No Task available..\n";
        return;
    }
    for (int i = 0; i < tasks.size(); i++)
    {
        tasks[i]->displaytask();
    }
    // cout << "DEBUG: Total tasks = " << tasks.size() << endl;
}
void TaskManager::deleteTask(int taskId)
{
    int a = 1;
    for (int i = 0; i < tasks.size(); i++)
    {
        if (tasks[i]->getId() == taskId)
        {
            a = 0;
            delete tasks[i];
            tasks.erase(tasks.begin() + i); // remove from vector
            cout << "Task Deleted Successfully!\n";
            break;
        }
    }
    if (a)
        cout << "Task is not Found!";
}
void TaskManager::markTaskComplete(int taskId)
{
    int a = 1;
    for (int i = 0; i < tasks.size(); i++)
    {
        if (tasks[i]->getId() == taskId)
        {
            a = 0;
            tasks[i]->markComplete();
            cout << "Task marked complete.\n";
        }
    }
    if (a)
        cout << "Task is not Found!";
}
void TaskManager::updateTask(int taskId, string title, string description, string deadline, string priority)
{
    int a = 1;
    for (int i = 0; i < tasks.size(); i++)
    {
        if (tasks[i]->getId() == taskId)
        {
            a = 0;
            tasks[i]->edittask(title, description, deadline, priority);
            cout << "Task updated Successfully.\n";
        }
    }
    if (a)
        cout << "Task has not found\n";
}
void TaskManager::searchTaskbyId(int taskId)
{
    int a = 1;
    for (int i = 0; i < tasks.size(); i++)
    {
        if (tasks[i]->getId() == taskId)
        {
            a = 0;
            tasks[i]->displaytask();
        }
    }
    if (a)
        cout << "Task has not found\n";
}
void TaskManager::searchTaskbyTitle(string title)
{
    int a = 1;
    for (int i = 0; i < tasks.size(); i++)
    {
        if (tasks[i]->getTitle() == title)
        {
            a = 0;
            tasks[i]->displaytask();
        }
    }
    if (a)
        cout << "Task has not found\n";
}

class App
{
    TaskManager manager;

public:
    void showMenu();
    void run();
};
void App::showMenu()
{
    cout << "\n=====================================\n";
    cout << "        TO-DO LIST SYSTEM\n";
    cout << "=====================================\n";

    cout << "1. Add Task\n";
    cout << "2. Display All Tasks\n";
    cout << "3. Delete Task\n";
    cout << "4. Mark Task as Completed\n";
    cout << "5. Update Task\n";
    cout << "6. Search Task by ID\n";
    cout << "7. Search Task by Title\n";
    cout << "8. Exit\n";

    cout << "=====================================\n";
    cout << "Enter your choice in terms of 1,2,3,4,5,6,7,8 \n";
}
void App::run()
{
    cout << "\n=======================================\n";
    cout << "Welcome to My To-Do Project, You can take benefits from that.\n";
    cout << "\nLets begin!\n";
    cout << "\n=======================================\n";
    int choice;
    while (true)
    {
        this->showMenu();
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (choice == 1)
        {
            int taskId;
            string title, description, deadline, priority;
            cout << "Enter the Id of your Task : \n";
            cin >> taskId;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Enter the Title of your Task : \n";
            getline(cin, title);
            cout << "Enter the Description of your Task : \n";
            getline(cin, description);
            cout << "Enter the Deadline of your Task : \n";
            getline(cin, deadline);
            cout << "Enter the Priority of your Task : \n";
            getline(cin, priority);
            manager.addTask(taskId, title, description, deadline, priority);
            // cout<<"\n Task Added Successfully\n";
        }
        else if (choice == 2)
        {
            manager.displayAllTask();
        }
        else if (choice == 3)
        {
            int taskId;
            cout << "\n Enter the Id of the task which you want to delete.\n";
            cin >> taskId;
            manager.deleteTask(taskId);
            // cout<<"\n Task Deleted Successfully\n";
        }
        else if (choice == 4)
        {
            int taskId;
            cout << "\n Enter the Id of the task which you want to mark complete.\n";
            cin >> taskId;
            manager.markTaskComplete(taskId);
            // cout<<"\n Task Marked Complete Successfully\n";
        }
        else if (choice == 5)
        {
            int taskId;
            string title, description, deadline, priority;
            cout << "Enter the Id of your Task : \n";
            cin >> taskId;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Enter the Title of your Task : \n";
            getline(cin, title);
            cout << "Enter the Description of your Task : \n";
            getline(cin, description);
            cout << "Enter the Deadline of your Task : \n";
            getline(cin, deadline);
            cout << "Enter the Priority of your Task : \n";
            getline(cin, priority);
            manager.updateTask(taskId, title, description, deadline, priority);
            // cout<<"\n Task Updated Successfully\n";
        }
        else if (choice == 6)
        {
            int taskId;
            cout << "\n Enter the Id of the task which you want to Search.\n";
            cin >> taskId;
            cin.ignore();
            manager.searchTaskbyId(taskId);
        }
        else if (choice == 7)
        {
            string title;
            cout << "\n Enter the Title of the task which you want to Search.\n";
            getline(cin, title);
            manager.searchTaskbyTitle(title);
        }
        else if (choice == 8)
        {
            cout << "Thanks for using To-Do System.\n Hope for coming back in the future.......\n";
            break;
        }
        else
        {
            cout << "Wrong choice, please make sure to enter correct choice!\n";
        }
    }
}
int main()
{
    // ios_base::sync_with_stdio(false);
    // cin.tie(NULL);
    // cout.tie(NULL);
    App a;
    a.run();
    return 0;
}