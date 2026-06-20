# 学生信息管理系统 (Student Information Management System)

用 C 语言实现的班级成绩管理系统，支持增删改查、文件持久化、排序和统计功能。

## 功能列表

| 功能 | 说明 |
|------|------|
| 新建/打开文件 | 数据持久化到文本文件 |
| 添加学生 | 录入学号、姓名、性别、生日、三科成绩 |
| 修改成绩 | 按学号查找后修改英语/C++成绩 |
| 删除学生 | 按学号删除，数据自动保存 |
| 排序 | 按总分冒泡排序（升序） |
| 统计 | 某科总成绩 / 平均成绩 |
| 显示全部 | 表格化展示所有学生信息 |

## 快速开始

### 环境要求

- GCC 编译器（推荐 MinGW-w64）
- VSCode + C/C++ Extension Pack（可选）

### 编译运行

```bash
# 编译
gcc -g student.c -o student.exe -Wall -lm

# 运行
./student.exe
```

### VSCode 中运行

安装 GCC 后按 `Ctrl+Shift+B` 编译，然后在终端运行 `./student.exe`。

## 文件结构

```
student_management/
├── student.c       # 主程序源码
├── index.html      # 代码讲解网页（含C语法详解）
├── README.md       # 本文件
├── .gitignore
└── .vscode/        # VSCode 配置
    ├── tasks.json
    ├── launch.json
    └── settings.json
```

## 涉及的C语言知识点

- `#define` 宏常量
- `typedef` 类型别名
- `struct` 结构体与嵌套结构体
- 字符数组与字符串（`strcpy` / `strcmp`）
- 文件 I/O（`fopen` / `fclose` / `fprintf` / `fscanf`）
- `do-while` 和 `switch-case` 实现菜单
- 冒泡排序（优化版）
- 全局变量与函数作用域

详细讲解见 [index.html](index.html)。

## 作者

Xander — 学生信息管理系统课程作业
