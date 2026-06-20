/* 学生信息管理系统C语言源代码 student.c */
#include<stdio.h>        /* 包含输入/输出头文件 */
#include<string.h>       /* 包含字符串处理头文件 */
#include<stdlib.h>
#include<windows.h>      /* Windows API，用于设置控制台编码 */
#define MAXSIZE 100      /* 能够处理的学生总人数，可以随意修改 */

typedef struct {         /* 用于存放生日信息的结构体 */
    int year;
    int month;
    int day;
} Date;

typedef struct Stud {    /* 用于存放学生信息的结构体 */
    char num[12];        /* 学号 */
    char name[20];       /* 姓名 */
    char sex[2];         /* 性别 */
    Date birthday;       /* 生日 */
    float English;       /* 英语成绩 */
    float DataStructure;  /* 数据结构成绩 */
    float CPlusPlus;     /* C++成绩 */
    float sum;           /* 总分 */
    float average;       /* 平均分 */
} Student;

Student stud[MAXSIZE];   /* 学生数组 */
int studCount = 0;           /* 当前学生数量 */
char curFile[100] = "";  /* 当前文件名 */
int found = 0;           /* 查找标志 */

/* 函数声明 */
void menu();
void addData();
void save(char *filename);
void load(char *filename);
void append();
void modify();
void modifyData();
int searchNum(char *num);
int deleteData();
void bubble(int N);
float getOneCourseSum(int n);
float getOneCourseAverage(int n);
void ReOrEx();

/* 主函数 */
int main() {
    SetConsoleOutputCP(65001);  /* 设置控制台输出编码为 UTF-8，解决中文乱码 */
    menu();
    return 0;
}

/* 菜单函数 */
void menu() {
    int choice;
    char filename[100];
    do {
        printf("\n============== 学生信息管理系统 ==============\n");
        printf("1. 新建文件\n");
        printf("2. 打开文件\n");
        printf("3. 添加学生信息\n");
        printf("4. 修改学生信息\n");
        printf("5. 删除学生信息\n");
        printf("6. 按总成绩排序\n");
        printf("7. 统计某科总成绩\n");
        printf("8. 统计某科平均成绩\n");
        printf("9. 显示所有学生信息\n");
        printf("0. 退出系统\n");
        printf("==============================================\n");
        printf("请选择功能: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("请输入新文件名: ");
                scanf("%s", filename);
                strcpy(curFile, filename);
                studCount = 0;
                printf("新建文件成功!\n");
                break;
            case 2:
                printf("请输入要打开的文件名: ");
                scanf("%s", filename);
                load(filename);
                break;
            case 3:
                append();
                break;
            case 4:
                modify();
                break;
            case 5:
                deleteData();
                break;
            case 6:
                bubble(4);
                break;
            case 7: {
                int n;
                printf("选择科目(1-英语 2-数据结构 3-C++): ");
                scanf("%d", &n);
                printf("总成绩: %.2f\n", getOneCourseSum(n));
                break;
            }
            case 8: {
                int n;
                printf("选择科目(1-英语 2-数据结构 3-C++): ");
                scanf("%d", &n);
                printf("平均成绩: %.2f\n", getOneCourseAverage(n));
                break;
            }
            case 9:
                printf("\n显示所有学生成绩信息\n");
                printf("-----------------------------------------------------------------\n");
                printf("%-12s %-12s %-5s %-12s %-10s %-10s %-12s %-12s %-12s\n",
                       "Num", "Name", "Sex", "Birthday", "English", "DataStructure", "CPlusPlus", "Sum", "Average");
                printf("-----------------------------------------------------------------\n");
                for (int i = 0; i < studCount; i++) {
                    printf("%-12s %-12s %-5s %d.%d.%d %-10.2f %-10.2f %-12.2f %-12.2f %-12.2f\n",
                           stud[i].num, stud[i].name, stud[i].sex,
                           stud[i].birthday.year, stud[i].birthday.month, stud[i].birthday.day,
                           stud[i].English, stud[i].DataStructure, stud[i].CPlusPlus,
                           stud[i].sum, stud[i].average);
                }
                break;
            case 0:
                printf("退出系统!\n");
                break;
            default:
                printf("无效选择!\n");
        }
    } while (choice != 0);
}

/* 添加学生数据 */
void addData() {
    printf("请输入学号: ");
    scanf("%s", stud[studCount].num);
    printf("请输入姓名: ");
    scanf("%s", stud[studCount].name);
    printf("请输入性别(M/F): ");
    scanf("%s", stud[studCount].sex);
    printf("请输入生日(年 月 日): ");
    scanf("%d %d %d", &stud[studCount].birthday.year, &stud[studCount].birthday.month, &stud[studCount].birthday.day);
    printf("请输入英语成绩: ");
    scanf("%f", &stud[studCount].English);
    printf("请输入数据结构成绩: ");
    scanf("%f", &stud[studCount].DataStructure);
    printf("请输入C++成绩: ");
    scanf("%f", &stud[studCount].CPlusPlus);
    stud[studCount].sum = stud[studCount].English + stud[studCount].DataStructure + stud[studCount].CPlusPlus;
    stud[studCount].average = stud[studCount].sum / 3;
    studCount++;
    printf("添加成功!\n");
}

/* 保存数据到文件 */
void save(char *filename) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("无法打开文件!\n");
        return;
    }
    fprintf(fp, "%d\n", studCount);
    for (int i = 0; i < studCount; i++) {
        fprintf(fp, "%s %s %s %d %d %d %.2f %.2f %.2f %.2f %.2f\n",
                stud[i].num, stud[i].name, stud[i].sex,
                stud[i].birthday.year, stud[i].birthday.month, stud[i].birthday.day,
                stud[i].English, stud[i].DataStructure, stud[i].CPlusPlus,
                stud[i].sum, stud[i].average);
    }
    fclose(fp);
    printf("保存成功!\n");
}

