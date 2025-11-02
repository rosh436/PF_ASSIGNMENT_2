#include<stdio.h>
void addbook(int isbns[], char titles[][50], float prices[], int quantities[], int *bookCount);
void processSale(int isbns[], char titles[][50], float prices[], int quantities[], int *bookCount);
void lowstockReport(int isbns[], char titles[][50], float prices[], int quantities[], int *bookCount);
int main(){
	int isbns[100];          //this number should be unique for each book
    char titles[100][50];
    float prices[100];
    int quantities[100];     //A single index i will correspond to the same book across all arrays
    int choice;
    int bookCount=0;
    while(1){
    printf("Welcome to Liberty Books, a major bookstore chain in Pakistan.\n");
    printf("Menu\n");
    printf("1. Add New Book\n");    //Add a book's details into the arrays. Prevent duplicate ISBNs.
    printf("2. Process a Sale\n");     //Ask for an ISBN and the number of copies sold. Find the book and update its quantity. Handle out-of-stock errors.
    printf("3. Generate a low stock report\n");    //Display the details of all books where the quantity has fallen below 5.
    printf("Choose one option(1-4)");
    scanf("%d", &choice);
    switch(choice){
    	case 1:
    		addbook(isbns, titles, prices, quantities, &bookCount);    //function call
    	    break;
    	case 2:
    		processSale(isbns, titles, prices, quantities, &bookCount);    //function call
    		break;
    	case 3:
    		lowstockReport(isbns, titles, prices, quantities, &bookCount);    //function call
    		break;
    	case 4:
    		printf("Exiting program.\n");
			return 0;	
    	default:
    		printf("Invalid choice\n");
	}
}
    return 0;
}
void addbook(int isbns[], char titles[][50], float prices[], int quantities[], int *bookCount){
	int i, addBook, duplicate, newISBNS, j;
	printf("Enter the number of books you want to add:");
	scanf("%d", &addBook);
	for(i=0;i<addBook;i++){
	   duplicate=0;
	   printf("Enter UNIQUE isbns for book %d: ", i+1);
	   scanf("%d", &newISBNS);
       //check for duplicate
	   for(j=0;j<*bookCount;j++){
	   	if(isbns[j]==newISBNS){
	   	duplicate=1;
	   	printf("Error! Two isbns matched.\n");
	   	break; //break the current loop
		}
	}
	if(duplicate)    //if true, control would go to the next iteration, otherwise skip the body
	  continue;
	isbns[*bookCount] = newISBNS;
	printf("Enter the title: ");
    scanf(" %[^\n]", titles[*bookCount]);
    printf("Enter the price: ");
    scanf("%f", &prices[*bookCount]);
    printf("Enter the quantity: ");
    scanf("%d", &quantities[*bookCount]);
    (*bookCount)++;
    printf("Book added successfully!\n");
   }  
}
void processSale(int isbns[], char titles[][50], float prices[], int quantities[], int *bookCount){
	int newISBNS, copiesSold, found=0, j, index;
	if(*bookCount==0){
	printf("No stock available\n");
	return;
    }
	printf("Enter the isbns:");
	scanf("%d", &newISBNS);
	for(j=0;j<*bookCount;j++){
	   	    if(isbns[j]==newISBNS){
	   	    found=1;
	   	    index=j;
	   	    break;  // stop searching once found
	   	}
	    }
	if(!found){
	    printf("Book not available in the inventory\n");
	    return;
		}
    printf("The book found is %s. Price is %.2f. Quantity is %d\n", titles[index], prices[index], quantities[index]);
    printf("Enter the no of quantity sold: ");
	scanf("%d", &copiesSold);
    if (copiesSold <= quantities[index]) {
       quantities[index] -= copiesSold;
       printf("Sale successful! %d copies of '%s' sold.\n", copiesSold, titles[index]);
       printf("Remaining stock: %d\n", quantities[index]);
    } else {
       printf("Not enough stock! Only %d copies of '%s' available.\n", quantities[index], titles[index]);
    }

      
}
void lowstockReport(int isbns[], char titles[][50], float prices[], int quantities[], int *bookCount){
	int i, found=0;
	if (*bookCount == 0) {
    printf("\nNo books in inventory to check.\n");
    return;
    }
	for(i=0;i<*bookCount;i++){
		if(quantities[i]<5){
			found=1;
			printf("The book with low stock is %s. Price is %.2f. Quantity is %d\n", titles[i], prices[i], quantities[i]);
		}
	}
	if(!found) {
        printf("All books have sufficient stock.\n");
    }
}


    
	

    
	

