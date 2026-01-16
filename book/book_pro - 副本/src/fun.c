#include "book.h"

// 全局变量
int current_year, current_month, current_day;
	
//文件备份函数 
int copy_file(const char *src, const char *dest) {                                  					
    FILE *src_file, *dest_file;
    char buffer[BUFFER_SIZE];																			//缓冲区（8K） 
    size_t bytes_read;
    
    // 打开源文件
    src_file = fopen(src, "r");
    if (src_file == NULL) {
        perror("无法打开书本数据文件!\n");
        return -1;}
    
    // 打开目标文件
    dest_file = fopen(dest, "w");
    if (dest_file == NULL) {
        perror("无法打开备份文件!\n");
        fclose(src_file);
        return -1;}
    
    // 使用缓冲区复制文件
    while ((bytes_read = fread(buffer, 1, BUFFER_SIZE, src_file)) > 0) {
        fwrite(buffer, 1, bytes_read, dest_file);}
    
    // 检查是否复制成功
    if (ferror(src_file) || ferror(dest_file)) {
        perror("复制过程中发生错误!请手动完成文件备份!\n");
        fclose(src_file);
        fclose(dest_file);
        return -1;}
    
    // 关闭文件
    fclose(src_file);
    fclose(dest_file);
    
return 0;}//********************


// 初始化当前日期
void init_current_date() {							
    time_t t = time(NULL);							//time_t是储存时间的数据类型 
    struct tm *tm_info = localtime(&t);				//获取时间  运用 localtime库函数  tm结构体是C语言库结构体 
    current_year = tm_info->tm_year + 1900;			//tm_year是从1900到今天的年数 
    current_month = tm_info->tm_mon + 1;			//tm_mon 其中 0为 1月 
    current_day = tm_info->tm_mday;					
}//*******************************

//批量录入图书 
int add_books(Book books[], int *count){				//书本数组和书本总数	//返回0代表错误或者取消 1代表录入成功							
	int i,n=0;
	printf("请输入录入书本数量(输入0取消):");
	n=get_choice(0,1000);
	if(n==0){
		printf("取消成功!");
		return 0;
	}
	for(i=0;i<n;i++){
		if(!add_book(books,count,0,0)){printf("出现错误!");return 0;}					//1成功 0失败 
	}
	if(!save_books_to_file(books,*count)){printf("保存信息错误!");return 0;}
    return 1;
}//***************************

// 保存图书数据到文件
int save_books_to_file(Book books[], int count) {   //book数组和图书数量 
    FILE *file = fopen(FILENAME, "w");              
    if(file == NULL) return 0;					    //检查文件打开是否正常 
    int i;
    for(i=0;i<count;i++){ 
        fprintf(file, "%d|%s|%s|%s|%s|%d-%02d-%02d|%.2lf\n",//固定格式 
                books[i].id,
                books[i].title,
                books[i].author,
                books[i].publisher,
                books[i].category,
                books[i].year, books[i].month, books[i].day,
                books[i].price);
    }
    
    fclose(file);//关闭文件 
    return 1;
}//*************************

// 从文件加载图书数据
int load_books_from_file(Book books[], int *count) {
    FILE *file = fopen(FILENAME, "r");
    if(file==NULL) {printf("文件打开失败!\n");return 0;}											//检查文件打开是否正常 
    *count = 0;															//计数器归零 
    char line[500];														//一行的字数 
    while(fgets(line,sizeof(line),file)&&*count<MAX_BOOKS) {	     	//fgets(line,sizeof(line)读取文件里面的一行信息 
        char *token;
        Book book;
        
        token=strtok(line,"|");										// 解析图书编号
        if(token==NULL)continue;/*strtok()可以将一行字符串分割成多个子字符串，第二个参数为分隔符，并且分隔符会被读取掉 */
        book.id=atoi(token);											//使用atoi()来转换字符串为整型 
        
        token=strtok(NULL,"|");										// 解析书名
        if(token==NULL)continue;
        strncpy(book.title,token,MAX_TITLE-1);						//复制字符串内容 
        
        token=strtok(NULL,"|");										// 解析作者
        if(token==NULL)continue;
        strncpy(book.author,token,MAX_AUTHOR-1);
        
        token=strtok(NULL,"|");										// 解析出版社
        if(token==NULL)continue;
        strncpy(book.publisher, token, MAX_PUBLISHER-1);
        
        token=strtok(NULL,"|");										// 解析分类
        if(token==NULL)continue;
        strncpy(book.category,token,MAX_CATEGORY-1);
        
        token=strtok(NULL,"|");										// 解析出版日期
        if(token==NULL)continue;
        sscanf(token,"%d-%d-%d",&book.year,&book.month,&book.day);	//接着读取剩余内容 
        
        token=strtok(NULL, "|");									// 解析价格
        if(token==NULL) continue;
        book.price=atof(token);										//转换字符串为double类型 
        
        books[*count]=book;											//使用指针来定位 
        (*count)++;
    }fclose(file);return 1;
}//***********************

// 保存管理员数据到文件
int save_admins_to_file(Admin admins[], int count) {				
    FILE *file = fopen(ADMIN_FILE, "w");							//清空原有数据防止重复写入 
    if(file == NULL) return 0;
    
    int i;
    for(i = 0; i < count; i++) {
        char encrypted_pwd[50];
        strcpy(encrypted_pwd, admins[i].password);
        encrypt(encrypted_pwd); 								    // 简单加密
        fprintf(file, "%s|%s\n", admins[i].username, encrypted_pwd);
    }
    fclose(file);
    return 1;
}//***********************

// 从文件加载管理员数据
int load_admins_from_file(Admin admins[], int *count) {
    FILE *file = fopen(ADMIN_FILE, "r");
    if(file == NULL) {
        strcpy(admins[0].username, "admin");
        strcpy(admins[0].password, "admin");
        *count = 1;
        save_admins_to_file(admins, 1);
        return 1;
    }
    
    *count = 0;
    char line[200];
    
    while(fgets(line, sizeof(line), file) && *count < MAX_ADMINS) {
        char *token;
        
        token = strtok(line, "|");
        if(token == NULL) continue;
        strncpy(admins[*count].username, token, 49);
        
        token = strtok(NULL, "|\n");
        if(token == NULL) continue;
        
        // 解密密码
        char decrypted_pwd[50];
        strcpy(decrypted_pwd, token);
        decrypt(decrypted_pwd);
        strcpy(admins[*count].password, decrypted_pwd);
        
        (*count)++;
    }
    fclose(file);
    return 1;
}//*************************

