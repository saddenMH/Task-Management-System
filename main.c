//sadeen mohammad haddad -- 1230047 -- 4
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct node
{
    int ID;
    char name[50];
    char date[15];
    float duration;
    struct node* next;

} struct_node;


typedef struct
{
    struct_node* data;
    struct stack* next;
} stack;

struct_node* taskList = NULL;
stack* undoneTasks = NULL;
stack* performedTasks = NULL;

void mainMenu();
void LoadTasksFromFile();
void AddNewTask();
void DeleteTask(int, struct_node*);
void SearchTask(struct_node*);
void ViewUnperformedTasks(struct_node*);
void performTask();
void undoLastPerformedTask();
void viewPerformedTasks(stack*);
void generateSummaryReport();


int main()
{
    int choice;
    printf("Welcome to Task Management System \n\n");

    do
    {
        mainMenu();
        printf("\n\nEnter your option :\n\n");
        scanf("%d",&choice);
        printf("\n\n");

        switch(choice)
        {

        case 1:
            LoadTasksFromFile();
            break;

        case 2:
            AddNewTask();
            break;

        case 3:
        {
            int X;
            printf("Enter ID Task you want to Delete: ");
            scanf("%d", &X);

            struct_node* current = taskList;
            int found = 0;

            while (current != NULL)
            {
                if (current->ID == X)
                {
                    found = 1;
                    break;
                }
                current = current->next;
            }

            if (found)
            {
                DeleteTask(X, taskList);
                printf("\nTask with ID %d deleted successfully.\n", X);
                printf("\n");
            }
            else
            {
                printf("\nNo Task with ID %d to delete.\n",X);
                printf("\n");
            }
        }
        break;

        case 4 :
            SearchTask(taskList);
            break;

        case 5:
            ViewUnperformedTasks(taskList);
            break;


        case 6:
            PerformTask();

            break;

        case 7:
            undoLastPerformedTask();
            break;

        case 8:
            ViewPerformedTasks(performedTasks);
            break;

        case 9:
            generateReport();
            break;

        case 10 :
            printf("\nExiting the program..GoodBye!\n");
            break;

        default:
            printf("Invalid option! Please try again.\n");

        }

    }

    while(choice != 10);

    return 0;

}
void mainMenu()
{
    printf("\n1. Load Tasks File\n");
    printf("2. Add a New Task \n");
    printf("3. Delete a Task\n");
    printf("4. Search for a Task\n");
    printf("5. View Unperformed Tasks\n");
    printf("6. Perform a Task\n");
    printf("7. Undo Last Performed Task\n");
    printf("8. View Performed Tasks\n");
    printf("9. Generate Summary Report\n");
    printf("10. Exit\n");

}
struct_node* makeTask(int id,char* name,char* date,float duration)
{
    struct_node* task = (struct_node*)malloc(sizeof(struct_node));
    if(task == NULL)
    {
        printf("Memory allocation failed !!\n");
        return NULL;
    }
    task->ID = id;
    task->duration = duration;
    strcpy(task->name,name);
    strcpy(task->date,date);
    task->next = NULL;
    return task;


}