/* 从文件加载数据 */
void load(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("无法打开文件!\n");
        return;
    }
    fscanf(fp, "%d", &studCount);
    for (int i = 0; i < studCount; i++) {
        fscanf(fp, "%s %s %s %d %d %d %f %f %f %f %f",
               stud[i].num, stud[i].name, stud[i].sex,
               &stud[i].birthday.year, &stud[i].birthday.month, &stud[i].birthday.day,
               &stud[i].English, &stud[i].DataStructure, &stud[i].CPlusPlus,
               &stud[i].sum, &stud[i].average);
    }
    fclose(fp);
    strcpy(curFile, filename);
    printf("加载成功! 共%d条记录\n", studCount);
}

/* 追加学生信息 */
void append() {
    if (!strcmp(curFile, "")) {
        printf("当前并未打开或新建文件，无法添加!\n");
    } else {
        addData();
        save(curFile);
    }
    ReOrEx();
}

/* 修改学生信息 */
void modify() {
    if (!strcmp(curFile, "")) {
        printf("当前并未打开或新建文件,无法修改!\n");
    } else {
        modifyData();
        save(curFile);
    }
    ReOrEx();
}

/* 修改数据 */
void modifyData() {
    char num[12];
    int location;
    printf("请输入要修改的学生学号: ");
    scanf("%s", num);
    location = searchNum(num);
    if (found) {
        printf("请输入新的英语成绩: ");
        scanf("%f", &stud[location].English);
        printf("请输入新的C++成绩: ");
        scanf("%f", &stud[location].CPlusPlus);
        stud[location].sum = stud[location].English + stud[location].DataStructure + stud[location].CPlusPlus;
        stud[location].average = stud[location].sum / 3;
        printf("修改成功!\n");
    } else {
        printf("未找到该学号!\n");
    }
}

/* 按学号查找 */
int searchNum(char *num) {
    for (int i = 0; i < studCount; i++) {
        if (!strcmp(stud[i].num, num)) {
            found = 1;
            return i;
        }
    }
    found = 0;
    return MAXSIZE;
}

/* 删除学生信息 */
int deleteData() {
    char num[12];
    int location, i;
    printf("\n执行删除学生信息操作!\n\n");
    printf("警告!学生信息一旦删除,将不可恢复。请小心使用该操作!\n\n");
    printf("请输入将要删除的学生的学号:\n");
    scanf("%s", num);
    location = searchNum(num);
    if (found) {
        for (i = location; i < studCount - 1; i++) {
            strcpy(stud[i].num, stud[i + 1].num);
            strcpy(stud[i].name, stud[i + 1].name);
            strcpy(stud[i].sex, stud[i + 1].sex);
            stud[i].birthday.year = stud[i + 1].birthday.year;
            stud[i].birthday.month = stud[i + 1].birthday.month;
            stud[i].birthday.day = stud[i + 1].birthday.day;
            stud[i].English = stud[i + 1].English;
            stud[i].DataStructure = stud[i + 1].DataStructure;
            stud[i].CPlusPlus = stud[i + 1].CPlusPlus;
            stud[i].sum = stud[i + 1].sum;
            stud[i].average = stud[i + 1].average;
        }
        studCount--;
        printf("删除成功!\n");
        return 1;
    }
    printf("未找到该学号!\n");
    return 0;
}

/* 冒泡排序 */
void bubble(int N) {
    Student temp;
    int change = 1;
    int i, j;
    for (i = studCount - 1; i >= 1 && change; --i) {
        change = 0;
        for (j = 0; j < i; ++j) {
            if (stud[j].sum > stud[j + 1].sum) {
                temp = stud[j];
                stud[j] = stud[j + 1];
                stud[j + 1] = temp;
                change = 1;
            }
        }
    }
    printf("\n排序完成，显示所有学生成绩信息\n");
    printf("-----------------------------------------------------------------\n");
    printf("%-12s %-12s %-5s %-12s %-10s %-10s %-12s %-12s %-12s\n",
           "Num", "Name", "Sex", "Birthday", "English", "DataStructure", "CPlusPlus", "Sum", "Average");
    printf("-----------------------------------------------------------------\n");
    for (i = 0; i < studCount; i++) {
        printf("%-12s %-12s %-5s %d.%d.%d %-10.2f %-10.2f %-12.2f %-12.2f %-12.2f\n",
               stud[i].num, stud[i].name, stud[i].sex,
               stud[i].birthday.year, stud[i].birthday.month, stud[i].birthday.day,
               stud[i].English, stud[i].DataStructure, stud[i].CPlusPlus,
               stud[i].sum, stud[i].average);
    }
}

/* 统计某科总成绩 */
float getOneCourseSum(int n) {
    float N = 0;
    int i;
    switch (n) {
        case 1:
            for (i = 0; i < studCount; i++) N += stud[i].English;
            break;
        case 2:
            for (i = 0; i < studCount; i++) N += stud[i].DataStructure;
            break;
        case 3:
            for (i = 0; i < studCount; i++) N += stud[i].CPlusPlus;
            break;
    }
    return N;
}

/* 统计某科平均成绩 */
float getOneCourseAverage(int n) {
    return getOneCourseSum(n) / studCount;
}

/* 返回或退出 */
void ReOrEx() {
    char ch;
    printf("是否继续操作?(y/n): ");
    scanf(" %c", &ch);
    if (ch == 'n' || ch == 'N') {
        exit(0);
    }
}
