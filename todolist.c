#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Task {
    int id;
    char description[150];
    struct Task* next;
    struct Task* previous;
} Task;

typedef struct TaskList {
    Task* first;
    Task* last;
    int totalTasks;
} TaskList;

TaskList myTodoList;
TaskList myCompletedList;
int nextTaskId = 1;

void createEmptyList(TaskList* list) {
    list->first = NULL;
    list->last = NULL;
    list->totalTasks = 0;
}

Task* createNewTask(int taskId, const char* taskDescription) {
    Task* newTask = (Task*)malloc(sizeof(Task));
    if (newTask == NULL) {
        printf("Oops! Ran out of memory. Can't create new task.\n");
        return NULL;
    }
    
    newTask->id = taskId;
    strcpy(newTask->description, taskDescription);
    newTask->next = NULL;
    newTask->previous = NULL;
    
    return newTask;
}

void addNewTask(TaskList* list, const char* taskDescription) {
    Task* newTask = createNewTask(nextTaskId++, taskDescription);
    if (newTask == NULL) return;
    
    if (list->first == NULL) {
        list->first = newTask;
        list->last = newTask;
    } else {
        list->last->next = newTask;
        newTask->previous = list->last;
        list->last = newTask;
    }
    
    list->totalTasks++;
    printf("Great! Added your task with ID #%d\n", newTask->id);
}

int removeTask(TaskList* list, int taskId) {
    Task* currentTask = list->first;
    
    while (currentTask != NULL && currentTask->id != taskId) {
        currentTask = currentTask->next;
    }
    
    if (currentTask == NULL) {
        printf("Hmm, couldn't find a task with ID #%d\n", taskId);
        return 0;
    }
    
    if (currentTask->previous) {
        currentTask->previous->next = currentTask->next;
    } else {
        list->first = currentTask->next;
    }
    
    if (currentTask->next) {
        currentTask->next->previous = currentTask->previous;
    } else {
        list->last = currentTask->previous;
    }
    
    printf("Successfully removed: '%s'\n", currentTask->description);
    free(currentTask);
    list->totalTasks--;
    
    return 1;
}

void completeTask(int taskId) {
    Task* currentTask = myTodoList.first;
    
    while (currentTask != NULL && currentTask->id != taskId) {
        currentTask = currentTask->next;
    }
    
    if (currentTask == NULL) {
        printf("Sorry, couldn't find task #%d in your todo list\n", taskId);
        return;
    }
    
    char taskDescription[150];
    strcpy(taskDescription, currentTask->description);
    int completedTaskId = currentTask->id;
    
    if (removeTask(&myTodoList, taskId)) {
        Task* completedTask = createNewTask(completedTaskId, taskDescription);
        if (completedTask == NULL) return;
        
        if (myCompletedList.first == NULL) {
            myCompletedList.first = completedTask;
            myCompletedList.last = completedTask;
        } else {
            myCompletedList.last->next = completedTask;
            completedTask->previous = myCompletedList.last;
            myCompletedList.last = completedTask;
        }
        
        myCompletedList.totalTasks++;
        printf("Awesome! You completed that task! 🎉\n");
    }
}

void showMyTasks(TaskList* list, const char* listTitle) {
    printf("\n✨ %s ✨\n", listTitle);
    
    if (list->first == NULL) {
        printf("Nothing here yet!\n");
        return;
    }
    
    Task* currentTask = list->first;
    int position = 1;
    
    while (currentTask != NULL) {
        printf("%d. [#%d] %s\n", position, currentTask->id, currentTask->description);
        currentTask = currentTask->next;
        position++;
    }
    
    printf("You have %d task%s here\n", list->totalTasks, list->totalTasks == 1 ? "" : "s");
}

void showAllMyTasks() {
    showMyTasks(&myTodoList, "MY TODO LIST");
    showMyTasks(&myCompletedList, "WHAT I'VE ACCOMPLISHED");
}

void cleanUpMemory(TaskList* list) {
    Task* currentTask = list->first;
    Task* taskToDelete;
    
    while (currentTask != NULL) {
        taskToDelete = currentTask;
        currentTask = currentTask->next;
        free(taskToDelete);
    }
    
    createEmptyList(list);
}

void showMainMenu() {
    printf("\n🌟 What would you like to do today? 🌟\n");
    printf("1. Add a new task to my list\n");
    printf("2. Remove a task I don't need\n");
    printf("3. Mark a task as completed\n");
    printf("4. Show me everything\n");
    printf("5. Show my todo list\n");
    printf("6. Show what I've accomplished\n");
    printf("7. I'm done for today\n");
    printf("Your choice: ");
}

int main() {
    createEmptyList(&myTodoList);
    createEmptyList(&myCompletedList);
    
    int userChoice, taskId;
    char userInput[150];
    
    printf("Welcome! Let's organize your day! 😊\n");
    
    while (1) {
        showMainMenu();
        scanf("%d", &userChoice);
        getchar();
        
        switch (userChoice) {
            case 1:
                printf("What task would you like to add? ");
                fgets(userInput, sizeof(userInput), stdin);
                userInput[strcspn(userInput, "\n")] = 0;
                addNewTask(&myTodoList, userInput);
                break;
                
            case 2:
                if (myTodoList.totalTasks == 0) {
                    printf("Your todo list is already empty! 🎉\n");
                    break;
                }
                showMyTasks(&myTodoList, "YOUR TODO LIST");
                printf("Which task ID would you like to remove? ");
                scanf("%d", &taskId);
                removeTask(&myTodoList, taskId);
                break;
                
            case 3:
                if (myTodoList.totalTasks == 0) {
                    printf("No tasks to complete right now!\n");
                    break;
                }
                showMyTasks(&myTodoList, "YOUR TODO LIST");
                printf("Which task did you complete? Enter the ID: ");
                scanf("%d", &taskId);
                completeTask(taskId);
                break;
                
            case 4:
                showAllMyTasks();
                break;
                
            case 5:
                showMyTasks(&myTodoList, "YOUR TODO LIST");
                break;
                
            case 6:
                showMyTasks(&myCompletedList, "WHAT YOU'VE ACCOMPLISHED");
                break;
                
            case 7:
                printf("Exiting...🧹\n");
                cleanUpMemory(&myTodoList);
                cleanUpMemory(&myCompletedList);
                exit(0);
                
            default:
                printf("Hmm, that's not a valid option. Please try again!\n");
        }
    }
    
    return 0;
}