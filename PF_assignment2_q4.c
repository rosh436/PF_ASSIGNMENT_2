#include<stdio.h>
void push(int stack[], int *top, int maxSize);
void pop(int stack[], int *top);
void peek(int stack[], int *top);
void display(int stack[], int *top);
int main(){
	int stack[100], top=-1,maxSize, choice;
	printf("Enter the max size of your stack: ");
	scanf("%d", &maxSize);
	while(1){
	printf("MENU\n");
	printf("1.push\n");
	printf("2.pop\n");
	printf("3.peek\n");
	printf("4.display\n");
	printf("5.exit\n");
	printf("Enter a choice: \n");
	scanf("%d",&choice);
	switch(choice){
		case 1:
			push(stack, &top, maxSize);
			break;
		case 2:
			pop(stack, &top);
			break;
		case 3:
			peek(stack, &top);
	        break;
	    case 4:
	    	display(stack, &top);
	    	break;
	    case 5:
	    	printf("Exit");
	    	return 0;
	    default:
	    	printf("Invalid choice");
	}
   
}
}
void push(int stack[], int *top, int maxSize){
	int i, value;
	if(*top == maxSize-1){
		printf("Stack overflow\n");
		return;
	}
	printf("Enter the element you want to push in the stack");
	scanf("%d", &value);
	(*top)++;
	stack[*top]=value;
	printf("Successfully added.\n");
}
void pop(int stack[], int *top){
	int popElement, i;
	if(*top==-1){
		printf("Empty stack, nothing to pop\n");
		return;
    }
	popElement=stack[*top];
	    printf("The element popped is %d\n", popElement);
		printf("Successfully popped\n");
		(*top)--;
		}

void peek(int stack[], int *top){
	if(*top==-1){
		printf("Nothing to peek\n");
		return;
	}
	printf("The top element is %d\n", stack[*top]);
	
}
void display(int stack[], int *top){
	int i;
	if(*top==-1){
		printf("Nothing to display\n");
		return;
	}
	printf("The elements in the stack are: ");
	for(i=*top;i>=0;i--){
		printf("%d\n", stack[i]);
	}
}