// 自动生成图书ID
int auto_generate_id(Book books[], int count) {
    int max_id = 0;							//书本的最大编号 
    int i;
    for(i=0;i<count;i++) {					//遍历书本数组 
        if(books[i].id>max_id) {				
            max_id=books[i].id;				//找到最大的书本编号 
        }
    }
    return max_id + 1;
}//**************************

// 检查分类是否包含特定分类（支持多个分类，用逗号分隔）
int category_contains(const char *categories, const char *target_category) {
    char copy[MAX_CATEGORY];
    char *token;
    char *context = NULL;
    
    strncpy(copy, categories, MAX_CATEGORY-1);
    copy[MAX_CATEGORY-1] = '\0';
    
    token = strtok_r(copy, ",", &context);
    while(token != NULL) {
        // 去除前后空格
        char trimmed[100];
        int start = 0, end = strlen(token) - 1;
        while(token[start] == ' ') start++;
        while(token[end] == ' ' && end >= 0) end--;
        
        if(end >= start) {
            strncpy(trimmed, token + start, end - start + 1);
            trimmed[end - start + 1] = '\0';
            
            to_lowercase(trimmed);
            
            char lower_target[MAX_CATEGORY];
            strcpy(lower_target, target_category);
            to_lowercase(lower_target);
            
            if(strcmp(trimmed, lower_target) == 0) {
                return 1;
            }
        }
        
        token = strtok_r(NULL, ",", &context);
    }
    return 0;
}//*********************

// 添加图书（管理员用）
int add_book(Book books[], int *count,int is_spaceid,int Vacant_ID) {
    if(*count >= MAX_BOOKS) {					//判断书本总数 
        printf("图书数量已达到上限！\n");return 0;}
    
    Book new_book;										//新书结构体 
    if(is_spaceid==0)new_book.id=auto_generate_id(books, *count);		//调用编号创建函数 
    if(is_spaceid!=0)new_book.id=Vacant_ID;
    printf("\n===== 添加图书 =====\n");					
    printf("图书编号: %d\n", new_book.id);	
    
    name:
    printf("请输入书名: ");								
    fgets(new_book.title,MAX_TITLE,stdin);					//读取一行 
    new_book.title[strcspn(new_book.title, "\n")] = 0;		//移除换行符 
    if(strlen(new_book.title)==0){printf("图书名称不能为空!\n");goto name;}
    
    author:
    printf("请输入作者: ");									
    fgets(new_book.author, MAX_AUTHOR, stdin);				//读取一行 
    new_book.author[strcspn(new_book.author, "\n")] = 0;	//移除换行符 
    if(strlen(new_book.author)==0){printf("作者名称不能为空!\n");goto author;}
    
    
    press:
    printf("请输入出版社: ");
    fgets(new_book.publisher, MAX_PUBLISHER, stdin);		//读取一行
    new_book.publisher[strcspn(new_book.publisher, "\n")] = 0;	//移除换行符
     if(strlen(new_book.publisher)==0){printf("出版社名称不能为空!\n");goto press;}
    
    sort:
    printf("请输入分类(多个分类用逗号分隔,如:文学,科普,技术): ");
    fgets(new_book.category, MAX_CATEGORY, stdin);			//读取一行
    new_book.category[strcspn(new_book.category, "\n")] = 0;	//移除换行符
     if(strlen(new_book.category)==0){printf("分类名称不能为空!\n");goto sort;}
    
    // 验证分类格式（不能只有逗号）
    int valid_category = 0;
    char *ptr = new_book.category;
    while(*ptr) {
        if(!isspace(*ptr) && *ptr != ',') {
            valid_category = 1;
            break;
        }
        ptr++;
    }
    if(!valid_category) {
        printf("分类不能为空或只有逗号!\n");
        goto sort;
    }
    
    // 输入出版日期并验证
    do {
        printf("请输入出版日期(年 月 日,用空格分隔): ");
        if(scanf("%d %d %d", &new_book.year, &new_book.month, &new_book.day) != 3) {		//检查日期是否为整数 
            printf("日期格式错误！\n");
            clear_input_buffer();
            continue;}
        
        if(!is_valid_date(new_book.year, new_book.month, new_book.day)) {					//检查是否为符合现实的日期 
            printf("无效的日期！\n");
            continue;}
        
        if(compare_dates(new_book.year, new_book.month, new_book.day,						//与当前日期比较 
                        current_year, current_month, current_day)>0) {
            printf("出版日期不能超过当前日期(%d-%02d-%02d)！\n",
                   current_year, current_month, current_day);
            continue;}
        
        break;
    } while(1);
    clear_input_buffer();
    
    // 输入价格并验证
    do {
        printf("请输入价格: ");
        if(scanf("%lf",&new_book.price)!=1||new_book.price<0) {				//验证输入数据类型 
            printf("价格无效！请重新输入！\n");								
            clear_input_buffer();											//清除输入缓冲区 
            continue;
        }
        break;
    } while(1);
    clear_input_buffer();
    
    // 插入到正确位置（按ID排序）
    int i=*count-1;
    while(i>=0&&books[i].id>new_book.id) {									//有书本信息并且编号比新书编号大 
        books[i+1]=books[i];												//所有书本编号比新编号大的书本向后移位 
        i--;}																
    books[i+1] = new_book;													//插入新书 
    (*count)++;																//书本总数加一 
    
    if(save_books_to_file(books, *count)) {									//书本信息保存成功的话 
        printf("图书添加成功！\n");
        return 1;
    } else {
        printf("保存文件失败！\n");											//失败的情况 
        return 0;
    }
}//**********************


