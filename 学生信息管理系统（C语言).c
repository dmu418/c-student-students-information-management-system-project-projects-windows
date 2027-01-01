#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct student{
	int id;
	char name[100];
	double score[2];	
};

void inputstudent(int n,struct student*p);
void outputstudent(int n,struct student*p);
void savestudent(int n,struct student*p);
void loadstudent(int n,struct student *load);

int main(){
	struct student p[100];
	struct student load[1];
	int n=0;
	double w=0;     //这里使用double声明，是因为用户可能输入小数，必须接收用户输入的小数，然后再予以排除，并告知用户输入违规。
	puts("本程序每一次运行，仅支持固定数目的学生人数（如需变动人数，请关闭程序，再重新运行），请输入这个固定人数(范围1~100):");
	scanf("%lf",&w);
	getchar();
	if(w>100||w<1) {
		puts("输入违规，已为您暂停服务");
		puts("按回车结束程序。");
		getchar(); 
		exit(10091);  
	}
	if(w!=(long long)w){
	    puts("输入违规，已为您暂停服务。");
	    puts("按回车结束程序。");
		getchar(); 
		exit(10092); 
	}
	n=w;
	
	while(1){
   
  	double choice=0;    //这里使用double声明，是因为用户可能输入小数，必须接收用户输入的小数，然后再予以排除，并告知用户输入违规。
	    puts("输入选项前的数字，并按下回车键。\n"); 
	    puts("1-将学生信息输入结构体数组一号（注意将结构体数组的学生信息导入文件，再重新选择该选项，否则结构体内残余信息将被清空）");   
	    puts("2-将结构体数组一号的学生信息注入自定义新建文件（不要自定义已存在的文件，否则已存在文件里的内容将被清空）");
	    puts("3-将自定义已存在文件的信息部分导入结构体数组二号，并输出到屏幕上（同理，此操作会清空结构体二号内的残余信息）"); 
	    puts("4-退出程序"); 
	    scanf("%lf",&choice);
	    getchar();
	    if(choice!=1&&choice!=2&&choice!=3&&choice!=4){
			puts("输入违规，已为您暂停服务。");
			puts("按回车结束程序。");
			getchar();
			exit(10087); 		
		}
	    if(choice!=(long long)choice){
	    	puts("输入违规，已为您暂停服务。");
	    	puts("按回车结束程序。");
			getchar(); 
			exit(10086); 
		}
		
		
	    switch((long long)choice){
	    	
		    case 1:{
		    /*	struct student *p=NULL;
		    	p=malloc(sizeof(struct student)*n);
		    	if(p==NULL){
		    		puts("内存分配失败。");
		    		exit(10088);
				}          */
		    	inputstudent(n,p);
		    //	free(p);		    	
				break;
			}
			
			case 2:{
				savestudent(n,p);
				break;
			}
			
			case 3:{
				loadstudent(n,load);
				outputstudent(1,load);
				break;
				
			}	
			case 4:{
				break;
			}	
			
		}	
		if(choice==4){
			break;
		}
    }
	return 0;
}

void inputstudent(int n,struct student*p){
	printf("请输入%d名学生的信息：\n",n);
	int i=0;
	for(i=0;i<n;i++){
		int j=0,k=0;
		char *error1=NULL;
		printf("输入第%d名学生的信息：\n",i+1);
		puts("请输入学号:");
		scanf("%d",&p[i].id);
		getchar();
		puts("请输入姓名：");
		error1=fgets(p[i].name,100,stdin);
		if(error1==NULL){
			puts("inputstudent处，fgets异常");
			puts("按回车结束程序。");
			getchar();
			exit(1); 
		}
		for(j=0;j<100;j++){
			if('\n'==p[i].name[j]){	
			p[i].name[j]=0;
			break;
	    	}			
		}
		puts("请输入两门课的成绩：");
		for(k=0;k<2;k++){
			scanf("%lf",&p[i].score[k]);
			getchar();
		} 
	}
}
	
	void outputstudent(int n,struct student*p){
		int i=0;
		for(i=0;i<n;i++){
			printf("现在输出第%d个学生的信息:\n",i+1);
			printf("学号：%d   姓名：%s   第一门成绩：%f   第二门成绩：%f   \n",p[i].id,p[i].name,p[i].score[0],p[i].score[1]);	
		}
    }
	void savestudent(int n,struct student*p){
		FILE *fp=NULL;
		char filename[100];
		int error2=0,error3=0;
		puts("你想把结构体数组里面的学生信息注入哪个文件？");
		scanf("%s",filename);
		getchar();
		fp=fopen(filename,"wb");
		if(fp==NULL){
			puts("文件打开失败。");
			puts("按回车结束程序。");
			getchar();
			exit(2);
		}
		error2=fwrite(p,sizeof(struct student),n,fp);
		if(error2<n)
		{
			puts("注入文件失败。");
			puts("按回车结束程序。");
			getchar();
			exit(3);
		}
		error3=fclose(fp);
		if(error3==EOF){
			puts("文件关闭失败。");
			puts("按回车结束程序。");
			getchar();
			exit(4); 	
		}		
	}
		
	void loadstudent(int n,struct student *load){
		char filename[100];
		long a=0;
		FILE *fp=NULL; 
		int error4=0;
		int error5=0;
		int error6=0;
		puts("你想查看哪个文件的学生信息？");
		scanf("%s",filename);
		getchar();
		fp=fopen(filename,"rb");
		if(fp==NULL){
			puts("文件打开失败。");
			puts("按回车结束程序。");
			getchar();
			exit(5);
		}
		puts("你想查看第几名学生的信息？");
		scanf("%ld",&a);
		getchar();
		if(a<1||a>n){
			puts("学生号码必须大于等于1，小于等于总人数");
			puts("按回车结束程序。");
			getchar();
			exit(10097); 
		}
		error4=fseek(fp,(a-1)*sizeof(struct student),SEEK_SET);
		if(error4!=0){
			puts("指针移动失败。");
			puts("按回车结束程序。");
			getchar();
			exit(6);	
		}
		error5=fread(load,sizeof(struct student),1,fp);
		if(error5<1){
			puts("从文件读取学生信息失败。");
			puts("按回车结束程序。");
			getchar();
			exit(7);
		}
		error6=fclose(fp);
		if(error6==EOF){
			puts("文件关闭异常。");
			puts("按回车结束程序。");
			getchar();
			exit(8);			
		}
	}
		
		
		
	
	
	
	
	
	


