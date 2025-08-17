#include<stdio.h>
#include<stdlib.h>
#include<string.h>
int lines(char *);
void clearscreen();
int login(char *username,char *password,char *role);
void display_menu();
void add_event();
void display_events_by_month();
void edit_event();
void load_users_from_csv();
void load_events_from_csv();
void save_event_to_csv();
void sort_events();
int days();
int minutes();
typedef struct user
{
	char name[100];
	char password[100];
	char role[20];
}user;
typedef struct events
{
	char date[100];
	char time[100];
	char title[100];
}event;
user *s;
event *e;
int user_count;
int event_count;
char current_user[100];
char current_password[100];
char current_role[100];
int main()
{
    user_count=lines("Users.csv");
    event_count=lines("Events.csv");
    s=(user*)malloc(user_count*sizeof(user));
    e=(event*)malloc(event_count*sizeof(event));
	load_users_from_csv();
	load_events_from_csv();
	int ch;
	do
	{
        clearscreen();
		printf("|           Type 1 to login         |\n");
		printf("|           Type 2 to leave         |\n");
        printf("-------------------------------------\n");
        printf("Your choice:");
		scanf("%d",&ch);
		if(ch==1)
		{
			printf("Enter your username:");
			scanf(" %[^\n]",current_user);
			printf("Enter your password:");
			scanf("%s",current_password);
			printf("Enter your role:");
			scanf("%s",current_role);
			if(login(current_user,current_password,current_role)==0)
			{
				printf("Successfully logined!\n");
				//display_events();
				display_menu();
			}
			else
			{
				printf("            Login failed\n");
				printf("            Please try again\n");
                printf("            Press enter to try again");
                getchar();
                getchar();
			}
		}
		else if(ch==2)
		{
            printf("-------------------------------------\n");
            printf("|          CALENDAR CLOSED          |\n");
			printf("-------------------------------------\n");
		}
		else
		{
			printf("Invalid Input try again\n");
		}
	} while (ch!=2);
	free(s);
    free(e);
	return 0;
}
void clearscreen()
{
    int i;
    for(i=0;i<500;i++)
    {
        printf("\n");
    }
    printf("-------------------------------------\n");
    printf("|          ACADEMIC CALENDAR        |\n");
    printf("-------------------------------------\n");
}
int lines(char *filename) 
{
    FILE *file = fopen(filename, "r");
    if (file == NULL) 
	{
        printf("Unable to open file: %s\n", filename);
        return 0;
    }

    int count = 0;
    char ch;
    while ((ch = fgetc(file)) != EOF) 
	{
        if (ch == '\n')
		{
            	count++;
        }
    }
    fclose(file);
    return count;
}
void load_users_from_csv()
{
    FILE *file = fopen("Users.csv", "r");
    if (file == NULL)
	{
		printf("Error opening Users.csv\n");
        return;
    }
    user_count = 0;
    while (user_count < lines("Users.csv") && fscanf(file, "%[^,],%[^,],%[^\n]\n", 
                  s[user_count].name, 
                  s[user_count].password, 
                  s[user_count].role) == 3) {
        user_count++;
    }
    fclose(file);
	/*
    for (int i = 0; i < records; i++) 
	{
        printf("%s %s %s\n", s[i].name, s[i].password, s[i].role);
    }
	*/
}
void load_events_from_csv()
{
    FILE *file = fopen("Events.csv", "r");
    if (file == NULL)
	{
		printf("Error opening Events.csv\n");
        return;
    }
    event_count = 0;
    while (event_count < lines("Events.csv")&& fscanf(file, "%[^,],%[^,],%[^\n]\n", 
                  e[event_count].date, 
                  e[event_count].time, 
                  e[event_count].title) == 3) {
        event_count++;
    }
    fclose(file);
	/*
    for (int i = 0; i < records; i++) 
	{
        printf("%s %s %s\n", e[i].time, e[i].date, e[i].title);
    }
	*/
}
int login(char *username,char *password,char *role)
{
    clearscreen();
    printf("                LOGIN               \n");
	int i;
	for(i=0;i<user_count;i++)
	{
		if (strcmp(s[i].name, username) == 0 && strcmp(s[i].password, password) == 0 && strcmp(s[i].role, role) == 0) 
		{
    		return 0; 
		}
	}
	return 1;
}
void display_menu()
{
    int choice;
    if(strcmp(current_role,"teacher")==0)
    {
        do
        {
        clearscreen();
        printf("|     Press 1 to view the events    |\n");
        printf("|     Press 2 to add an event       |\n");
        printf("|     Press 3 to edit an event      | \n");
        printf("|     Press 4 to log out            |\n");
        printf("-------------------------------------\n");
        printf("Your choice:");
        scanf("%d",&choice);
        switch(choice)
        {
            case 1:display_events_by_month();
                   break;
            case 2:add_event();
                   break;
            case 3:edit_event();
                   break;
            case 4:save_event_to_csv();
                   break;
            default:printf("Invalid Choice\n");
                    printf("Press enter to try Again\n");
                    getchar();
                    getchar();
        }
        }while(choice!=4);

    }
    else if(strcmp(current_role,"student")==0)
    {
        do
        {
        clearscreen();
        printf("|     Press 1 to view the events    |\n");
        printf("|     Press 2 to log out            |\n");
        printf("-------------------------------------\n");
        printf("Your choice:");
        scanf("%d",&choice);
        switch(choice)
        {
            case 1:display_events_by_month();
                   break;
            case 2:break;
            default:printf("     Invalid Choice     \n");
                    printf("     Press enter to try Again     \n");
                    getchar();
                    getchar();
        }
        }while(choice!=2);
        
    }
    else
    {
        printf("     Unknown role     \n");
    }
}
void sort_events()
{
    for(int i=0;i<event_count-1;i++)
    {
        int min=i;
        for(int j=i+1;j<event_count;j++)
        {
            if(days(e[j].date)<days(e[min].date))
            {
                min=j;
            }
        }
        if(min!=i)
        {
            event temp=e[i];
            e[i]=e[min];
            e[min]=temp;
        }
    }
    for(int i=0;i<event_count-1;i++)
    {
        int min=i;
        for(int j=i+1;j<event_count;j++)
        {
            if(days(e[j].date)==days(e[min].date))
            {
                if(minutes(e[j].time)<minutes(e[min].time))
                {
                    min=j;
                }
            }
        }
        if(min!=i)
        {
            event temp=e[i];
            e[i]=e[min];
            e[min]=temp;
        }
    }
}
int days(char *day)
{
    int d=(day[0]- 48)*10+(day[1]-48);
    int m=(day[3]-48)*10+(day[4]-48);
    int y=(day[6]-48)*1000+(day[7]-48)*100+(day[8]-48)*10+(day[9]-48);
    int month_days[]={0,31,28,31,30,31,30,31,31,30,31,30,31};
    int total_days=y*365+y/4-y/100+y/400;
    for(int i=1;i<m;i++)
    {
        total_days+=month_days[i];
	}
    if(m>2 && ((y%4==0 && y%100!=0)||(y%400==0)))
    {
        total_days+=1;
    }
    total_days+=d;
    return total_days;
}
int minutes(char *time)
{
	int h=(time[0]-48)*10+(time[1]-48);
	int m=(time[3]-48)*10+(time[4]-48);
	int total_min=h*60+m;
	return total_min;
}
void display_events_by_month()
{
    sort_events();
    clearscreen();
    printf("Enter the month number(1-12):");
    int month;
    scanf("%d",&month);
    char ch1;
    if(month>=1 && month<=12)
    {
        int i;
        int m;
        int check=0;
        for(i=0;i<event_count;i++)
        {
            m=((e[i].date)[3]-48)*10+((e[i].date)[4]-48);
            if(month==m)
            {
                printf("Date: %s | Time: %s | Title: %s\n", e[i].date, e[i].time, e[i].title);
                check=1;
            }
        }
        if(check==0)
        {
            printf("     No events in this month     \n");
        }
        printf("     Press enter to go back");
        getchar();
        getchar();
        
    }
    else
    {
        printf("     Invalid Month number     \n");
        printf("     Try again     \n");
        printf("     Press enter to go back");
        getchar();
        getchar();
    }
}
void edit_event()
{
    clearscreen();
    char date[20];
    char time[20];
    char title[50];
    int found=0;
    int i=0;
    do
    {
    clearscreen();
    printf("Enter the date of the event:");
    scanf("%s",date);
    printf("Enter the time of the event:");
    scanf("%s",time);
    fflush(stdin);
    printf("Enter the title of the event:");
    scanf("%[^\n]s",title);
    for(i=0;i<event_count;i++)
    {
        if (strcmp(e[i].date,date) == 0 && strcmp(e[i].time,time) == 0 && strcmp(e[i].title,title) == 0)
        {
            found=1;
            break;
        }
    }
    if(found==0)
    {
        printf("Event doesn't not exist     \n");
        printf("Please Try Again     \n");
        printf("Press enter to try again");
        getchar();
        getchar();
    }
    else
    {
        printf("     The event is found     \n");
    }
    }while(found==0);
    printf("Enter the new date of the event(DD-MM-YYYY):");
    scanf("%s",date);
    printf("Enter the new time of the event(HH:MM):");
    scanf("%s",time);
    fflush(stdin);
    printf("Enter the new title of the event:");
    scanf(" %[^\n]",title);
    strcpy(e[i].date,date);
    strcpy(e[i].time,time);
    strcpy(e[i].title,title);
    printf("The event is edited     \n");
    printf("Press enter to go back");
    getchar();
    getchar();
}
void add_event()
{
    e=(event*)realloc(e,(event_count+1)*sizeof(event));
    char date[20];
    char time[20];
    char title[50];
    clearscreen();
    printf("Enter the date of the event(DD-MM-YYYY):");
    scanf("%s",date);
    printf("Enter the time of the event(HH:MM):");
    scanf("%s",time);
    fflush(stdin);
    printf("Enter the title of the event:");
    scanf(" %[^\n]",title);
    strcpy(e[event_count].date,date);
    strcpy(e[event_count].time,time);
    strcpy(e[event_count].title,title);
    event_count++;
    sort_events();
    printf("The event is successfully added     \n");
    printf("Press enter to go back");
    getchar();
    getchar();
}
void save_event_to_csv()
{
    FILE *fp=fopen("Events.csv","w");
    if (fp == NULL)
	{
		printf("Error opening Users.csv\n");
        return;
    }
    int i;
    for(i=0;i<event_count;i++)
    {
        fprintf(fp,"%s,%s,%s",e[i].date,e[i].time,e[i].title);
        fprintf(fp,"%s","\n");
    }
    fclose(fp);
}