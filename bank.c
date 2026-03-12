#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<unistd.h>

typedef struct bank
{
	unsigned int acc_no;
	char name[50];
	long long int ph_no;
	unsigned int pin;
	unsigned int balance;
}BANK;
typedef struct list
{
	BANK data;
       struct list *next;	
}LIST;

void add_user(LIST **ptr)
{
	int ac_no;
	LIST *user = (LIST *)malloc(sizeof(LIST));
	printf("Enter Applicant Name\n");
	scanf(" %[^\n]",user->data.name);
	printf("Enter mobile Number\n");
	scanf("%lld",&user->data.ph_no);
	printf("Your Account No:\n");
	srand(time(NULL));
	user->data.acc_no=(rand()%10000)+1000;
	printf("%d\n",user->data.acc_no);
	printf("Enter your PIN: ");
	scanf("%d",&user->data.pin);
	user->next=0;
	if(*ptr==0)
	{
		*ptr=user;
		return;
	}
	LIST *temp=(LIST *)malloc(sizeof(LIST));
	temp=*ptr;
	while(temp->next!=0)
		temp=temp->next;
	temp->next=user;
}
void display(LIST *ptr)
{
	while(ptr!=0)
	{
		printf("---------------------------------------------\n");
		printf("Account holder name : %s\n",ptr->data.name);
		printf("Account mobile no: %lld\n",ptr->data.ph_no);
		printf("Account NO: %d\n",ptr->data.acc_no);
		printf("Balance : %d\n",ptr->data.balance);
		printf("---------------------------------------------\n");
		ptr=ptr->next;
	}
}
void save(LIST *ptr)
{
	FILE *fp = fopen("data.txt","w");
	while(ptr!=0)
	{
		fprintf(fp,"%c\n",'Y');
		fprintf(fp,"%s\n%lld\n%d\n%d\n%d\n",ptr->data.name,ptr->data.ph_no,ptr->data.acc_no,ptr->data.balance,ptr->data.pin);
		ptr=ptr->next;
	}
	fprintf(fp,"%c\n",'N');
	fclose(fp);
}
LIST *add_list()
{
	LIST *user = (LIST *)malloc(sizeof(LIST));
	return user;
}

void dep_acc(unsigned int acc_no,LIST **ptr)
{
	unsigned int amt;
	LIST *user = (LIST *)malloc(sizeof(LIST));
	user = *ptr;
	while(user!=0 && user->data.acc_no!=acc_no)
		user = user->next;
	if(user==0)
	{
		printf("User Not Available\n");
		return;
	}
	printf("Welcome %s\n",user->data.name);
	printf("Enter your Amount: ");
	scanf("%d",&amt);
	user->data.balance += amt;
	printf("Amount added Sucessfully!\n");
	printf("Updated Balance %d\n",user->data.balance);
}
void dep_ph(long long int ph_no,LIST **ptr)
{
	unsigned int amt;
	LIST *user =(LIST *)malloc(sizeof(LIST));
	user=*ptr;
	while(user!=0 && user->data.ph_no!=ph_no)
		user=user->next;
	if(user==0)
	{
		printf("User Not Available\n");
		return;
	}
	printf("Welcome %s\n",user->data.name);
	printf("Enter your Amount: ");
	scanf("%d",&amt);
	user->data.balance+=amt;
	printf("Amount added Sucessfully!\n");
	printf("Updated Balance %d\n",user->data.balance);
}

void deposit(LIST **ptr)
{
	char op;
	unsigned int acc_no;
	long long int ph_no;
	printf("Enter your ACC_NO or Ph_NO\n");
	printf("1-> ACC_NO 2-> Ph_NO\n");
	scanf(" %c",&op);
	switch(op)
	{
		case'1':
			printf("Enter your ACC_NO: ");
			scanf("%d",&acc_no);
			dep_acc(acc_no,ptr);
			break;
		case'2':
			printf("Enter your Ph_NO: ");
			scanf("%lld",&ph_no);
			dep_ph(ph_no,ptr);
			break;
	}
}
void update(LIST **ptr)
{
	char op;
	LIST *user;
	FILE *fp=fopen("data.txt","r");
	fscanf(fp," %c",&op);
	while(op!='N')
	{	
		user = add_list();
		fscanf(fp," %[^\n]",user->data.name);
		fscanf(fp,"%lld",&user->data.ph_no);
		fscanf(fp,"%d",&user->data.acc_no);
		fscanf(fp,"%d",&user->data.balance);
		fscanf(fp,"%d",&user->data.pin);
		user->next=0;
		fscanf(fp,"  %c",&op);
		if(*ptr==0)
		{
			*ptr=user;
			continue;
		}
		LIST *temp=(LIST *)malloc(sizeof(LIST));
		temp=*ptr;
		while(temp->next!=0)
			temp=temp->next;
		temp->next=user;
	}
	fclose(fp);
}
void transfer(LIST *ptr)
{
	long long int num1,num2;
	unsigned int amt,pin;
	LIST *user1=(LIST *)malloc(sizeof(LIST));
	LIST *user2=(LIST *)malloc(sizeof(LIST));
	printf("Enter Your ph_no: ");
	scanf("%lld",&num1);
	user1 = ptr;
	while(user1!=0&&user1->data.ph_no!=num1)
		user1=user1->next;
	if(user1==0)
	{
		printf("Sender Not Available!\n");
		return;
	}
	printf("Welcome %s!\n",user1->data.name);
	printf("Enter your Amount: ");
	scanf("%d",&amt);
	if(amt > user1->data.balance)
	{
		printf("In sufficient balance\n");
		return;
	}
	printf("Enter recevier ph_no: \n"); 
	scanf("%lld",&num2);
	user2=ptr;
	while(user2!=0 && user2->data.ph_no!=num2)
		user2=user2->next;
	if(user2==0)
	{
		printf("Receiver Not Available\n");
		return;
	}
	printf("Enter your PIN: ");
	scanf("%d",&pin);
	if(pin!=user1->data.pin)
	{
		printf("Incorrect Password\n");
		return ;
	}
	user1->data.balance-=amt;
	user2->data.balance+=amt;
	printf("Amount rupees %d send to %s!\n",amt,user2->data.name);
	printf("Current Balance %d\n",user1->data.balance);
}
void info(LIST *ptr)
{
	long long int ph_no;
	printf("Enter your Ph_no: ");
	scanf("%lld",&ph_no);
	while(ptr!=0 && ptr->data.ph_no!=ph_no)
		ptr=ptr->next;
	if(ptr==0)
	{
		printf("User Not Available\n");
		return;
	}
	printf("----------------------------------\n");
	printf("%s's Details\n",ptr->data.name);
	printf("Name: %s\n",ptr->data.name);
	printf("Bank Code : V25CE3\n");
	printf("ACC_NO : %d\n",ptr->data.acc_no);
	printf("Balance %d\n",ptr->data.balance);
	printf("PIN %d\n",ptr->data.pin);
	printf("-----------------------------------\n");
}

int main()
{
	LIST *hptr=0;
	char op;
	update(&hptr);
	printf("Vector Bank of Chennai\n");
	while(1)
	{
		printf("1->add user  2->display 5->Money transfer\n");
		printf("3->exit  4-> deposit 6->Info\n");
		scanf(" %c",&op);
		system("clear");
		switch(op)
		{
			case'1':
				add_user(&hptr);
				break;
			case'2':
				display(hptr);
				break;
			case'3':
				save(hptr);
				return 0;
			case'4':
				deposit(&hptr);
				break;
			case'5':
				transfer(hptr);
				break;
			case'6':
				info(hptr);
				break;
		}

	}
}
