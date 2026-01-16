#include "book.h"

int main() {
    Book books[MAX_BOOKS];  	//图书信息数组 
    Admin admins[MAX_ADMINS];	//管理员信息数组 
    int book_count = 0;			//图书计数器 
    int admin_count = 0;		//管理员计数器 
    
    // 初始化当前日期
    init_current_date();//获取当前日期  用来检查输入书籍的出版日期 
    
    // 加载数据
    load_books_from_file(books, &book_count);//从文件中加载图书信息 
    load_admins_from_file(admins, &admin_count);//加载管理员信息 
    
    printf("===== 图书信息管理系统 =====\n");
    printf("    当前日期: %d-%02d-%02d\n", current_year, current_month, current_day);
    
    int role_choice;
    
    do {
        printf("\n  ---------主菜单---------\n");
        printf("  --1. 管理员登录       --\n");
        printf("  --2. 学生入口         --\n");
        printf("  --0. 退出系统         --\n");
        printf("  ------------------------\n");
        
        role_choice = get_choice(0, 2);//使用 get_choice函数来限定选择范围 和输入检查 
        
        switch(role_choice) {
            case 1: {
                int admin_index = admin_login(admins, admin_count);			//调用管理员登入函数 返回值>=0时登陆成功 
                if(admin_index >= 0) {
                    admin_menu(books, &book_count, admins, &admin_count, admin_index);	
                }
                break;
            }
            case 2:
                student_menu(books, &book_count);	//学生菜单 
                break;
            case 0:
                printf("退出成功!\n");				//退出信息 
                break;
        }
    } while(role_choice != 0);
    
    return 0;
}
