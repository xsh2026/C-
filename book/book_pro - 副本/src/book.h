#ifndef BOOK_H
#define BOOK_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_TITLE 100 //书名最大长度 
#define MAX_AUTHOR 50 //作者名最大长度 
#define MAX_PUBLISHER 50 //出版社名称最大长度 
#define MAX_CATEGORY 30 //分类名称最大长度 
#define MAX_BOOKS 1000 //最大图书数量 
#define MAX_ADMINS 10 //最大管理员数量 
#define FILENAME "books_msg/books.dat" //图书文件名称 
#define ADMIN_FILE "books_msg/admin.dat" //管理员数据文件名 
#define EX_FILENAME "books_msg/ex_books.dat"//书本文件副本的文件名 
#define EX_ADMIN "books_msg/ex_admin.dat"//管理员文件备份 
// 加密相关定义
#define ENCRYPTION_KEY "LIBRARY_SECRET_KEY_2024"  // 加密密钥（可自定义）
#define ENCRYPTED_PASSWORD_LEN 100                // 加密后密码最大长度
#define BUFFER_SIZE 8192  						 // 8KB缓冲区

extern int current_year,current_month,current_day; //声明全局变量，用来储存当前日期 

typedef struct {//书本结构体 
    int id;							//图书编号（唯一） 不可修改 
    char title[MAX_TITLE];			//书名 
    char author[MAX_AUTHOR];		//作者名称 
    char publisher[MAX_PUBLISHER];  //出版社名称 
    char category[MAX_CATEGORY];	//分类名称 
    int year, month, day;			//出版日期（年，月，日） 
    double price;					//价格 
} Book;

typedef struct {					//管理员结构体 
    char username[50];				//管理员账号名称 
    char password[50];				//管理员密码 
} Admin;


//使用枚举的原因 ：提高代码的可读性 

typedef enum {						//枚举类型 分类方式 
    SORT_BY_ID = 1,					//图书编号分类  1
    SORT_BY_TITLE,					//书名分类   	2
    SORT_BY_AUTHOR,					//作者名称分类  3
    SORT_BY_PUBLISHER,				//出版社分类 	4
    SORT_BY_DATE,					//日期分类 		5
    SORT_BY_PRICE,					//价格分类 		6
} SortType;

typedef enum{						//查找图书的方式 
	TITLE=1,						
	ID,
	AUTHOR,
	PUBLISHER,
	DATE,
	PRICE
}Find_Type;

typedef enum{
	SORT_DOWN=1,					//降序        	1
    SORT_UP							//升序			2	
}SortRank;

typedef enum {						//枚举类型 登陆角色 
    ROLE_ADMIN = 1,					// 管理员登陆   1
    ROLE_STUDENT					// 学生登陆     2
} UserRole;

// 文件操作函数
int save_books_to_file(Book books[], int count);								//将图书数组按特定格式保存到文件中(使用fprintf) 1成功 0失败 
int load_books_from_file(Book books[], int *count);								//从文件中加载信息到数组  1成功 0失败 通过指针返回实际加载的图书数量 
int save_admins_to_file(Admin admins[], int count);								//将管理员数组保存到文件中  1成功 0失败 (包括首次运行)
int load_admins_from_file(Admin admins[], int *count);							//从文件中读取管理员数组 	1成功 0失败 
int copy_file(const char *src, const char *dest);								//文件备份函数 

// 管理员相关函数
int admin_login(Admin admins[], int admin_count);								//管理员登陆(将输入的账号密码与管理员数组比较) >=0成功 -1失败 
void add_admin_account(Admin admins[], int *admin_count);						//添加新的管理员账号密码(检查账号是否重复) 	失败打印错误提示 
void change_admin_password(Admin admins[], int admin_count, int admin_index);	//修改当前存在的管理员账号和密码(先验证旧密码然后再输入新密码)

// 图书操作函数
int auto_generate_id(Book books[], int count);									//自动生成图书编号(遍历book数组找到最大的编号然后加一) 
int add_book(Book books[], int *count,int isspace,int Vacant_ID);											//添加一本新的图书，自动生成编号然后排序到数组合适位置 1成功 0失败 
int insert_or_update_book(Book books[], int *count);							//根据编号插入或者更新图书信息 	1成功 0失败或者取消 
void modify_book(Book books[], int count);										//修改图书信息(支持选择修改重名图书) 	
void delete_book(Book books[], int *count);										//根据图书编号删除图书信息  
void sort_books(Book books[], int count, SortType type,SortRank rank);			//根据指定类型对数组排序(冒泡排序)	
void browse_books_by_category(Book books[], int count);							//按分类浏览图书  遍历数组找到指定分类的图书 
void display_all_books(Book books[], int count);								//显示所有图书的信息 
int add_books(Book books[], int *count);										//批量录入图书

// 查询函数
int search_books(Book books[], int count, int search_type, const char *search_str, 
				double min_price, double max_price, int indices[]);				//通用查询图书函数，支持多种查询条件
int category_contains(const char *categories, const char *target_category);		//检查分类是否包含特定分类（支持多个分类，用逗号分隔）

// 辅助函数
int is_valid_date(int year, int month, int day);								//检查输入的信息是否有效  检查年月日的范围,考虑闰年 
int compare_dates(int y1, int m1, int d1, int y2, int m2, int d2);				//比较两个日期  比较顺序  年->月->日  返回值=0时符合条件 
void clear_input_buffer();														//清空输入缓冲区  循环读取字符直到换行符或者EOF  
int get_choice(int min, int max);												//获取用户的输入 确保在正确的范围内 	返回用户的有效选择 
void to_lowercase(char *str);													//将字符串转换为小写  使用tolower函数 	

// 初始化函数
void init_current_date();														//初始化当前日期

// 菜单函数
void student_menu(Book books[], int *book_count);								//学生菜单 
void admin_menu(Book books[], int *book_count, Admin admins[], int *admin_count, int admin_index);	//管理员菜单  admin_index是当前登陆管理员索引 

void encrypt(char *str);														// 加密：每个字符加1
void decrypt(char *str);														// 解密: 每个字符减1 

#endif