void LoadTasksFromFile()
{
    char line[100];
    FILE *input;
    struct_node* temp;
    input =fopen("Tasks.txt","r");
    printf("\n");


    if(input == NULL)
    {
        printf("Error opening the file!.\n");
        return;
    }
    printf("Uploading Tasks...\n\n");
    while (fgets(line, sizeof(line), input))
    {
        temp = (struct_node*)malloc(sizeof(struct_node));

        char* token = strtok(line, "#");
        temp->ID = atoi(token);
        token = strtok(NULL, "#");
        strcpy(temp->name, token);
        token = strtok(NULL, "#");
        strcpy(temp->date, token);
        token = strtok(NULL, "#\n");
        temp->duration = atof(token);

        printf("ID :  %-5d   Name :  %-30s    Date :  %-25s   Duration Time :  %-0.2f Hours", temp->ID,temp->name, temp->date, temp->duration);
        printf("\n\n");
        temp->next = taskList;
        taskList = temp;

    }

    printf("\n");
    fclose(input);
    printf("Tasks uploaded successfully\n\n");
}
void AddNewTask()
{
    char  name[50] ;
    int id;
    float time;
    char date[15];
    struct_node* newTask;
    printf("Enter ID: ");
    scanf("%d",&id);



    while(1){

    struct_node* current =taskList;
    stack* current2=performedTasks;
    int foundInUnper =0;
    int foundInPer =0;
    while(current != NULL)
    {
        if(current->ID == id)
        {
            foundInUnper=1;
                 break;
        }
        current= current->next;
    }
    while(current2 != NULL && !foundInUnper)
    {
        if(current2->data->ID == id)
        {
           foundInPer=1;
           break;
        }
        current2= current2->next;
    }

    if(foundInUnper  || foundInPer){ // if the id exists at least one of the lists
        printf("\nID already exists. Try again.\n");
        printf("\n");
        printf("Enter ID: ");
        scanf("%d",&id);
    }

    else {
        break;
    }
    }
    while (getchar() != '\n');
    printf("\nEnter Name: ");
    gets(name);
    printf("\nEnter Date: ");
    gets(date);
    printf("\nEnter durtaion time: ");
    scanf("%f",&time);
    newTask = makeTask(id,name,date,time);
    newTask->next = taskList;
    taskList = newTask;
    printf("\nTask added successfully!\n");
    printf("\n");
}
struct_node* FindPrevious(int X, struct_node* L)
{
    struct_node* p;
    p = L;

    while(p->next != NULL && p->next->ID != X)

        p = p->next;

    return p;

}
int isEmpty(struct_node* L)
{

    return(L->next==NULL);

}
int IsLast(struct_node* p, struct_node* L)
{
    if(p == NULL)
        return 0;

    return (p->next== NULL);
}

void DeleteTask(int X,struct_node* L)
{
    struct_node* p, *temp;
    if(L == NULL)
    {
        printf("\nLinked List Not Found..\n");
        return;
    }
    else if(isEmpty(L))
    {
        printf("\nLinked List is empty, Nothing to delete..\n");
        return;
    }
    p = FindPrevious(X, L);

    if( !IsLast(p, L) )
    {
        temp = p->next;
        p->next = temp->next;
        free(temp);

    }
}
void SearchTask(struct_node* L)
{
    int choice2;
    do
    {
        printf("Search Task by:\n");
        printf("\n1. Task ID\n");
        printf("\n2. Task Name\n");
        printf("\nEnter your choice: ");
        scanf("%d", &choice2);
        while (getchar() != '\n');
        if (choice2 == 1)
        {
            int searchID;
            printf("\nEnter Task ID to search: ");
            scanf("%d", &searchID);

            struct_node* current = L;
            while (current != NULL)
            {
                if (current->ID == searchID)
                {
                    printf("\nTask Found!\n\n");
                    printf("ID: %d\nName: %s\nDate: %s\nDuration: %0.2f Hours\n\n",
                           current->ID, current->name, current->date,current->duration);
                    return;
                }
                current = current->next;
            }
            printf("\nTask with ID %d not found.\n\n", searchID);

        }
        else if (choice2 == 2)
        {
            char searchName[50];
            printf("\nEnter Task Name to search: ");
            gets(searchName);
            struct_node* current = L;
            while (current != NULL)
            {
                if (strcmp(current->name, searchName) == 0)
                {
                    printf("\nTask Found!\n");
                    printf("ID: %d\nName: %s\nDate: %s\nDuration: %0.2f Hours\n",
                           current->ID, current->name, current->date, current->duration);
                    return;
                }
                current = current->next;
            }
            printf("\nTask with name \"%s\" not found.\n\n", searchName);

        }
        else
        {
            printf("\nInvalid choice! Please enter 1 or 2.\n");
            printf("\n");
        }
    }
    while(choice2 != 1 && choice2 != 2);
}
void ViewUnperformedTasks( struct_node* L)
{

    if(L == NULL)
    {
        printf("No UnperformedTasks!!\n");
    }

    else
    {
        struct_node* temp = L;
        printf("UnperformedTasks :\n\n\n");
        while(temp != NULL)
        {

            printf("ID :%-5d  Name: %-30s   Date: %-20s   duration time:  %-0.2f Hours \n",temp->ID,temp->name,temp->date, temp->duration);
            printf("\n");
            temp=temp->next;
        }
    }
    printf("\n\n");

}
void PerformTask()
{
    int performedId;
    printf("Enter an ID task to perform it : ");
    scanf("%d",&performedId);
    struct_node *current = taskList, *prev = NULL;

    while (current != NULL && current->ID != performedId)
    {
        prev = current;
        current = current->next;
    }
    if (current == NULL)
    {
        printf("\nTask not found!\n\n");
        return;
    }
    if (prev == NULL)
        taskList = current->next;
    else prev->next = current->next;

    stack* newStackNode = (stack*)malloc(sizeof(stack));
    newStackNode->data = current;
    newStackNode->next = performedTasks;
    performedTasks = newStackNode;

    printf("\nTask performed successfully!\n\n");

}