// 添加或更新图书（管理员用）
int insert_or_update_book(Book books[], int *count) {						
    int id;
    printf("\n请输入图书编号: ");											
    if(scanf("%d", &id) != 1) {												//判断输入是否为整数 
        printf("无效的编号！\n");
        clear_input_buffer();												//清空输入缓冲区 
        return 0;
    }
    clear_input_buffer();
    
    // 查找图书
    int i;
    int found_index = -1;													//初始化标志变量 
    for(i=0;i<*count;i++) {													//遍历图书数组 
        if(books[i].id==id) {
            found_index=i;													//记录找到的图书在数组里面的下标 
            break;
        }
    }
    
    if(found_index != -1) {													//因为图书编号唯一,所以只记录一个索引 
        // 修改现有图书
        printf("找到图书: %s (ID: %d)\n", books[found_index].title, books[found_index].id);
        
        Book updated_book=books[found_index];
        
        printf("请输入新书名(直接回车保持不变): ");
        char input[MAX_TITLE];
    	fgets(input,MAX_TITLE,stdin);										//输入书名 
        input[strcspn(input, "\n")] = 0;									//清除换行符 
        if(strlen(input)>0) {strcpy(updated_book.title, input);}			//如果字符串长度大于零才修改书名 
        
        printf("请输入新作者(直接回车保持不变): ");
        fgets(input, MAX_AUTHOR, stdin);
        input[strcspn(input, "\n")] = 0;
        if(strlen(input) > 0) {
            strcpy(updated_book.author, input);
        }
        
        printf("请输入新出版社(直接回车保持不变): ");
        fgets(input, MAX_PUBLISHER, stdin);
        input[strcspn(input, "\n")] = 0;
        if(strlen(input) > 0) {
            strcpy(updated_book.publisher, input);
        }
        
        printf("请输入新分类(多个分类用逗号分隔,直接回车保持不变): ");
        fgets(input, MAX_CATEGORY, stdin);
        input[strcspn(input, "\n")] = 0;
        if(strlen(input) > 0) {
            // 验证分类格式
            int valid_category = 0;
            char *ptr = input;
            while(*ptr) {
                if(!isspace(*ptr) && *ptr != ',') {
                    valid_category = 1;
                    break;
                }
                ptr++;
            }
            if(valid_category) {
                strcpy(updated_book.category, input);
            } else {
                printf("分类格式无效，保持不变\n");
            }
        }
        
        // 更新出版日期
        char choice;
        printf("是否修改出版日期？(y/n): ");
        scanf("%c", &choice);
        clear_input_buffer();
        
        if(choice=='y'||choice=='Y') {										//判断输入 
            do {
                printf("请输入新出版日期(年 月 日,用空格分隔): ");
                if(scanf("%d %d %d", &updated_book.year, &updated_book.month, &updated_book.day) != 3) {	//如果输入不符合 
                    printf("日期格式错误！\n");
                    clear_input_buffer();
                    continue;
                }
                
                if(!is_valid_date(updated_book.year, updated_book.month, updated_book.day)) {				
                    printf("无效的日期！\n");
                    continue;
                }
                
                if(compare_dates(updated_book.year, updated_book.month, updated_book.day,
                                current_year, current_month, current_day) > 0) {
                    printf("出版日期不能超过当前日期！\n");
                    continue;
                }
                
                break;
            } while(1);
            clear_input_buffer();
        }
        
        // 更新价格
        printf("是否修改价格？(y/n): ");
        scanf("%c",&choice);
        clear_input_buffer();
        
        if(choice=='y'||choice=='Y') {
            do {
                printf("请输入新价格: ");
                if(scanf("%lf",&updated_book.price)!=1||updated_book.price < 0) {
                    printf("价格无效！请重新输入。\n");
                    clear_input_buffer();
                    continue;
                }
                break;
            } while(1);
            clear_input_buffer();
        }
        
        books[found_index]=updated_book;													//更新书本信息 
        printf("图书信息更新成功！\n");
    } else {
        // 添加新图书
        printf("未找到该编号的图书\n");
        add_book(books, count,1,books[found_index].id);																//调用添加书本函数 
        return 1;
    }
    
    // 重新排序（按ID）
    sort_books(books, *count, SORT_BY_ID,SORT_UP);													//调用ID分类函数 
    save_books_to_file(books, *count);														//保存信息 
    
    return 1;
}//***********************

// 通用查询图书函数（支持多种查询条件）
int search_books(Book books[], int count, int search_type, const char *search_str, 
                 double min_price, double max_price, int indices[]) {				
    
    int found_count = 0;																	//寻找计数器(有几个符合要求的书) 
    char lower_search[MAX_TITLE];															//将搜索词转换成小写 
    char lower_field[MAX_TITLE];															//将字段也转换成小写 
    
    if(search_str != NULL && strlen(search_str) > 0) {
        strcpy(lower_search, search_str);
        to_lowercase(lower_search);
    }
    
    int i;
    for(i=0;i<count;i++) {
        int match = 0;
        
        switch(search_type) {
            case 1: // 按书名
                strcpy(lower_field, books[i].title);
                to_lowercase(lower_field);
                if(search_str != NULL && strlen(search_str) > 0 && 
                   strstr(lower_field, lower_search) != NULL) {
                    match = 1;
                }
                break;
                
            case 2: // 按作者
                strcpy(lower_field, books[i].author);
                to_lowercase(lower_field);
                if(search_str != NULL && strlen(search_str) > 0 && 
                   strstr(lower_field, lower_search) != NULL) {
                    match = 1;
                }
                break;
                
            case 3: // 按出版社
                strcpy(lower_field, books[i].publisher);
                to_lowercase(lower_field);
                if(search_str != NULL && strlen(search_str) > 0 && 
                   strstr(lower_field, lower_search) != NULL) {
                    match = 1;
                }
                break;
                
            case 4: // 按分类
                if(search_str != NULL && strlen(search_str) > 0) {
                    char lower_category_search[MAX_CATEGORY];
                    strcpy(lower_category_search, search_str);
                    to_lowercase(lower_category_search);
                    
                    if(category_contains(books[i].category, lower_category_search)) {
                        match = 1;
                    }
                }
                break;
                
            case 5: // 按价格区间
                if(books[i].price >= min_price && books[i].price <= max_price) {
                    match = 1;
                }
                break;
        }
        
        if(match) {
            indices[found_count++] = i;														//存储下标 
        }
    }
    return found_count;																	//返回找到的数量 
}//**********************

