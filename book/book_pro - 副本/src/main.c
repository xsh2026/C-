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
        printf("\n  ----------主菜单----------\n");
        printf("  --1. 管理员登录         --\n");
        printf("  --2. 学生入口           --\n");
        printf("  --3. 备份文件           --\n");
        printf("  --4. 从上次备份恢复信息 --\n");
        printf("  --0. 退出系统           --\n");
        printf("  --------------------------\n");
        
        role_choice = get_choice(0, 4);//使用 get_choice函数来限定选择范围 和输入检查 
        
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
            case 3:{
			    if(copy_file(FILENAME,EX_FILENAME)!=-1){printf("书本文件备份成功!\n");}else{printf("书本文件备份失败!请打开文件夹手动备份!\n");}			//文件备份检测 
			    if(copy_file(ADMIN_FILE,EX_ADMIN)!=-1){printf("管理员文件备份成功!\n");}else{printf("管理员文件备份失败!请打开文件夹手动备份!\n");}
				break;
			}
			case 4:{
				if(copy_file(EX_FILENAME,FILENAME)!=-1){printf("书本文件恢复成功!\n");}else{printf("书本文件恢复失败!请打开文件夹手动恢复!\n");}
				if(copy_file(EX_ADMIN,ADMIN_FILE)!=-1){printf("管理员文件恢复成功!\n");}else{printf("管理员文件恢复失败!请打开文件夹手动恢复!\n");}
				load_books_from_file(books, &book_count);//从文件中加载图书信息 
    			load_admins_from_file(admins, &admin_count);//加载管理员信息 
				break;
			}
            case 0:
            	printf("*****是否备份文件?*****\n");
            	printf("**1.是               **\n");
            	printf("**2.否               **\n");
            	printf("***********************\n");
            	printf("新的备份文件会覆盖原有备份文件\n");
            	printf("如果认为图书信息可能损坏，请不要备份文件!\n\n");
            	printf("请输入你的选择:");
            	int option_ex = get_choice(1,2);
            	switch(option_ex) {
            		case 1:{
            			if(copy_file(FILENAME,EX_FILENAME)!=-1){printf("书本文件备份成功!\n");}else{printf("书本文件备份失败!请打开文件夹手动备份!\n");}			//文件备份检测 
			    		if(copy_file(ADMIN_FILE,EX_ADMIN)!=-1){printf("管理员文件备份成功!\n");}else{printf("管理员文件备份失败!请打开文件夹手动备份!\n");}
						break;
					}
					case 2:{
						printf("备份取消!");
						break;
					}
				}
            	
                printf("退出成功!\n");				//退出信息 
                break;
        }
    } while(role_choice != 0);
    return 0;
}