void undoLastPerformedTask()
{
    if (performedTasks == NULL)
    {
        printf("\nNo performed tasks to undo!\n");
        return;
    }

    stack* temp = performedTasks;
    performedTasks = performedTasks->next;

    struct_node* taskToUndo = temp->data;

    temp->next = undoneTasks;
    undoneTasks = temp;


    taskToUndo->next = NULL;

    if (taskList == NULL)
    {
        taskList = taskToUndo;
    }
    else
    {
        struct_node* current = taskList;
        while (current->next != NULL)
        {
            current = current->next;
        }
        current->next = taskToUndo;
    }

    printf("Last performed task undone successfully!\n");
    printf("\n");
}

void ViewPerformedTasks(stack* L)
{
    if(L == NULL)
    {
        printf("No performed tasks to view.\n");
        return;
    }
    else
    {
        stack* temp = L;
        printf("Performed Tasks :\n\n");
        while (L != NULL)
        {
            struct_node* task = L->data;
            printf("ID :%-5d  Name: %-30s   Date: %-20s   duration time: %-0.2f Hours\n",
                   task->ID, task->name, task->date, task->duration);
            L = L->next;
        }
    }
    printf("\n\n");

}

void generateReport()
{
    FILE* output = fopen("Report.txt", "w");
    if (!output)
    {
        printf("Error creating report file!\n");
        return;
    }

    struct_node* temp = taskList;
    if(temp == NULL)
    {
        fprintf(output,"\nNo unperformed tasks..\n");
    }

    else
    {
        fprintf(output, "Unperformed Tasks:\n\n");
        while (temp)
        {
            fprintf(output, "ID: %-5d Name: %-30s Date: %-20s Duration: %-0.2f Hours\n",
                    temp->ID, temp->name, temp->date, temp->duration);
            fprintf(output,"\n");
            temp = temp->next;
        }
    }


    stack* sTemp = performedTasks;
    if(sTemp == NULL)
    {
        fprintf(output,"\nNo Performed Tasks..\n");
    }

    else
    {
        fprintf(output,"\n");
        fprintf(output, "\nPerformed Tasks:\n\n");
        while (sTemp)
        {
            fprintf(output, "ID: %-5d Name: %-30s Date: %-20s Duration: %-0.2f Hours\n",
                    sTemp->data->ID, sTemp->data->name, sTemp->data->date, sTemp->data->duration);
            fprintf(output,"\n");
            sTemp = sTemp->next;
        }
    }

    stack* temp1 = undoneTasks;
    if(temp1 == NULL)
    {
        fprintf(output,"\nNo Undo Tasks..\n");
    }
    else
    {
        struct_node* task = temp1->data;
        fprintf(output,"\n");
        fprintf(output, "\nUndone Tasks:\n\n");
        while (temp1)
        {
            fprintf(output, "ID: %-5d Name: %-30s Date: %-20s Duration: %-0.2f Hours\n",
                    task->ID, task->name, task->date, task->duration);
            fprintf(output,"\n");
            temp1 = temp1->next;
        }
    }
    fprintf(output,"\n");


    fclose(output);
    printf("Report generated successfully!\n\n");
}