// 修改图书信息
void modify_book(Book books[], int count) {
    char title[MAX_TITLE];
    printf("\n请输入要修改的图书书名: ");
    fgets(title,MAX_TITLE,stdin);
    title[strcspn(title,"\n")]=0;
    
    if(strlen(title)==0) {
        printf("书名不能为空！\n");
        return;
    }
    
    int indices[MAX_BOOKS];
    int found_count=search_books(books,count,1,title,0.0,0.0,indices);							//寻找同名图书 
    
    if(found_count==0) {
        printf("未找到书名为'%s'的图书。\n",title);
        return;
    }
    
    printf("\n===== 找到 %d 本同名或相似图书 =====\n", found_count);
    int i;
    for(i=0;i<found_count;i++) {															//输出全部符合要求的图书信息 
        Book book=books[indices[i]];
        printf("%d. [ID: %d] %s - %s (%s出版社, %d年)\n",
               i+1,book.id,book.title,book.author,
               book.publisher,book.year);
    }
    
    if(found_count==1) {	
        printf("只有一本匹配的图书，直接修改。\n");
        // 直接修改
        Book *book=&books[indices[0]];														//创建新的结构体指针 
        
        printf("\n修改图书: %s (ID: %d)\n",book->title,book->id);
        
        printf("请输入新书名(直接回车保持不变): ");
        char input[MAX_TITLE];
        fgets(input,MAX_TITLE,stdin);
        input[strcspn(input,"\n")]=0;
        if(strlen(input)>0){
            strcpy(book->title,input);
        }
        
        printf("请输入新作者(直接回车保持不变): ");
        fgets(input, MAX_AUTHOR, stdin);
        input[strcspn(input, "\n")] = 0;
        if(strlen(input) > 0) {
            strcpy(book->author, input);
        }
        
        printf("请输入新出版社(直接回车保持不变): ");
        fgets(input, MAX_PUBLISHER, stdin);
        input[strcspn(input, "\n")] = 0;
        if(strlen(input) > 0) {
            strcpy(book->publisher, input);
        }
        
        printf("请输入新分类(多个分类用逗号分隔,直接回车保持不变): ");
        fgets(input, MAX_CATEGORY, stdin);
        input[strcspn(input, "\n")] = 0;
        if(strlen(input) > 0) {
            // 验证分类格式
            int valid_category = 0;
            char *ptr = input;
            while(*ptr) {
                if(!isspace(*ptr) && *ptr != ',') {
                    valid_category = 1;
                    break;
                }
                ptr++;
            }
            if(valid_category) {
                strcpy(book->category, input);
            } else {
                printf("分类格式无效，保持不变\n");
            }
        }
        
        // 修改出版日期
        char choice;
        printf("是否修改出版日期？(y/n): ");
        scanf("%c", &choice);
        clear_input_buffer();
        
        if(choice=='y'||choice=='Y') {
            do {
                printf("请输入新出版日期(年 月 日,用空格分隔): ");
                if(scanf("%d %d %d", &book->year,&book->month,&book->day)!=3){
                    printf("日期格式错误！\n");
                    clear_input_buffer();
                    continue;
                }
                if(!is_valid_date(book->year, book->month, book->day)) {
                    printf("无效的日期！\n");
                    continue;
                }
                if(compare_dates(book->year, book->month, book->day,
                                current_year, current_month, current_day) > 0) {
                    printf("出版日期不能超过当前日期！\n");
                    continue;
                }
                break;
            } while(1);
            clear_input_buffer();
        }
        
        // 修改价格
        printf("是否修改价格？(y/n): ");
        scanf("%c",&choice);
        clear_input_buffer();
        
        if(choice=='y'||choice=='Y') {
            do {
                printf("请输入新价格: ");
                if(scanf("%lf",&book->price)!=1||book->price<0) {
                    printf("价格无效！请重新输入。\n");
                    clear_input_buffer();
                    continue;
                }
                break;
            } while(1);
            clear_input_buffer();
        }
        
        printf("图书信息修改成功！\n");
    } else {															//如果found！=1即不只一本图书 
        // 多本同名图书，让用户选择
        int choice;
        do {
            printf("请选择要修改的图书编号(1-%d, 输入0取消): ",found_count);
            choice=get_choice(0,found_count);
            
            if(choice==0) {
                printf("操作取消。\n");
                return;
            }
        }while(choice<0||choice>found_count);							//如果输入不符合要求 就一直循环 
        
        Book *book=&books[indices[choice-1]];							//复制选择的下标的那本书 
        
        printf("\n修改图书: %s (ID: %d)\n",book->title,book->id);
        
        printf("请输入新书名(直接回车保持不变): ");
        char input[MAX_TITLE];
        fgets(input, MAX_TITLE, stdin);
        input[strcspn(input, "\n")] = 0;
        if(strlen(input) > 0) {
            strcpy(book->title, input);
        }
        
        printf("请输入新作者(直接回车保持不变): ");
        fgets(input, MAX_AUTHOR, stdin);
        input[strcspn(input, "\n")] = 0;
        if(strlen(input) > 0) {
            strcpy(book->author, input);
        }
        
        printf("请输入新出版社(直接回车保持不变): ");
        fgets(input, MAX_PUBLISHER, stdin);
        input[strcspn(input, "\n")] = 0;
        if(strlen(input) > 0) {
            strcpy(book->publisher, input);
        }
        
        printf("请输入新分类(多个分类用逗号分隔,直接回车保持不变): ");
        fgets(input, MAX_CATEGORY, stdin);
        input[strcspn(input, "\n")] = 0;
        if(strlen(input) > 0) {
            // 验证分类格式
            int valid_category = 0;
            char *ptr = input;
            while(*ptr) {
                if(!isspace(*ptr) && *ptr != ',') {
                    valid_category = 1;
                    break;
                }
                ptr++;
            }
            if(valid_category) {
                strcpy(book->category, input);
            } else {
                printf("分类格式无效，保持不变\n");
            }
        }
        
        // 修改出版日期
        char ch;
        printf("是否修改出版日期？(y/n): ");
        scanf("%c", &ch);
        clear_input_buffer();
        
        if(ch == 'y' || ch == 'Y') {
            do {
                printf("请输入新出版日期(年 月 日,用空格分隔): ");
                if(scanf("%d %d %d", &book->year, &book->month, &book->day) != 3) {
                    printf("日期格式错误！\n");
                    clear_input_buffer();
                    continue;
                }
                
                if(!is_valid_date(book->year, book->month, book->day)) {
                    printf("无效的日期！\n");
                    continue;
                }
                
                if(compare_dates(book->year, book->month, book->day,
                                current_year, current_month, current_day) > 0) {
                    printf("出版日期不能超过当前日期！\n");
                    continue;
                }
                
                break;
            } while(1);
            clear_input_buffer();
        }
        
        // 修改价格
        printf("是否修改价格？(y/n): ");
        scanf("%c", &ch);
        clear_input_buffer();
        
        if(ch == 'y' || ch == 'Y') {
            do {
                printf("请输入新价格: ");
                if(scanf("%lf", &book->price) != 1 || book->price < 0) {
                    printf("价格无效！请重新输入。\n");
                    clear_input_buffer();
                    continue;
                }
                break;
            } while(1);
            clear_input_buffer();
        }
        
        printf("图书信息修改成功！\n");
    }
    
    save_books_to_file(books, count);
}//*******************


// 删除图书
void delete_book(Book books[], int *count) {											
    int id;
    printf("\n请输入要删除的图书编号: ");
    if(scanf("%d",&id) != 1) {
        printf("无效的编号！\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();
    
    int i;
    int found_index=-1;
    for(i=0;i<*count;i++) {
        if(books[i].id==id) {
            found_index=i;
            break;
        }
    }
    
    if(found_index==-1) {
        printf("未找到编号为%d的图书。\n", id);
        return;
    }
    
    printf("找到图书: %s (作者: %s)\n", books[found_index].title, books[found_index].author);
    printf("确认删除？(y/n): ");
    
    char choice;
    scanf("%c", &choice);
    clear_input_buffer();
    
    if(choice =='y'||choice=='Y') {
        for(i = found_index; i < *count - 1; i++) { 											//后面的所有图书信息前移 
            books[i] = books[i+1];
        }
        (*count)--;																				//图书总数减一 
        
        if(save_books_to_file(books,*count)) {
            printf("图书删除成功！\n");
        } else {
            printf("保存文件失败！\n");
        }
    }else{
        printf("操作取消。\n");
    }
}//*******************

// 排序比较函数
int compare_books(const void *a, const void *b, SortType type,SortRank rank) {								//比较a和b的顺序 
    Book *book1 = (Book *)a;
    Book *book2 = (Book *)b;
    
    switch(rank){
        case SORT_DOWN:goto down;
        case SORT_UP:goto up;
        default : return 0;
    }
    down:
    switch(type) {
        case SORT_BY_ID:																		//枚举类型 SORT_BY_ID=1;
            return book2->id-book1->id;
        case SORT_BY_TITLE:																		//SORT_BY_TITLE=2;
            return strcmp(book2->title,book1->title);
        case SORT_BY_AUTHOR:
            return strcmp(book2->author, book1->author);
        case SORT_BY_PUBLISHER:
            return strcmp(book2->publisher, book1->publisher);
        case SORT_BY_DATE:
            return compare_dates(book2->year, book2->month, book2->day,
                                book1->year, book1->month, book1->day);
        case SORT_BY_PRICE:
            if(book2->price<book1->price) return -1;
            if(book2->price>book1->price) return 1;
            return 0;
        default:
            return 0;
    }

    up:
    switch(type) {
        case SORT_BY_ID:																		//枚举类型 SORT_BY_ID=1;
            return book1->id-book2->id;
        case SORT_BY_TITLE:																		//SORT_BY_TITLE=2;
            return strcmp(book1->title,book2->title);
        case SORT_BY_AUTHOR:
            return strcmp(book1->author, book2->author);
        case SORT_BY_PUBLISHER:
            return strcmp(book1->publisher, book2->publisher);
        case SORT_BY_DATE:
            return compare_dates(book1->year, book1->month, book1->day,
                                book2->year, book2->month, book2->day);
        case SORT_BY_PRICE:
            if(book1->price<book2->price) return -1;
            if(book1->price>book2->price) return 1;
            return 0;
        default:
            return 0;
    }
}//***********************

// 排序函数
void sort_books(Book books[],int count,SortType type,SortRank rank) {
    if(count<=1)return;
    // 使用冒泡排序
    int i,j;
    Book temp;
    for(i=0;i<count-1;i++) {
        for(j=0;j<count-1-i;j++) {
            if(compare_books(&books[j],&books[j+1],type,rank)>0){									//将book[j]后移 
                temp=books[j];
                books[j]=books[j+1];
                books[j+1]=temp;
            }
        }
    }
}//******************

// 按分类浏览图书（支持多分类）
void browse_books_by_category(Book books[],int count) {
    if(count==0) {
        printf("暂无图书数据。\n");
        return;
    }
    int i,j,k,found=0;
    // 收集所有分类（考虑多分类情况）
    char categories[MAX_BOOKS*5][MAX_CATEGORY];													//二维数组将分类名称信息存储 
    int category_count=0;
    
    for(i=0;i<count;i++) {
        // 解析分类字符串（支持逗号分隔）
        char copy[MAX_CATEGORY];
        char *token;
        char *context = NULL;
        
        strncpy(copy, books[i].category, MAX_CATEGORY-1);
        copy[MAX_CATEGORY-1] = '\0';
        
        token = strtok_r(copy, ",", &context);
        while(token != NULL) {
            // 去除前后空格
            char trimmed[MAX_CATEGORY];
            int start = 0, end = strlen(token) - 1;
            while(token[start] == ' ') start++;
            while(token[end] == ' ' && end >= 0) end--;
            
            if(end >= start) {
                strncpy(trimmed, token + start, end - start + 1);
                trimmed[end - start + 1] = '\0';
                
                // 检查是否已存在
                found = 0;
                for(j=0;j<category_count;j++) {
                    if(strcmp(trimmed,categories[j])==0){										//比较已经存在的分类名称 
                        found=1;
                        break;
                    }
                }
                
                if(!found){																				//如果分类名称不同 
                    strcpy(categories[category_count],trimmed);
                    category_count++;																	//存储新的分类 
                }
            }
            
            token = strtok_r(NULL, ",", &context);
        }
    }
    
    
    printf("\n===== 图书分类浏览 =====\n");// 显示分类菜单
    printf("0.所有分类\n");
    for(i=0;i<category_count;i++) {
        printf("%d. %s\n",i+1,categories[i]);
    }
    
    int choice=get_choice(0,category_count);
    
    printf("\n===== 图书列表 =====\n");
    printf("编号\t\t书名\t\t\t作者\t\t\t\t出版社\t\t\t\t出版日期\t\t价格\t\t\t分类\n");
    printf("------------------------------------------------------------------------------------------------------------------------------------------------------\n");
    
    for(i=0;i<count;i++) {
        if(choice == 0) {
            // 显示所有图书
            printf("%d\t%-20s\t\t%-20s\t%-20s\t\t%d-%02d-%02d\t\t%.2lf\t\t%s\n",
                   books[i].id,
                   books[i].title,
                   books[i].author,
                   books[i].publisher,
                   books[i].year, books[i].month, books[i].day,
                   books[i].price,
                   books[i].category);
        } else {
            // 检查图书是否属于选择的分类
            char copy[MAX_CATEGORY];
            char *token;
            char *context = NULL;
            int in_category = 0;
            
            strncpy(copy, books[i].category, MAX_CATEGORY-1);
            copy[MAX_CATEGORY-1] = '\0';
            
            token = strtok_r(copy, ",", &context);
            while(token != NULL) {
                // 去除前后空格
                char trimmed[MAX_CATEGORY];
                int start = 0, end = strlen(token) - 1;
                while(token[start] == ' ') start++;
                while(token[end] == ' ' && end >= 0) end--;
                
                if(end >= start) {
                    strncpy(trimmed, token + start, end - start + 1);
                    trimmed[end - start + 1] = '\0';
                    
                    if(strcmp(trimmed, categories[choice-1]) == 0) {
                        in_category = 1;
                        break;
                    }
                }
                
                token = strtok_r(NULL, ",", &context);
            }
            
            if(in_category) {
                printf("%d\t%-20s\t\t%-20s\t%-20s\t\t%d-%02d-%02d\t\t%.2lf\t\t%s\n",
                       books[i].id,
                       books[i].title,
                       books[i].author,
                       books[i].publisher,
                       books[i].year, books[i].month, books[i].day,
                       books[i].price,
                       books[i].category);
            }
        }
    }
}//*******************


// 显示所有图书
void display_all_books(Book books[], int count) {
    if(count == 0) {
        printf("暂无图书数据。\n");
        return;
    }
    int i;
    printf("\n===== 所有图书 (%d本) =====\n", count);
    printf("编号\t\t书名\t\t\t作者\t\t\t\t出版社\t\t\t\t出版日期\t\t价格\t\t\t分类\n");
    printf("------------------------------------------------------------------------------------------------------------------------------------------------------\n");
    
    
    for(i=0;i<count;i++) {
        printf("%d\t%-20s\t\t%-20s\t%-20s\t\t%d-%02d-%02d\t\t%.2lf\t\t%s\n",
               books[i].id,
               books[i].title,
               books[i].author,
               books[i].publisher,
               books[i].year, books[i].month, books[i].day,
               books[i].price,
               books[i].category);
    }
}//******************

// 管理员登录
int admin_login(Admin admins[], int admin_count) {
    char username[50],password[50];
    printf("\n===== 管理员登录 =====\n");
    int attempts=3;																					//三次尝试机会 
    while(attempts>0) {
        printf("用户名: ");
        fgets(username,50,stdin);
        username[strcspn(username,"\n")]=0;
        
        printf("密码: ");
        fgets(password,50,stdin);
        password[strcspn(password,"\n")]=0;
        
        int i;
        for(i=0;i<admin_count;i++){
            if(strcmp(admins[i].username,username)==0&&strcmp(admins[i].password,password)==0){
                printf("登录成功！欢迎，%s\n",username);
                return i;}} 																			// 返回管理员索引
        attempts--;
        if(attempts>0) {
            printf("用户名或密码错误，还剩%d次尝试机会。\n",attempts);}}
    printf("登录失败！\n");
    return -1;
}//**********************

// 添加管理员账户
void add_admin_account(Admin admins[], int *admin_count) {
    if(*admin_count >= MAX_ADMINS) {
        printf("管理员数量已达上限！\n");
        return;}
    printf("\n===== 添加管理员账户 =====\n");
    Admin new_admin;
    
    printf("请输入新用户名: ");
    fgets(new_admin.username,50,stdin);
    new_admin.username[strcspn(new_admin.username,"\n")]=0;
    
    
    int i;
    for(i=0;i<*admin_count;i++) {																		// 检查用户名是否已存在
        if(strcmp(admins[i].username, new_admin.username)==0){
            printf("用户名已存在！\n");
            return;
        }
    }
    
    printf("请输入密码: ");
    fgets(new_admin.password,50,stdin);
    new_admin.password[strcspn(new_admin.password,"\n")]=0;
    
    admins[*admin_count]=new_admin;
    (*admin_count)++;
    
    if(save_admins_to_file(admins,*admin_count)) {
        printf("管理员账户添加成功！\n");
    } else {
        printf("保存文件失败！\n");
    }
}//************************

// 修改管理员密码
void change_admin_password(Admin admins[], int admin_count, int admin_index) {
    printf("\n===== 修改密码 =====\n");
    
    char old_password[50];
    char new_password[50];
    char confirm_password[50];
    
    printf("请输入当前密码: ");
    fgets(old_password, 50, stdin);
    old_password[strcspn(old_password, "\n")] = 0;
    
    if(strcmp(admins[admin_index].password, old_password) != 0) {
        printf("当前密码错误！\n");
        return;
    }
    
    printf("请输入新密码: ");
    fgets(new_password,50,stdin);
    new_password[strcspn(new_password, "\n")]=0;
    
    printf("请确认新密码: ");
    fgets(confirm_password,50,stdin);
    confirm_password[strcspn(confirm_password,"\n")] = 0;
    
    if(strcmp(new_password,confirm_password)!=0) {
        printf("两次输入的密码不一致！\n");
        return;
    }
    
    strcpy(admins[admin_index].password,new_password);
    
    if(save_admins_to_file(admins, admin_count)) {
        printf("密码修改成功！\n");
    } else {
        printf("保存文件失败！\n");
    }
}//******************

// 验证日期是否有效
int is_valid_date(int year, int month, int day) {
    if(year<1800||year>current_year+10)return 0;
    if(month<1||month>12) return 0;
    
    int days_in_month;
    switch(month) {
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            days_in_month=31;
            break;
        case 4: case 6: case 9: case 11:
            days_in_month=30;
            break;
        case 2:
            if((year%4==0&&year%100!=0)||(year%400==0))														// 检查闰年
                days_in_month=29;
            else
                days_in_month=28;
            break;
        default:
            return 0;
    }
    
    return day>=1&&day<=days_in_month;
}//***********************

// 比较两个日期
int compare_dates(int y1, int m1, int d1, int y2, int m2, int d2) {
    if(y1!=y2)return y1-y2;
    if(m1!=m2)return m1-m2;
    return d1-d2;
}//******************

// 清空输入缓冲区
void clear_input_buffer() {
    int c;
    while((c=getchar())!='\n'&&c!=EOF);
}//*****************

// 获取用户选择
int get_choice(int min, int max) {
    int choice;
    char input[100];
    while(1) {
        fgets(input,sizeof(input),stdin);
        if(sscanf(input,"%d",&choice)==1) {														//使用sscanf来获得更高的安全性 
            if(choice>=min&&choice<=max) {
                return choice;
            }
        }
        printf("无效选择，请重新输入。\n");
    }
}//******************

// 转换为小写
void to_lowercase(char *str) {
    int i;
    for(i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}//*******************

// 学生菜单
void student_menu(Book books[], int *book_count) {
    int choice;
    
    do {
        printf("\n------- 学生菜单 ---------\n");
        printf("--1. 查询图书           --\n");
        printf("--2. 浏览图书(按分类)   --\n");
        printf("--3. 浏览所有图书       --\n");
        printf("--4. 排序显示图书       --\n");
        printf("--0. 返回上级菜单       --\n");
        printf("--------------------------\n");
        
        choice = get_choice(0, 4);
        
        switch(choice) {
            case 1: {
                int search_type;
                char search_str[200];
                double min_price = 0.0, max_price = 0.0;
                int indices[MAX_BOOKS];
                int found_count = 0;
                
                printf("\n====== 查询图书 ======\n");
                printf("==1. 按书名查询     ==\n");
                printf("==2. 按作者查询     ==\n");
                printf("==3. 按出版社查询   ==\n");
                printf("==4. 按分类查询     ==\n");
                printf("==5. 按价格区间查询 ==\n");
                printf("==0. 返回            ==\n");
                printf("======================\n");
                printf("请选择查询方式: ");
                
                search_type = get_choice(0, 5);
                if(search_type==0)break;
//                clear_input_buffer();
                
                if(search_type >= 1 && search_type <= 4) {
                    printf("请输入查询关键词: ");
                    fgets(search_str, sizeof(search_str), stdin);
                    search_str[strcspn(search_str, "\n")] = 0;
                    
                    found_count = search_books(books, *book_count, search_type, search_str, 0.0, 0.0, indices);
                } else if(search_type == 5) {
                    // 价格区间查询
                    do {
                        printf("请输入最低价格: ");
                        if(scanf("%lf", &min_price) != 1 || min_price < 0) {
                            printf("价格无效！请重新输入。\n");
                            clear_input_buffer();
                            continue;
                        }
                        break;
                    } while(1);
                    clear_input_buffer();
                    
                    do {
                        printf("请输入最高价格: ");
                        if(scanf("%lf", &max_price) != 1 || max_price < 0) {
                            printf("价格无效！请重新输入。\n");
                            clear_input_buffer();
                            continue;
                        }
                        if(max_price < min_price) {
                            printf("最高价格不能低于最低价格！\n");
                            continue;
                        }
                        break;
                    } while(1);
                    clear_input_buffer();
                    
                    found_count = search_books(books, *book_count, search_type, NULL, min_price, max_price, indices);
                }
                
                if(found_count == 0) {
                    printf("未找到符合条件的图书。\n");
                } else {
                    printf("\n===== 找到 %d 本图书 =====\n", found_count);
                    printf("编号\t\t书名\t\t\t作者\t\t\t\t出版社\t\t\t\t出版日期\t\t价格\t\t\t分类\n");
   					 printf("------------------------------------------------------------------------------------------------------------------------------------------------------\n");
                    int i;
                    for(i = 0; i < found_count; i++) {
                        Book book = books[indices[i]];
                        printf("%d\t%-20s\t\t%-20s\t%-20s\t\t%d-%02d-%02d\t\t%.2lf\t\t%s\n",
                               book.id, book.title, book.author,
                               book.publisher, book.year, book.month, book.day,
                               book.price, book.category);
                    }
                }
                break;
            }
            case 2:
                browse_books_by_category(books, *book_count);
                break;
            case 3:
                display_all_books(books, *book_count);
                break;
            case 4: {
                
                printf("\n---------- 排序方式 ------------\n");
                printf("--1. 按图书编号排序           --\n");
                printf("--2. 按书名排序               --\n");
                printf("--3. 按作者排序               --\n");
                printf("--4. 按出版社排序             --\n");
                printf("--5. 按出版时间排序           --\n");
                printf("--6. 按价格排序               --\n");
                printf("--0. 返回                     --\n");
                printf("--------------------------------\n");
                
                int sort_choice = get_choice(1, 6);
                if(sort_choice==0)break;
                printf("\n---------- 排序方式 ------------\n");
                printf("--1.降序                      --\n");
                printf("--2.升序                      --\n");
                printf("--------------------------------\n");
                int sort_up_down=get_choice(1,2);
                sort_books(books, *book_count, sort_choice,sort_up_down);
                display_all_books(books, *book_count);
                break;
            }
            case 0:
                printf("返回上级菜单。\n");
                break;
        }
    } while(choice != 0);
}//******************


// 管理员菜单
void admin_menu(Book books[], int *book_count, Admin admins[], int *admin_count, int admin_index) {
    int choice;
    
    do {
        printf("\n--------管理员菜单----------\n");
        printf("--1. 批量录入图书         --\n");
        printf("--2. 添加/修改图书        --\n");
        printf("--3. 查询图书             --\n");
        printf("--4. 修改图书             --\n");
        printf("--5. 删除图书             --\n");
        printf("--6. 排序图书             --\n");
        printf("--7. 浏览图书             --\n");
        printf("**8. 添加管理员账户       **\n");
        printf("--9. 修改当前账户密码     --\n");
        printf("--0. 退出登录             --\n");
        printf("----------------------------\n");
        
        choice = get_choice(0, 9);
        
        switch(choice) {
            case 1:
                add_books(books, book_count);
                break;
            case 2:
                insert_or_update_book(books, book_count);
                break;
            case 3: {
                int search_type;
                char search_str[200];
                double min_price = 0.0, max_price = 0.0;
                int indices[MAX_BOOKS];
                int found_count = 0;
                
                printf("\n====== 查询图书 ======\n");
                printf("==1. 按书名查询     ==\n");
                printf("==2. 按作者查询     ==\n");
                printf("==3. 按出版社查询   ==\n");
                printf("==4. 按分类查询     ==\n");
                printf("==5. 按价格区间查询 ==\n");
                printf("==0. 返回           ==\n");
                printf("======================\n");
                printf("请选择查询方式: ");
                 
                search_type = get_choice(0, 5);
                if(search_type==0)break;
                
                if(search_type >= 1 && search_type <= 4) {
                    printf("请输入查询关键词: ");
                    fgets(search_str, sizeof(search_str), stdin);
                    search_str[strcspn(search_str, "\n")] = 0;
                    
                    found_count = search_books(books, *book_count, search_type, search_str, 0.0, 0.0, indices);
                } else if(search_type == 5) {
                    // 价格区间查询
                    do {
                        printf("请输入最低价格: ");
                        if(scanf("%lf", &min_price) != 1 || min_price < 0) {
                            printf("价格无效！请重新输入。\n");
                            clear_input_buffer();
                            continue;
                        }
                        break;
                    } while(1);
                    clear_input_buffer();
                    
                    do {
                        printf("请输入最高价格: ");
                        if(scanf("%lf", &max_price) != 1 || max_price < 0) {
                            printf("价格无效！请重新输入。\n");
                            clear_input_buffer();
                            continue;
                        }
                        if(max_price < min_price) {
                            printf("最高价格不能低于最低价格！\n");
                            continue;
                        }
                        break;
                    } while(1);
                    clear_input_buffer();
                    
                    found_count = search_books(books, *book_count, search_type, NULL, min_price, max_price, indices);
                }
                
                if(found_count == 0) {
                    printf("未找到符合条件的图书。\n");
                } else {
                    printf("\n===== 找到 %d 本图书 =====\n", found_count);
                    printf("编号\t\t书名\t\t\t作者\t\t\t\t出版社\t\t\t\t出版日期\t\t价格\t\t\t分类\n");
   					 printf("------------------------------------------------------------------------------------------------------------------------------------------------------\n");
                    
                    int i;
                    for(i = 0; i < found_count; i++) {
                        Book book = books[indices[i]];
                        printf("%d\t%-20s\t\t%-20s\t%-20s\t\t%d-%02d-%02d\t\t%.2lf\t\t%s\n",
                               book.id, book.title, book.author,
                               book.publisher, book.year, book.month, book.day,
                               book.price, book.category);
                    }
                }
                break;
            }
            case 4:
                modify_book(books, *book_count);
                break;
            case 5:
                delete_book(books, book_count);
                break;
            case 6: {
                printf("\n===== 排序方式 =====\n");
                printf("1. 按图书编号排序\n");
                printf("2. 按书名排序\n");
                printf("3. 按作者排序\n");
                printf("4. 按出版社排序\n");
                printf("5. 按出版时间排序\n");
                printf("6. 按价格排序\n");
                
                int sort_choice = get_choice(1, 6);
                printf("\n---------- 排序方式 ------------\n");
                printf("--1.降序                      --\n");
                printf("--2.升序                      --\n");
                printf("--------------------------------\n");
                int sort_up_down=get_choice(1,2);
                sort_books(books, *book_count, sort_choice,sort_up_down);
                save_books_to_file(books, *book_count);
                printf("排序完成并已保存！\n");
                break;
            }
            case 7:
                printf("\n====== 排序方式 ======\n");
                printf("==1. 按图书编号排序 ==\n");
                printf("==2. 按书名排序     ==\n");
                printf("==3. 按作者排序     ==\n");
                printf("==4. 按出版社排序   ==\n");
                printf("==5. 按出版时间排序 ==\n");
                printf("==6. 按价格排序     ==\n");
                printf("======================\n");
                
                int sort_choice = get_choice(1, 6);
                printf("\n---------- 排序方式 ------------\n");
                printf("--1.降序                      --\n");
                printf("--2.升序                      --\n");
                printf("--------------------------------\n");
                int sort_up_down=get_choice(1,2);
                sort_books(books, *book_count, sort_choice,sort_up_down);
                save_books_to_file(books, *book_count);
                
                browse_books_by_category(books, *book_count);							//浏览图书 
                break;
            case 8:
                add_admin_account(admins, admin_count);
                break;
            case 9:
                change_admin_password(admins, *admin_count, admin_index);
                break;
            case 0:
                printf("退出登录。\n");
                break;
        }
    } while(choice != 0);
}//******************

// 加密：每个字符加1
void encrypt(char *str) {
    int i;
    for(i=0;str[i]!='\0';i++) {
        str[i] = str[i] + 1;  // 每个字符的ASCII码加1
    }
}//****************

// 解密: 每个字符减1
void decrypt(char *str) {
    int i;
    for(i=0;str[i]!='\0';i++) {
        str[i]=str[i]-1;  // 每个字符的ASCII码减1
    }
}//*********************

